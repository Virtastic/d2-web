#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Client::UI::Trade {

int __stdcall ConfirmExchange();
int __stdcall GetPlayerGoldAmount();
int __stdcall DrawAgreeToTrade();
int __stdcall GetPartnerGoldAmount();
void __stdcall HandleTradeCancel();
void __stdcall CloseTrade();
void __fastcall SCmdTradeRequest(uint8_t * pBytes);
void __fastcall HandleTradeGoldUpdate(uint8_t * pPacket);
uint16_t * __stdcall GetTradeWindowPtr();
void __fastcall AcceptTrade(int32_t nUnused);
void __stdcall CancelTrade();
void StaticInitGwszTradePartnerName();

} // namespace D2Client::UI::Trade