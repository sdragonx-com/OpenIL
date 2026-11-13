/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_image.h

 2026-11-12 20:19:16

*/
#ifndef IL_IMAGE_H_20261112201916
#define IL_IMAGE_H_20261112201916

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 获取像素格式的位数
IL_API int ilFormatBits(ILformat format);

// 获取像素格式的通道数量
IL_API int ilFormatChannels(ILformat format);

// 返回像素格式的像素类型
IL_API int ilFormatPixelType(ILformat format);

// 返回像素类型位数
IL_API int ilPixelTypeBits(ILpixeltype type);


#ifdef __cplusplus
}
#endif

#endif // IL_IMAGE_H_20261112201916
