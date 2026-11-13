/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_core.h

 2026-09-14 22:46:04

 对齐要求 (alignment)	硬件规定每行起始地址必须是这个值的倍数	64、256、4
rowPitch	满足对齐后，一行实际占用的总字节数	1024、2048、512

*/
#ifndef IL_CORE_H_20260914224604
#define IL_CORE_H_20260914224604

#include "il_config.h"

#include <UniIL/il.h>

#include <string.h>

#include "il_io.h"
#include "il_memory.h"


#ifdef __cplusplus
extern "C"
{
#endif

//! Basic Palette struct
typedef struct ILPalette
{
    ILpalettetype type; // the palette types in il.h (0x0500 range)
    ILuint size;        // size of the palette (in bytes)
    ILubyte* data;      // the image palette (if any)
} ILPalette;

typedef struct ILBuffer
{
    ILenum flags;
    ILuint width;    // the image's width
    ILuint height;   // the image's height
    ILuint depth;    // the image's depth
    ILuint stride;   // alignment length of data rows
    ILformat format; // image format (in IL enum style)
    ILuint size;     // the total size of the data (in bytes)
    ILubyte* data;   // the image data
} ILBuffer;

//! The Fundamental Image structure
/*! Every bit of information about an image is stored in this internal structure.*/
typedef struct ILImage
{
    // ILenum flags;
    // ILuint width;    // the image's width
    // ILuint height;   // the image's height
    // ILuint depth;    // the image's depth
    // ILFormat format; // image format (in IL enum style)
    // ILubyte* data;   // the image data
    // ILuint size;     // the total size of the data (in bytes)

    ILimage_type type; // image type (in IL enum style)
    ILenum origin;    // origin of the image
    ILBuffer buffer;


    ILPalette palette; // palette details

    // ILuint          Duration;    // length of the time to display this "frame"
    // ILenum          CubeFlags;   // cube map flags for sides present in chain

    /*


ILuint SizeOfPlane; // SizeOfData in a 2d image, size of each plane slice in a 3d image (in bytes)

ILubyte Bpp;           // bytes per pixel (now number of channels)
    ILubyte Bpc;           // bytes per channel
    ILuint Bps;            // bytes per scanline (components for IL)


    struct ILimage* Mipmaps;     // mipmapped versions of this image terminated by a NULL - usu. NULL
    struct ILimage* Next;        // next image in the chain - usu. NULL
    struct ILimage* Faces;       // next cubemap face in the chain - usu. NULL
    struct ILimage* Layers;      // subsequent layers in the chain - usu. NULL


    ILuint*         AnimList;    // animation list
    ILuint          AnimSize;    // animation list size
    void*           Profile;     // colour profile
    ILuint          ProfileSize; // colour profile size
    ILuint          OffX;        // x-offset of the image
    ILuint          OffY;        // y-offset of the image
    ILubyte*        DxtcData;    // compressed data
    ILenum          DxtcFormat;  // compressed data format
    ILuint          DxtcSize;    // compressed data size
    */
} ILImage;

// 设置最后错误信息
void ilSetError(ILenum error);


ILuint ilGenerateID();           // 申请索引
ILboolean ilDeleteID(ILuint id); // 删除索引
ILImage* ilGetImage(ILuint id);  // 获取图片


#ifdef __cplusplus
}
#endif

#endif // IL_CORE_H_20260914224604
