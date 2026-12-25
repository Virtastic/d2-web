#include "Source/D2Client/UI/ListBox/ListBoxWrapper.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/UI/Help.data.h"
#include "Source/D2Client/UI/UIWidgetClasses.h"
#include "Source/D2Client/UI/ListBox/ListBoxImplementation.h"

#ifndef D2_DEFINED_FN_fpListBoxItemActivated
#define D2_DEFINED_FN_fpListBoxItemActivated
typedef void (*fpListBoxItemActivated)();
#endif

namespace D2Client::UI::ListBox::ListBoxWrapper {

void __thiscall Destructor(::ListBoxWrapper * pThis) {
    struct EhState0 {
      ::ListBoxWrapper* pThis;
      __forceinline EhState0(::ListBoxWrapper* pThis_) {
        this->pThis = pThis_;
        pThis->pVtable = (ListBoxWrapperVtable*)(void*)ListBoxWrapper::vftable;
      }
      // UIWidget's destructor is expanded here (the vtable store, no call), unlike in the other widgets' files.
      __forceinline ~EhState0() {
        pThis->pVtable = (ListBoxWrapperVtable*)(void*)UI::vftable;
      }
    };
    EhState0 eh0{pThis};
    ::ListBoxImplementation* this_00 = pThis->pImplementation;
    if (this_00) {
      this_00->pVtable->ScalarDeletingDestructor(this_00, 1);
    }
}

::ListBoxWrapper * __thiscall ScalarDeletingDestructor(::ListBoxWrapper * pThis, uint32_t nFlags) {
    ListBoxWrapper::Destructor(pThis);
    if (nFlags & 1 && pThis) {
      Storm::Source::SMem::SMemFree(pThis, "delete", -1, 0);
    }

    return pThis;
}

int __thiscall OnDownArrow(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnDownArrow(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnUpArrow(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnUpArrow(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnRightArrow(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnRightArrow(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnLeftArrow(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnLeftArrow(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnMouseDown(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnMouseDown(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnMouseUp(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnMouseUp(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnMouseMove(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnMouseMove(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall OnChar(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnChar(pThis->pImplementation, pMsg);
    return nResult;
}

int __thiscall GetValue(::ListBoxWrapper * pThis) {
    int nValue = pThis->pImplementation->pVtable->GetValue(pThis->pImplementation);
    return nValue;
}

void __thiscall Draw(::ListBoxWrapper * pThis) {
    pThis->pImplementation->pVtable->Draw(pThis->pImplementation);
}

void __thiscall AddItem(::ListBoxWrapper * pThis, uint16_t * wszLine0, uint16_t * wszLine1, uint16_t * wszLine2, uint16_t * wszLine3, uint16_t * wszLine4, uint16_t * wszLine5, uint32_t dwItemData, int nColor, BOOL bUseDefaultColor, int nFont) {
    pThis->pImplementation->pVtable->AddItem(pThis->pImplementation, wszLine0, wszLine1, wszLine2, wszLine3, wszLine4, wszLine5, dwItemData, nColor, bUseDefaultColor, nFont);
}

uint32_t __thiscall GetItemUserData(::ListBoxWrapper * pThis, int nIndex) {
    uint32_t dwUserData = ListBoxImplementation::GetItemUserData(pThis->pImplementation, nIndex);
    return dwUserData;
}

int __thiscall GetItemCount(::ListBoxWrapper * pThis) {
    int nItemCount = pThis->pImplementation->pVtable->GetItemCount(pThis->pImplementation);
    return nItemCount;
}

void __thiscall Clear(::ListBoxWrapper * pThis) {
    pThis->pImplementation->pVtable->Clear(pThis->pImplementation);
}

int __thiscall OnMouseWheel(::ListBoxWrapper * pThis, D2UIMouseMsgStrc * pMsg) {
    int nResult = pThis->pImplementation->pVtable->OnMouseWheel(pThis->pImplementation, pMsg);
    return nResult;
}

// Zeroes six consecutive 0x200-dword blocks. One loop over all 0xc00 dwords would compile
// to a single rep stosd; the original has one per block.
uint32_t * __fastcall Clear0xC00Dwords(uint32_t * pObject) {
    for (int i = 0; i < 0x200; i++) {
        pObject[i] = 0;
    }
    for (int i = 0; i < 0x200; i++) {
        pObject[0x200 + i] = 0;
    }
    for (int i = 0; i < 0x200; i++) {
        pObject[0x400 + i] = 0;
    }
    for (int i = 0; i < 0x200; i++) {
        pObject[0x600 + i] = 0;
    }
    for (int i = 0; i < 0x200; i++) {
        pObject[0x800 + i] = 0;
    }
    for (int i = 0; i < 0x200; i++) {
        pObject[0xa00 + i] = 0;
    }

    return pObject;
}

} // namespace D2Client::UI::ListBox::ListBoxWrapper

ListBoxWrapperClass::ListBoxWrapperClass(int nPosX, int nPosY, int nWidth, int nHeight, int nItemSpacing, int nDefaultColor, int nDefaultFont, void (*pfnOnItemActivated)(), bool bTallRows) {
    pVtable = (UIWidgetVtable*)(void*)D2Client::UI::ListBox::ListBoxWrapper::vftable;
    pImplementation = (::ListBoxImplementation*)new ListBoxImplementationClass(nPosX, nPosY, nWidth, nHeight, nItemSpacing, nDefaultColor, nDefaultFont, pfnOnItemActivated, bTallRows);
}
