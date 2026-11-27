/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_layer.h

 2026-11-27 12:27:56

*/
#ifndef IL_LAYER_H_20261127122756
#define IL_LAYER_H_20261127122756

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 获取纹理指针
ILLayer* ilGetLayerPtr(ILuint id);

// 创建层
ILuint ilCreateLayer(ILlayer_type type, ILint x, ILint y, ILint width, ILint height);

// 删除层
ILboolean ilDeleteLayer(ILuint layer);

#ifdef __cplusplus
}
#endif

#endif // IL_LAYER_H_20261127122756
