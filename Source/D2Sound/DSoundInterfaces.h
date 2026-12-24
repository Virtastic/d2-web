// The DirectSound COM interfaces D2Sound and Storm's SFile streams call, as C++ classes: pure virtual methods
// in the SDK's slot order. Included first by the files that call them, so the module headers' C records of the same types (their D2_DEFINED_ guards) stay out of those files.
#pragma once

#include "Source/D2Headers/d2_platform.h"

// dsound.h's buffer description, for the callers outside D2Sound (Storm's SFileDdaBeginEx).
#ifndef D2_DEFINED_DSBUFFERDESC
#define D2_DEFINED_DSBUFFERDESC
struct DSBUFFERDESC {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwBufferBytes;
    DWORD dwReserved;
    WAVEFORMATEX * lpwfxFormat;
};
#endif // D2_DEFINED_DSBUFFERDESC

#ifndef D2_DEFINED_IDirectSound
#define D2_DEFINED_IDirectSound
#define D2_DEFINED_IDirectSoundVtbl
struct IDirectSound {
    virtual HRESULT __stdcall QueryInterface(GUID *, void * *) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall CreateSoundBuffer(void *, void * *, void *) = 0;
    virtual HRESULT __stdcall GetCaps(void *) = 0;
    virtual HRESULT __stdcall DuplicateSoundBuffer() = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(HWND, DWORD) = 0;
    virtual HRESULT __stdcall Compact() = 0;
    virtual HRESULT __stdcall GetSpeakerConfig() = 0;
    virtual HRESULT __stdcall SetSpeakerConfig() = 0;
    virtual HRESULT __stdcall Initialize() = 0;
};
#endif // D2_DEFINED_IDirectSound

#ifndef D2_DEFINED_IDirectSoundBuffer
#define D2_DEFINED_IDirectSoundBuffer
#define D2_DEFINED_IDirectSoundBufferVtbl
struct IDirectSoundBuffer {
    virtual HRESULT __stdcall QueryInterface(GUID *, void * *) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetCaps(void *) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *, DWORD *) = 0;
    virtual HRESULT __stdcall GetFormat() = 0;
    virtual HRESULT __stdcall GetVolume(LONG *) = 0;
    virtual HRESULT __stdcall GetPan(LONG *) = 0;
    virtual HRESULT __stdcall GetFrequency() = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *) = 0;
    virtual HRESULT __stdcall Initialize() = 0;
    virtual HRESULT __stdcall Lock(DWORD, DWORD, void * *, DWORD *, void * *, DWORD *, DWORD) = 0;
    virtual HRESULT __stdcall Play(DWORD, DWORD, DWORD) = 0;
    virtual HRESULT __stdcall SetCurrentPosition(DWORD) = 0;
    virtual HRESULT __stdcall SetFormat(void *) = 0;
    virtual HRESULT __stdcall SetVolume(LONG) = 0;
    virtual HRESULT __stdcall SetPan(LONG) = 0;
    virtual HRESULT __stdcall SetFrequency() = 0;
    virtual HRESULT __stdcall Stop() = 0;
    virtual HRESULT __stdcall Unlock(void *, DWORD, void *, DWORD) = 0;
    virtual HRESULT __stdcall Restore() = 0;
};
#endif // D2_DEFINED_IDirectSoundBuffer

#ifndef D2_DEFINED_IDirectSound3DBuffer
#define D2_DEFINED_IDirectSound3DBuffer
#define D2_DEFINED_IDirectSound3DBufferVtbl
struct IDirectSound3DBuffer {
    virtual HRESULT __stdcall QueryInterface(GUID *, void * *) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetAllParameters() = 0;
    virtual HRESULT __stdcall GetConeAngles() = 0;
    virtual HRESULT __stdcall GetConeOrientation() = 0;
    virtual HRESULT __stdcall GetConeOutsideVolume() = 0;
    virtual HRESULT __stdcall GetMaxDistance() = 0;
    virtual HRESULT __stdcall GetMinDistance() = 0;
    virtual HRESULT __stdcall GetMode() = 0;
    virtual HRESULT __stdcall GetPosition() = 0;
    virtual HRESULT __stdcall GetVelocity() = 0;
    virtual HRESULT __stdcall SetAllParameters() = 0;
    virtual HRESULT __stdcall SetConeAngles() = 0;
    virtual HRESULT __stdcall SetConeOrientation() = 0;
    virtual HRESULT __stdcall SetConeOutsideVolume() = 0;
    virtual HRESULT __stdcall SetMaxDistance(float, DWORD) = 0;
    virtual HRESULT __stdcall SetMinDistance(float, DWORD) = 0;
    virtual HRESULT __stdcall SetMode() = 0;
    virtual HRESULT __stdcall SetPosition(float, float, float, DWORD) = 0;
    virtual HRESULT __stdcall SetVelocity() = 0;
};
#endif // D2_DEFINED_IDirectSound3DBuffer

#ifndef D2_DEFINED_IKsPropertySet
#define D2_DEFINED_IKsPropertySet
#define D2_DEFINED_IKsPropertySetVtbl
struct IKsPropertySet {
    virtual HRESULT __stdcall QueryInterface(GUID *, void * *) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall Get() = 0;
    virtual HRESULT __stdcall Set(void *, ULONG, void *, ULONG, void *, ULONG) = 0;
    virtual HRESULT __stdcall QuerySupport(void *, ULONG, ULONG *) = 0;
};
#endif // D2_DEFINED_IKsPropertySet
