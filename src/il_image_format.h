/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_image_format.h

 2026-11-30 20:34:52

*/
#ifndef IL_IMAGE_FORMAT_H_20261130203452
#define IL_IMAGE_FORMAT_H_20261130203452

#include "il_core.h"

#ifdef __cplusplus
extern "C"
{
#endif

// Bitmap
ILboolean ilCheckBmp(ILhandle file);
ILuint ilLoadBmp(ILhandle file);
ILenum ilSaveBmp(ILhandle file, const ILImage* image);

// jpeg
ILboolean ilCheckJpeg(ILhandle file);
ILuint ilLoadJpeg(ILhandle file);
ILuint ilLoadJpegData(const ILubyte* data, ILsizei size);
ILenum ilSaveJpeg(ILhandle file, const ILImage* image);

// png
ILboolean ilCheckPng(ILhandle file);
ILuint ilLoadPng(ILhandle file);
ILenum ilSavePng(ILhandle file, const ILImage* image);

// gif
ILboolean ilCheckGif(ILhandle file);
ILuint ilLoadGif(ILhandle file);
ILenum ilSaveGif(ILhandle file, const ILImage* image);

#ifdef __cplusplus
}
#endif

#endif // IL_IMAGE_FORMAT_H_20261130203452
