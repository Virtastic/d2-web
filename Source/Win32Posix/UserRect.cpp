// Win32Posix: rectangles. Empty means right <= left or bottom <= top; the right and bottom edges are outside,
// as on Windows. Plain arithmetic on the SDK's records, which d2_platform.h (forced ahead of the unit)
// declares: no window state, so the headless layer (UserHeadless.cpp) links it too.

void SetRect(LPRECT lprc, int left, int top, int right, int bottom) {
    if (lprc) {
        *lprc = {left, top, right, bottom};
    }
}

BOOL SetRectEmpty(LPRECT lprc) {
    if (!lprc) {
        return FALSE;
    }
    *lprc = {0, 0, 0, 0};
    return TRUE;
}

BOOL CopyRect(LPRECT lprcDst, const RECT* lprcSrc) {
    if (!lprcDst || !lprcSrc) {
        return FALSE;
    }
    *lprcDst = *lprcSrc;
    return TRUE;
}

BOOL IsRectEmpty(const RECT* lprc) {
    return !lprc || lprc->right <= lprc->left || lprc->bottom <= lprc->top;
}

BOOL PtInRect(const RECT* lprc, POINT pt) {
    return lprc && pt.x >= lprc->left && pt.x < lprc->right && pt.y >= lprc->top && pt.y < lprc->bottom;
}

BOOL IntersectRect(LPRECT lprcDst, const RECT* lprcSrc1, const RECT* lprcSrc2) {
    if (!lprcDst || !lprcSrc1 || !lprcSrc2) {
        return FALSE;
    }
    RECT rc = {lprcSrc1->left > lprcSrc2->left ? lprcSrc1->left : lprcSrc2->left,
               lprcSrc1->top > lprcSrc2->top ? lprcSrc1->top : lprcSrc2->top,
               lprcSrc1->right < lprcSrc2->right ? lprcSrc1->right : lprcSrc2->right,
               lprcSrc1->bottom < lprcSrc2->bottom ? lprcSrc1->bottom : lprcSrc2->bottom};
    if (IsRectEmpty(&rc)) {
        SetRectEmpty(lprcDst);
        return FALSE;
    }
    *lprcDst = rc;
    return TRUE;
}

