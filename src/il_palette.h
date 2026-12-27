/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_palette.h

 2026-12-09 01:50:55

*/
#ifndef IL_PALETTE_H_20261209015055
#define IL_PALETTE_H_20261209015055

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 创建调色板
ILPalette* ilCreatePalette(ILpalette_type type, ILuint size, const ILvoid* data);

// 释放调色板
ILboolean ilDeletePalette(ILPalette* palette);

// 获取图片全局调色板数据
// IL_API ILubyte* IL_APIENTRY ilGetGlobalPalette(ILuint image);

// 根据格式读取调色板数据
ILsizei ilReadPalette(ILPalette* palette, ILpalette_type format, ILubyte* data);

#ifdef __cplusplus
}
#endif

#endif // IL_PALETTE_H_20261209015055
