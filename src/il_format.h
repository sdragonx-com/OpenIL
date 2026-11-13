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

//
// Bitmap
//

ILboolean ilCheckBmp(ILhandle file);
ILuint ilLoadBmp(ILhandle file);
ILenum ilSaveBmp(ILhandle file, const ILImage* image);


#ifdef __cplusplus
}
#endif

#endif // IL_FORMAT_H_20261112145502
