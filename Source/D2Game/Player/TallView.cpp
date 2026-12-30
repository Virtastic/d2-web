#include "Source/D2Game/Player/TallView.h"

#include <string.h>

#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/Game/SCmd.h"

namespace D2Game::PLAYER::TallView {

namespace {
bool gbOn = false;
} // namespace

void Configure(bool bOn) {
    gbOn = bOn;
}

void OnClientEntered(D2ClientStrc * pClient) {
    if (!gbOn) {
      return;
    }
    D2SCmdSystemMsgStrc message;
    memset(&message, 0, sizeof(message));
    message.nPacketId = 0x5a;
    message.nMessageType = MESSAGE_ALLOWED;
    GAME::SCmd::SendEventMessagesThunk(pClient, &message);
}

} // namespace D2Game::PLAYER::TallView
