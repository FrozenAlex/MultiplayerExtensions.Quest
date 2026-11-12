#include "multiplayer-core/shared/Networking/MultiplayerTypes.hpp"
#pragma once

#include "beatsaber-hook/shared/callback.hpp"
#include "System/Object.hpp"
#include "custom-types/shared/macros.hpp"

#include "GlobalNamespace/IBeatSaberMultiplayerSessionManager.hpp"
#include "GlobalNamespace/IBeatSaberConnectedPlayer.hpp"
#include "System/IDisposable.hpp"
#include "System/Action_1.hpp"

DECLARE_CLASS_CODEGEN_INTERFACES(MultiplayerExtensions::Utilities, SessionManagerEventPassthrough, System::Object, System::IDisposable*) {
    DECLARE_INSTANCE_FIELD_PRIVATE(MultiplayerCore::SessionManager*, _sessionManager);
    DECLARE_INSTANCE_FIELD_PRIVATE(System::Action_1<GlobalNamespace::IBeatSaberConnectedPlayer*>*, _connectedDelegate);
    DECLARE_INSTANCE_FIELD_PRIVATE(System::Action_1<GlobalNamespace::IBeatSaberConnectedPlayer*>*, _disconnectedDelegate);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &System::IDisposable::Dispose);

    DECLARE_CTOR(ctor, GlobalNamespace::IBeatSaberMultiplayerSessionManager* sessionManager);

    public:
        unordered_event_callback<GlobalNamespace::IBeatSaberConnectedPlayer*> PlayerConnectedEvent;
        unordered_event_callback<GlobalNamespace::IBeatSaberConnectedPlayer*> PlayerDisconnectedEvent;
    private:
        void InvokePlayerConnectedEvent(GlobalNamespace::IBeatSaberConnectedPlayer* player);
        void InvokePlayerDisconnectedEvent(GlobalNamespace::IBeatSaberConnectedPlayer* player);
};
