// Win32Posix: the Microsoft C++ runtime's helpers the shared code calls by name, which no POSIX runtime has. Built with the forced d2_platform.h, which declares them.

// The CRT's constructor also destroys the elements already built when one throws; nothing here throws
// out of these, so the loop is the whole behaviour. Destruction runs back to front, as the CRT's does.
extern "C" void __stdcall _eh_vector_constructor_iterator_(void* pArray, uint32_t nElementSize, int nCount,
                                                          void(__fastcall* pfnConstructor)(void*),
                                                          void(__fastcall* pfnDestructor)(void*)) {
    (void)pfnDestructor;
    if (!pArray || !pfnConstructor) {
        return;
    }
    char* p = (char*)pArray;
    for (int i = 0; i < nCount; ++i) {
        pfnConstructor(p + (size_t)i * nElementSize);
    }
}

extern "C" void __stdcall _eh_vector_destructor_iterator_(void* pArray, uint32_t nElementSize, int nCount,
                                                         void(__fastcall* pfnDestructor)(void*)) {
    if (!pArray || !pfnDestructor) {
        return;
    }
    char* p = (char*)pArray;
    for (int i = nCount - 1; i >= 0; --i) {
        pfnDestructor(p + (size_t)i * nElementSize);
    }
}

