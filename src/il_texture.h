/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_texture.h

 2026-11-26 22:31:07

*/
#ifndef IL_TEXTURE_H_20261126223107
#define IL_TEXTURE_H_20261126223107

#include "il_core.h"
#include "il_format.h"
#include "il_palette.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 创建纹理
ILuint ilCreateTexture(ILtexture_type type, ILuint width, ILuint height, ILuint depth, ILformat format);

// 删除纹理
ILboolean ilDeleteTexture(ILuint texture);


#ifdef __cplusplus
}
#endif

#endif // IL_TEXTURE_H_20261126223107
