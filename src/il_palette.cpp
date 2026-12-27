#include "il_palette.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 返回调色板格式的位数
ILuint ilPaletteBits(ILpalette_type type)
{
    switch (type) {
    case IL_PALETTE_RGB24:
    case IL_PALETTE_BGR24:
        return 24;
    case IL_PALETTE_RGB32:
    case IL_PALETTE_RGBA32:
    case IL_PALETTE_BGR32:
    case IL_PALETTE_BGRA32:
        return 32;
    default:
        break;
    }
    ilSetError(IL_ERROR_INVALID_PARAM);
    return 0;
}

// 创建调色板
ILPalette* ilCreatePalette(ILpalette_type type, ILuint size, const ILvoid* data)
{
    ILuint channels = 0;
    switch (type) {
    case IL_PALETTE_RGB24:
    case IL_PALETTE_BGR24:
        channels = 3;
        break;
    case IL_PALETTE_RGB32:
    case IL_PALETTE_RGBA32:
    case IL_PALETTE_BGR32:
    case IL_PALETTE_BGRA32:
        channels = 4;
        break;
    default:
        ilSetError(IL_ERROR_INVALID_PARAM);
        return IL_FALSE;
    }

    // 计算数据大小
    ILuint dataSize = channels * size;

    // 申请缓冲区
    ILPalette* palette = (ILPalette*) ilAlloc(sizeof(ILPalette) + dataSize);
    if (!palette) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return IL_FALSE;
    }

    // 复制数据
    if (data) {
        memcpy(palette->data, data, dataSize);
    }

    // 设置属性
    palette->type  = type;
    palette->count = size;
    palette->size  = dataSize;

    return palette;
}

// 释放调色板
ILboolean ilDeletePalette(ILPalette* palette)
{
    if (palette) {
        ilFree(palette);
        return IL_TRUE;
    }
    return IL_FALSE;
}

const ILubyte* ilReadPalettePixel(const ILubyte* data, ILpalette_type format, ILvec4ub* color)
{
    switch (format) {
    case IL_PALETTE_RGB24:
        color->r = data[0];
        color->g = data[1];
        color->b = data[2];
        color->a = 255;
        data += 3;
        break;
    case IL_PALETTE_RGB32:
        color->r = data[0];
        color->g = data[1];
        color->b = data[2];
        color->a = 255;
        data += 4;
        break;
    case IL_PALETTE_RGBA32:
        color->r = data[0];
        color->g = data[1];
        color->b = data[2];
        color->a = data[3];
        data += 4;
        break;
    case IL_PALETTE_BGR24:
        color->r = data[2];
        color->g = data[1];
        color->b = data[0];
        color->a = 255;
        data += 3;
        break;
    case IL_PALETTE_BGR32:
        color->r = data[2];
        color->g = data[1];
        color->b = data[0];
        color->a = 255;
        data += 4;
        break;
    case IL_PALETTE_BGRA32:
        color->r = data[2];
        color->g = data[1];
        color->b = data[0];
        color->a = data[4];
        data += 4;
        break;
    default:
        break; // error
    }
    return data;
}

ILubyte* ilWritePalettePixel(ILubyte* data, ILpalette_type format, const ILvec4ub* color)
{
    switch (format) {
    case IL_PALETTE_RGB24:
        data[0] = color->r;
        data[1] = color->g;
        data[2] = color->b;
        data += 3;
        break;
    case IL_PALETTE_RGB32:
        data[0] = color->r;
        data[1] = color->g;
        data[2] = color->b;
        data[3] = 255;
        data += 4;
        break;
    case IL_PALETTE_RGBA32:
        data[0] = color->r;
        data[1] = color->g;
        data[2] = color->b;
        data[3] = color->a;
        data += 4;
        break;
    case IL_PALETTE_BGR24:
        data[2] = color->r;
        data[1] = color->g;
        data[0] = color->b;
        data += 3;
        break;
    case IL_PALETTE_BGR32:
        data[2] = color->r;
        data[1] = color->g;
        data[0] = color->b;
        data[3] = 255;
        data += 4;
        break;
    case IL_PALETTE_BGRA32:
        data[2] = color->r;
        data[1] = color->g;
        data[0] = color->b;
        data[3] = color->a;
        data += 4;
        break;
    default:
        break; // error
    }
    return data;
}

// 根据格式读取调色板数据
ILsizei ilReadPalette(ILPalette* palette, ILpalette_type format, ILubyte* data)
{
    const ILubyte* src = palette->data;
    ILubyte* dst       = data;
    ILvec4ub color;
    for (ILsizei i = 0; i < palette->count; ++i) {
        src = ilReadPalettePixel(src, palette->type, &color);
        dst = ilWritePalettePixel(dst, format, &color);
    }


    switch (format) {
    case IL_PALETTE_NONE:
        break;
    case IL_PALETTE_RGB24:
        break;
    case IL_PALETTE_RGB32:
        break;
    case IL_PALETTE_RGBA32:
        break;
    case IL_PALETTE_BGR24:
        break;
    case IL_PALETTE_BGR32:
        break;
    case IL_PALETTE_BGRA32:
        break;
    }

    return palette->count;
}

#ifdef __cplusplus
}
#endif
