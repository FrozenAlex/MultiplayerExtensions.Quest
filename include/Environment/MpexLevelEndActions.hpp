#pragma once

#include "beatsaber-hook/shared/callback.hpp"
#include "System/Object.hpp"
#include "custom-types/shared/macros.hpp"

#include "GlobalNamespace/MenuEnvironmentManager.hpp"
#include "System/IDisposable.hpp"

DECLARE_CLASS_CODEGEN_INTERFACES(MultiplayerExtensions::Environment, MpexLevelEndActions, System::Object, System::IDisposable*) {
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &::System::IDisposable::Dispose);

    DECLARE_CTOR(ctor);
    public:
        static MpexLevelEndActions* get_instance();

        unordered_event_callback<> LevelFailedEvent;
        unordered_event_callback<> LevelFinishedEvent;
    private:
        static MpexLevelEndActions* instance;
};
