#pragma once

#include "beatsaber-hook/shared/callback.hpp"
#include "System/Object.hpp"
#include "custom-types/shared/macros.hpp"

#include "MpexPlayerData.hpp"
#include "GlobalNamespace/IBeatSaberMultiplayerSessionManager.hpp"
#include "GlobalNamespace/IBeatSaberConnectedPlayer.hpp"
#include "Zenject/IInitializable.hpp"
#include "System/IDisposable.hpp"

#include "Utilities/SessionManagerEventPassthrough.hpp"

#include "multiplayer-core/shared/Networking/MpPacketSerializer.hpp"

#include "System/Collections/Concurrent/ConcurrentDictionary_2.hpp"

using MpexPlayerDataDict = System::Collections::Concurrent::ConcurrentDictionary_2<StringW, MultiplayerExtensions::Players::MpexPlayerData*>;
DECLARE_CLASS_CODEGEN_INTERFACES(MultiplayerExtensions::Players, MpexPlayerManager, System::Object, Zenject::IInitializable*, System::IDisposable*) {
    DECLARE_INSTANCE_FIELD_PRIVATE(MultiplayerCore::Networking::MpPacketSerializer*, _packetSerializer);
    DECLARE_INSTANCE_FIELD_PRIVATE(Utilities::SessionManagerEventPassthrough*, _sessionManagerEvents);
    DECLARE_INSTANCE_FIELD_PRIVATE(MpexPlayerDataDict*, _playerData);

    DECLARE_OVERRIDE_METHOD_MATCH(void, Initialize, &::Zenject::IInitializable::Initialize);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &::System::IDisposable::Dispose);

    DECLARE_CTOR(ctor, MultiplayerCore::Networking::MpPacketSerializer* packetSerializer, Utilities::SessionManagerEventPassthrough* sessionManagerEvents);

    public:
        unordered_event_callback<GlobalNamespace::IBeatSaberConnectedPlayer*, MpexPlayerData*> PlayerConnectedEvent;

        bool TryGetPlayer(const std::string& userId, MpexPlayerData*& player);
        MpexPlayerData* GetPlayer(const std::string& userId);
    private:
        void HandlePlayerConnected(GlobalNamespace::IBeatSaberConnectedPlayer* player);
        void HandlePlayerData(MpexPlayerData* packet, GlobalNamespace::IBeatSaberConnectedPlayer* player);
};