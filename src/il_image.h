/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_image.h

 2026-11-12 20:19:16

*/
#ifndef IL_IMAGE_H_20261112201916
#define IL_IMAGE_H_20261112201916

#include "il_core.h"
#include "il_texture.h"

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
// IL_API int ilPixelTypeBits(ILpixeltype type);

ILImage* ilGetImage(ILuint id); // 获取图片指针

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILformat format);

// 删除图片
IL_API void IL_APIENTRY ilDeleteImage(ILuint image);

// 添加层
IL_API



// 申请调色板
ILPalette* ilCreatePalette(ILpalette_type type, ILuint size, const ILvoid* data);

// 释放调色板
ILboolean ilDeletePalette(ILPalette* palette);

// 获取图片全局调色板数据
IL_API ILubyte* IL_APIENTRY ilGetGlobalPalette(ILuint image);

#ifdef __cplusplus
}
#endif

#endif // IL_IMAGE_H_20261112201916
