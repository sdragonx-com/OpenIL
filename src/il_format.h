/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_format.h

 2026-11-12 14:55:02

*/
#ifndef IL_FORMAT_H_20261112145502
#define IL_FORMAT_H_20261112145502

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 获取像素格式的位数
IL_API ILuint IL_APIENTRY ilFormatBits(ILformat format);

// 获取像素格式的通道数量
IL_API int IL_APIENTRY ilFormatChannels(ILformat format);

// 计算行对齐
IL_API ILuint IL_APIENTRY ilFormatRowStride(ILformat format, ILuint width, ILuint align);

// 返回像素格式的像素类型
// IL_API int ilFormatPixelType(ILformat format);

// 返回像素类型位数
// IL_API int ilPixelTypeBits(ILpixeltype type);

#ifdef __cplusplus
}
#endif

#endif // IL_FORMAT_H_20261112145502
