#include "hooking.hpp"
#include "logging.hpp"
#include "config.hpp"
#include "System/String.hpp"
#include "beatsaber-hook/shared/safeptr.hpp"
#include "beatsaber-hook/shared/listw.hpp"
#include "Patchers/MenuEnvironmentPatcher.hpp"
#include "GlobalNamespace/MultiplayerLevelScenesTransitionSetupData.hpp"
#include "GlobalNamespace/GameplaySetupViewController.hpp"
#include "GlobalNamespace/BeatmapLevel.hpp"
#include "GlobalNamespace/EnvironmentInfoSO.hpp"
#include "GlobalNamespace/EnvironmentsListModel.hpp"
#include "GlobalNamespace/OverrideEnvironmentSettings.hpp"

MAKE_AUTO_HOOK_MATCH(GameplaySetupViewController_Setup, &::GlobalNamespace::GameplaySetupViewController::Setup, void, GlobalNamespace::GameplaySetupViewController* self, bool showModifiers, bool showEnvironmentOverrideSettings, bool showColorSchemesSettings, bool showMultiplayer, ::GlobalNamespace::PlayerSettingsPanelController::PlayerSettingsPanelLayout playerSettingsPanelLayout) {
    GameplaySetupViewController_Setup(self, showModifiers, showEnvironmentOverrideSettings || (showMultiplayer && config.soloEnvironment), showColorSchemesSettings, showMultiplayer, playerSettingsPanelLayout);
}

namespace {
struct EnvironmentSelection {
    safe_ptr<GlobalNamespace::EnvironmentInfoSO*> selected;
    std::string multiplayerScene;
};
thread_local EnvironmentSelection* activeSelection = nullptr;
struct SelectionScope {
    EnvironmentSelection* previous;
    explicit SelectionScope(EnvironmentSelection* selected) : previous(activeSelection) { activeSelection = selected; }
    ~SelectionScope() { activeSelection = previous; }
};
}

// Init now resolves the environment through EnvironmentsListModel. Keep the override
// confined to that synchronous Init call so unrelated environment lookups stay intact.
MAKE_AUTO_HOOK_MATCH(EnvironmentsListModel_GetEnvironmentInfoBySerializedName,
    &GlobalNamespace::EnvironmentsListModel::GetEnvironmentInfoBySerializedName,
    UnityW<GlobalNamespace::EnvironmentInfoSO>, GlobalNamespace::EnvironmentsListModel* self, StringW serializedName) {
    if (activeSelection && serializedName == "MultiplayerEnvironment") return activeSelection->selected.ptr();
    return EnvironmentsListModel_GetEnvironmentInfoBySerializedName(self, serializedName);
}

MAKE_AUTO_HOOK_MATCH(MultiplayerLevelScenesTransitionSetupDataSO_Init, &GlobalNamespace::MultiplayerLevelScenesTransitionSetupData::Init, void,
    GlobalNamespace::MultiplayerLevelScenesTransitionSetupData* self, GlobalNamespace::GameMode gameMode,
    by_ref<const GlobalNamespace::BeatmapKey> beatmapKey, GlobalNamespace::BeatmapLevel* beatmapLevel,
    GlobalNamespace::IBeatmapLevelData* beatmapLevelData, GlobalNamespace::ColorScheme* overrideColorScheme,
    GlobalNamespace::GameplayModifiers* gameplayModifiers, GlobalNamespace::PlayerSpecificSettings* playerSpecificSettings,
    GlobalNamespace::EnvironmentsListModel* environmentsListModel, GlobalNamespace::PracticeSettings* practiceSettings,
    GlobalNamespace::AudioClipAsyncLoader* audioClipAsyncLoader, GlobalNamespace::SettingsManager* settingsManager,
    GlobalNamespace::BeatmapDataLoader* beatmapDataLoader, GlobalNamespace::GameplayAdditionalInformation* gameplayAdditionalInformation) {
    auto patcher = MultiplayerExtensions::Patchers::MenuEnvironmentPatcher::get_instance();
    EnvironmentSelection selection;
    if (config.soloEnvironment && patcher && beatmapLevel && environmentsListModel && patcher->_gameplaySetup) {
        auto original = environmentsListModel->GetEnvironmentInfoBySerializedName("MultiplayerEnvironment");
        auto selected = environmentsListModel->GetEnvironmentInfoBySerializedNameSafe(beatmapLevel->GetEnvironmentName(beatmapKey)._environmentName);
        auto overrides = patcher->_gameplaySetup->get_environmentOverrideSettings();
        if (selected && overrides && overrides->overrideEnvironments) {
            auto replacement = overrides->GetOverrideEnvironmentInfoForType(selected->environmentType);
            if (replacement) selected = replacement;
        }
        if (original && selected) {
            selection.selected = selected.ptr();
            selection.multiplayerScene = std::string(original->environmentSceneName);
        }
    }
    SelectionScope scope(selection.selected ? &selection : nullptr);
    MultiplayerLevelScenesTransitionSetupDataSO_Init(self, gameMode, beatmapKey, beatmapLevel, beatmapLevelData,
        overrideColorScheme, gameplayModifiers, playerSpecificSettings, environmentsListModel, practiceSettings,
        audioClipAsyncLoader, settingsManager, beatmapDataLoader, gameplayAdditionalInformation);
}

MAKE_AUTO_HOOK_MATCH(MultiplayerLevelScenesTransitionSetupDataSO_InitAndSetupScenes,
    &GlobalNamespace::MultiplayerLevelScenesTransitionSetupData::InitAndSetupScenes, void,
    GlobalNamespace::MultiplayerLevelScenesTransitionSetupData* self) {
    MultiplayerLevelScenesTransitionSetupDataSO_InitAndSetupScenes(self);
    if (!activeSelection || activeSelection->multiplayerScene.empty()) return;
    const auto& originalScene = activeSelection->multiplayerScene;
    for (auto scene : self->scenes) if (std::string(scene) == originalScene) return;
    auto scenes = ListW<StringW>::New();
    bool added = false;
    for (auto scene : self->scenes) {
        if (!added && scene == "GameCore") { scenes->Add(originalScene); added = true; }
        scenes->Add(scene);
    }
    if (!added) scenes->Add(originalScene);
    self->scenes = scenes->ToArray();
}
