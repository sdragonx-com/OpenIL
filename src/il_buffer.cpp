#include "il_buffer.h"
#include "il_image.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 返回缓冲区图像数据大小
ILuint ilBufferSize(ILBuffer* buffer)
{
    if (buffer->data) {
        return 0;
    }

    return buffer->stride * buffer->height * buffer->depth;
}

// 申请缓冲区
ILboolean ilCreateBuffer(ILBuffer* buffer, ILuint width, ILuint height, ILuint depth, ILformat format, const ILvoid* data)
{
    ilDeleteBuffer(buffer);

    /*
    ILpixeltype pixelType;
    ILuint pixelSize = ilSelectDataFormat(format, &pixelType);

    if (pixelSize == 0) {
        // printf(...);
        return IL_FALSE;
    }

    ILuint rowSize = 0;

    switch (pixelType) {
    // 单组件标量类型：像素大小需要根据像素格式计算
    case IL_BYTE:
    case IL_UNSIGNED_BYTE:
    case IL_SHORT:
    case IL_UNSIGNED_SHORT:
    case IL_INT:
    case IL_UNSIGNED_INT:
    case IL_FLOAT:
    case IL_HALF_FLOAT:
        rowSize = width * ilPixelTypeBits(pixelType) / 8;
        break;
    case IL_BITMAP:
        rowSize = width * ilPixelTypeBits(pixelType) / 8;
        break;

    // 打包类型：整个像素打包进一个整数
    case IL_UNSIGNED_SHORT_4_4_4_4:         // 16 bit
    case IL_UNSIGNED_SHORT_5_6_5:           // 16 bit
    case IL_UNSIGNED_INT_24_8:              // 32 bit
    case IL_FLOAT_32_UNSIGNED_INT_24_8_REV: // 64 bit
        rowSize = width * ilPixelTypeBits(pixelType) / 8;
        break;
    default:
        // error...
        return IL_FALSE;
    }
    */

    int rowSize = width * ilFormatBits(format) / 8;

    if (rowSize == 0) {
        return IL_FALSE;
    }

    size_t imageSize = rowSize * height * depth;

    buffer->data = (ILubyte*) ilAlloc(imageSize);
    if (buffer->data) {
        buffer->width  = width;
        buffer->height = height;
        buffer->depth  = depth;
        buffer->stride = rowSize;
        buffer->format = format;
        buffer->size   = imageSize;

        if (data) {
            memcpy(buffer->data, data, imageSize);
        }

        return IL_TRUE;
    }

    return IL_FALSE;
}

// 释放缓冲区
ILboolean ilDeleteBuffer(ILBuffer* buffer)
{
    if (buffer->data) {
        ilFree(buffer->data);
        buffer->data = NULL;
        return IL_TRUE;
    }
    return IL_FALSE;
}

#ifdef __cplusplus
}
#endif
