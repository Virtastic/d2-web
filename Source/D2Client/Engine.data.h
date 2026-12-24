#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArchiveStrc;
struct D2UIFlagInitStrc;
struct D2UIMouseMsgStrc;

extern D2UIFlagInitStrc gsUIEngineFlagInit[4];
extern D2UIFlagInitStrc gsUIEngineFlagInit2[4];
// LoaderDrawInsertDiscScreen / fpGameLoopFunction.
extern D2ArchiveStrc * IMG_popupok_DiscPrompt;
extern D2ArchiveStrc * IMG_okcancelbtn;
// LoaderDrawConnectionLostScreen.
extern D2ArchiveStrc * IMG_popupok_ConnLost;
