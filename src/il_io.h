/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_io.h

 2026-09-14 22:53:32

*/
#ifndef IL_IO_H_20260914225332
#define IL_IO_H_20260914225332

#include <UniIL/il.h>

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef void* ILhandle;

uint16_t le_conv16(uint16_t n);
uint32_t le_conv32(uint32_t n);

uint16_t be_conv16(uint16_t n);
uint32_t be_conv32(uint32_t n);

//
//
//

typedef struct
{
    const ILubyte* data;
    size_t size;
    size_t pos;
} ILStream;

//
// 默认读写函数
//

ILhandle ilOpenFile(ILconst_string filename, ILenum access);
void ilCloseFile(ILhandle handle);

ILuint ilReadFile(ILhandle handle, ILubyte* data, ILuint size);
ILuint ilWriteFile(ILhandle handle, const ILubyte* data, ILuint size);
ILuint ilSeekFile(ILhandle handle, ILuint pos, ILseek where);
ILuint ilTellFile(ILhandle handle);
ILboolean ilIsEof(ILhandle handle);

// ILubyte* ilLoadFile(ILhandle handle);

#ifdef __cplusplus
}
#endif

#endif // IL_IO_H_20260914225332
