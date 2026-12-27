/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_animation.h

 2026-11-28 22:54:06

*/
#ifndef IL_ANIMATION_H_20261128225406
#define IL_ANIMATION_H_20261128225406

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 获取动画指针
// ILAnimation* ilGetAnimationPtr(ILuint id);

// 创建动画
ILuint ilCreateAnimation();

// 删除动画
ILboolean ilDeleteAnimation(ILuint animation);

// 获取动画参数
ILint ilGetAnimationParameter(ILuint animation, ILenum mode);

// 设置帧数量
ILboolean ilAnimationSetCount(ILuint animation, ILuint count);

// 设置帧纹理
void ilAnimationFrame(ILuint animation, ILuint frame, ILuint texture, ILint x, ILint y, ILint w, ILint h, ILboolean rotate);

// 设置帧纹理
// void ilAnimationFrameOffset(ILuint animation, ILuint frame, ILint x, ILint y);

#ifdef __cplusplus
}
#endif

#endif // IL_ANIMATION_H_20261128225406
