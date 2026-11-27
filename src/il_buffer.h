/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_buffer.h

 2026-11-12 20:16:37

*/
#ifndef IL_BUFFER_H_20261112201637
#define IL_BUFFER_H_20261112201637

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 申请缓冲区
ILBuffer* ilCreateBuffer(ILsizei size, const ILvoid* data);

// 写入数据
// ILboolean ilBufferData(ILBuffer* buffer, ILuint size, const ILvoid* data);

// 释放缓冲区
ILboolean ilDeleteBuffer(ILBuffer* buffer);

#ifdef __cplusplus
}
#endif

#endif // IL_BUFFER_H_20261112201637
