// Data of module D2Launch that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2Launch.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BNetClientCallbacksStrc;
struct D2IniConfigStrc;
struct D2WinTextBox;

namespace D2Launch::CharSel {
extern char * gaFrontEndPaletteFiles[4];
extern ::D2WinTextBox * gpWinTextBoxRealmSelect;
} // namespace D2Launch::CharSel
namespace D2Launch::Launcher {
extern D2BNetClientCallbacksStrc * gpBNetCallbacks;
} // namespace D2Launch::Launcher
namespace D2Launch::MainMenus {
extern int32_t gaMenuFormFontParamsFont3[2];
extern int32_t gaMenuFormFontParamsFont2[2];
extern int32_t gaMenuFormFontParamsFont7[2];
extern D2IniConfigStrc * D2IniData_launcher;
extern eOogCurrentCharSelectionMode OogCurrentCharSelectionMode;
} // namespace D2Launch::MainMenus
