#include "Utilities/SessionManagerEventPassthrough.hpp"
#include "custom-types/shared/delegate.hpp"
DEFINE_TYPE(MultiplayerExtensions::Utilities, SessionManagerEventPassthrough);
namespace MultiplayerExtensions::Utilities {
void SessionManagerEventPassthrough::ctor(GlobalNamespace::IBeatSaberMultiplayerSessionManager* sessionManager) {
    INVOKE_CTOR();
    _sessionManager = MultiplayerCore::Session(sessionManager);
    using Player = GlobalNamespace::IBeatSaberConnectedPlayer;
    using Callback = std::function<void(SessionManagerEventPassthrough*, Player*)>;
    _connectedDelegate = custom_types::MakeDelegate<System::Action_1<Player*>*>(this, Callback(&SessionManagerEventPassthrough::InvokePlayerConnectedEvent));
    _disconnectedDelegate = custom_types::MakeDelegate<System::Action_1<Player*>*>(this, Callback(&SessionManagerEventPassthrough::InvokePlayerDisconnectedEvent));
    _sessionManager->add_playerConnectedEvent(_connectedDelegate);
    _sessionManager->add_playerDisconnectedEvent(_disconnectedDelegate);
}
void SessionManagerEventPassthrough::Dispose() {
    if (_connectedDelegate) _sessionManager->remove_playerConnectedEvent(_connectedDelegate);
    if (_disconnectedDelegate) _sessionManager->remove_playerDisconnectedEvent(_disconnectedDelegate);
    _connectedDelegate = nullptr;
    _disconnectedDelegate = nullptr;
}
void SessionManagerEventPassthrough::InvokePlayerConnectedEvent(GlobalNamespace::IBeatSaberConnectedPlayer* player) { PlayerConnectedEvent.invoke(player); }
void SessionManagerEventPassthrough::InvokePlayerDisconnectedEvent(GlobalNamespace::IBeatSaberConnectedPlayer* player) { PlayerDisconnectedEvent.invoke(player); }
}
