#include "il_buffer.h"
#include "il_image.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 申请缓冲区
ILBuffer* ilCreateBuffer(ILsizei size, const ILvoid* data)
{
    // 申请空间
    ILBuffer* buffer = (ILBuffer*) ilAlloc(sizeof(ILBuffer) + size);
    if (!buffer) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return NULL;
    }

    // 复制像素数据
    if (data) {
        memcpy(buffer->data, data, size);
    }

    // 设置属性
    buffer->size = size;

    return buffer;
}

// 释放缓冲区
ILboolean ilDeleteBuffer(ILBuffer* buffer)
{
    if (buffer) {
        buffer->size = 0xDEAD;
        ilFree(buffer);
        return IL_TRUE;
    }
    return IL_FALSE;
}

#ifdef __cplusplus
}
#endif
