#include "Utilities/SpriteManager.hpp"

#include "assets.hpp"
#include "bsml/shared/Helpers/utilities.hpp"
DEFINE_TYPE(MultiplayerExtensions::Utilities, SpriteManager);

#define CLEAN_SPRITE(sprite) \
    if (sprite && sprite->m_CachedPtr.m_value)\
        UnityEngine::Object::Destroy(sprite);\
    sprite = nullptr
namespace MultiplayerExtensions::Utilities {
    static UnityEngine::Sprite* LoadAssetSprite(const auto& asset) {
        return BSML::Utilities::LoadSpriteRaw(ArrayW<uint8_t>(std::vector<uint8_t>(asset.dataStart, asset.dataEnd)));
    }
    void SpriteManager::Initialize() {
        _oculusIcon = LoadAssetSprite(Assets::IconOculus64_png);
        _steamIcon = LoadAssetSprite(Assets::IconSteam64_png);
        _metaIcon = LoadAssetSprite(Assets::IconMeta64_png);
        _toasterIcon = LoadAssetSprite(Assets::IconToaster64_png);
    }

    void SpriteManager::Dispose() {
        CLEAN_SPRITE(_oculusIcon);
        CLEAN_SPRITE(_steamIcon);
        CLEAN_SPRITE(_metaIcon);
        CLEAN_SPRITE(_toasterIcon);
    }
}
