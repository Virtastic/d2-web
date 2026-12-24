#include "Source/Fog/File.h"

namespace Fog::File {

void __stdcall CONTAINER_InitializeBuffer(void * pBuffer, int32_t nTypeSize, int32_t nBufferSize, CONTAINER_TypeInitialValue fpInitValueCallback) {
    while (--nBufferSize >= 0) {
      (*fpInitValueCallback)(pBuffer);
      pBuffer = (void*)((char*)pBuffer + nTypeSize);
    }
}

} // namespace Fog::File
