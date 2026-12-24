#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

struct D2FogDebugModuleEntryStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) CV_INFO_PDB20 {
    DWORD CvSignature;
    LONG Offset;
    DWORD Signature;
    DWORD Age;
    char PdbFileName[0];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) CV_INFO_PDB70 {
    DWORD CvSignature;
    GUID Signature;
    DWORD Age;
    char PdbFileName[0];
}; D2_PACKED_END

struct D2DebugModuleInfo {
    uint32_t pBase;
    uint32_t field_0x04;
    char szPath[256];
    char szName[256];
    uint32_t nModuleInfoPad0;
    uint32_t nModuleInfoPad1;
    uint16_t wModuleInfoPad2;
    uint16_t wModuleInfoPad3;
    uint32_t nModuleInfoPad4;
    uint32_t nModuleInfoPad5;
    uint32_t nModuleInfoPad6;
    uint32_t dwTimeStamp;
    uint32_t dwBuild;
};

struct IMAGE_DATA_DIRECTORY {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t VirtualAddress;
    uint32_t Size;
};

D2_PACKED_BEGIN struct __attribute__((packed)) IMAGE_OPTIONAL_HEADER32 {
    uint16_t Magic;
    uint8_t MajorLinkerVersion;
    uint8_t MinorLinkerVersion;
    uint32_t SizeOfCode;
    uint32_t SizeOfInitializedData;
    uint32_t SizeOfUninitializedData;
    uint32_t AddressOfEntryPoint;
    uint32_t BaseOfCode;
    uint32_t BaseOfData;
    uint32_t ImageBase;
    uint32_t SectionAlignment;
    uint32_t FileAlignment;
    uint16_t MajorOperatingSystemVersion;
    uint16_t MinorOperatingSystemVersion;
    uint16_t MajorImageVersion;
    uint16_t MinorImageVersion;
    uint16_t MajorSubsystemVersion;
    uint16_t MinorSubsystemVersion;
    uint32_t Win32VersionValue;
    uint32_t SizeOfImage;
    uint32_t SizeOfHeaders;
    uint32_t CheckSum;
    uint16_t Subsystem;
    uint16_t DllCharacteristics;
    uint32_t SizeOfStackReserve;
    uint32_t SizeOfStackCommit;
    uint32_t SizeOfHeapReserve;
    uint32_t SizeOfHeapCommit;
    uint32_t LoaderFlags;
    uint32_t NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY DataDirectory[16];
}; D2_PACKED_END

namespace Fog::Engine::Application {

struct _TEB * Unknown1();
// 11 internal functions (defined in .cpp)

} // namespace Fog::Engine::Application