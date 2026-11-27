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

#include <stdint.h>
#include <string.h>

#include "il_io.h"
#include "il_memory.h"


#ifdef __cplusplus
extern "C"
{
#endif

typedef struct ILPalette
{
    ILpalette_type type; // palette data type
    ILsizei size;        // palette data size
    ILubyte data[];      // palette data
} ILPalette;

typedef struct ILBuffer
{
    ILsizei size;
    ILubyte data[];
} ILBuffer;

struct ILSurface
{
    ILformat format;
    ILuint width;
    ILuint height;
    ILuint depth;
    ILuint stride;
    ILBuffer** buffers;
};


/* IL_TEXTURE_2D:
 *      surfaces[mipmaps][1]
 *
 * IL_TEXTURE_3D
 *      surfaces[mipmaps][depth]
 *
 * IL_TEXTURE_CUBE_MAP
 *      surfaces[mipmaps][6]
 *
 * max texture size: 65536 x 65536
 * mipmaps levels = log2(65536) + 1 = 17
 */

struct ILTexture
{
    ILtexture_type type;
    ILuint mipmaps;
    struct ILSurface levels[32]; // surfaces[level][depth]
    ILPalette* palette;          // local palette
};

// 动画帧
struct ILFrame
{
    ILint x;
    ILint y;
    ILint width;
    ILint height;
    ILuint duration; // frame display time
    ILuint texture;  // texture2D
};

// 图片层
struct ILLayer
{
    ILenum type;
    ILint x;
    ILint y;
    ILint w;
    ILint h;

    ILuint texture;

    /*
    union
    {
        struct
        {
            ILuint count;
            struct ILFrame* frames;
        } animation;
    };
    */
};

//! The Fundamental Image structure
/*! Every bit of information about an image is stored in this internal structure.*/
typedef struct ILImage
{
    ILimage_type type; // image type (in IL enum style)
    ILenum origin;     // origin of the image

    ILformat format;
    ILuint width;
    ILuint height;

    ILuint canvas; // background texture

    ILuint layerCount;
    ILuint* layers;
    // ILPalette* palette; // global palette

    ILuint frameCount;
    struct ILFrame* frames;

    // ILuint          Duration;    // length of the time to display this "frame"
    // ILenum          CubeFlags;   // cube map flags for sides present in chain

    /*


ILuint SizeOfPlane; // SizeOfData in a 2d image, size of each plane slice in a 3d image (in bytes)

ILubyte Bpp;           // bytes per pixel (now number of channels)
    ILubyte Bpc;           // bytes per channel
    ILuint Bps;            // bytes per scanline (components for IL)


    struct ILimage* Mipmaps;     // mipmapped versions of this image terminated by a NULL - usu. NULL
                                // level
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

// 图像格式
typedef ILboolean (*PFN_CheckImage)(ILhandle file);
typedef ILuint (*PFN_LoadImage)(ILhandle file);
typedef ILenum (*PFN_SaveImage)(ILhandle file, const ILImage* image);

typedef struct ILimage_encoding
{
    ILimage_type type;
    PFN_CheckImage check;
    PFN_LoadImage load;
    PFN_SaveImage save;
    char name[128];
} ILimage_encoding;

#define IL_MAX_IMAGE_ENCODING 64

// 上下文环境
typedef struct ILContext
{
    ILimage_encoding encodings[IL_MAX_IMAGE_ENCODING];

    ILiostream stream;
    void* instance;

} ILContext;

// 返回上下文环境
ILContext* ilContext();

// 设置最后错误信息
void ilSetError(ILenum error);

// 注册文件格式
ILuint ilRegisterEncoding(ILimage_type type, PFN_CheckImage pfnCheck, PFN_LoadImage pfnLoad, PFN_SaveImage pfnSave);

#ifdef __cplusplus
}
#endif

#endif // IL_CORE_H_20260914224604
