/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_image.h

 2026-11-12 20:19:16

*/
#ifndef IL_IMAGE_H_20261112201916
#define IL_IMAGE_H_20261112201916

#include "il_texture.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILformat format, ILuint layers, ILenum usage);

// 删除图片
IL_API ILboolean IL_APIENTRY ilDeleteImage(ILuint image);

// 设置层数量
ILboolean ilSetLayerCount(ILuint image, ILuint count);

#ifdef __cplusplus
}
#endif

#endif // IL_IMAGE_H_20261112201916
