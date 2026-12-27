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

struct ILvec4ub
{
    ILubyte r, g, b, a;
};

struct ILcmyk
{
    ILubyte c, m, y, k;
};

typedef struct ILBuffer
{
    ILsizei size;
    ILubyte data[];
} ILBuffer;

typedef struct ILPalette
{
    ILpalette_type type;
    ILuint count;
    ILsizei size;
    ILubyte data[];
} ILPalette;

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

#define IL_TEXTURE_MAX_LEVELS 32

struct ILTexture
{
    ILtexture_type type;
    ILuint mipmaps;
    struct ILSurface levels[IL_TEXTURE_MAX_LEVELS]; // surfaces[level][depth]
    ILPalette* palette;                             // local palette
};

// 图片层
typedef struct ILLayer
{
    ILenum type;     // 类型
    ILstring name;   // 名字
    ILint x;         // x 坐标
    ILint y;         // y 坐标
    ILint width;     // 宽度
    ILint height;    // 高度
    ILint duration;  // frame display time
    ILenum disposal; // frame disposal mode 帧清除模式

    ILuint texture;  // 对象
    ILuint object;   // 对象

    ILintptr data;   // user data
} ILLayer;

// struct ILExif

typedef struct ILImage
{
    ILimage_encoding type;
    ILuint mode;
    ILenum origin;

    ILuint width;
    ILuint height;
    ILformat format;

    // ILPalette* palette; // global palette
    // ILuint canvas; // background texture

    ILuint layerCount;
    struct ILLayer* layers;

} ILImage;

// 图像格式
typedef ILboolean (*PFN_CheckImage)(ILhandle file);
typedef ILuint (*PFN_LoadImage)(ILhandle file);
typedef ILenum (*PFN_SaveImage)(ILhandle file, const ILImage* image);

typedef struct ILEncodingFunctions
{
    ILimage_encoding type;
    PFN_CheckImage check;
    PFN_LoadImage load;
    PFN_SaveImage save;
    char name[128];
} ILEncodingFunctions;

#define IL_MAX_IMAGE_ENCODING 64

// 上下文环境
typedef struct ILContext
{
    ILenum error;            // 最后错误信息
    ILuint addressAlignment; // 地址对齐
    ILuint rowAlignment;     // 行对齐

    ILint jpegQuality;       // jpeg 压缩品质

    ILiostream stream;
    void* instance;

    ILEncodingFunctions encodings[IL_MAX_IMAGE_ENCODING];

} ILContext;

// 返回上下文环境
ILContext* ilContext();

// 设置最后错误信息
void ilSetErrorImpl(ILerror error, const char* file, size_t line);

#define ilSetError(err) \
    ilSetErrorImpl(err, __FILE__, __LINE__)

// 注册文件格式
ILuint ilRegisterEncoding(ILimage_encoding type, PFN_CheckImage pfnCheck, PFN_LoadImage pfnLoad, PFN_SaveImage pfnSave);

#ifdef __cplusplus
}
#endif

#endif // IL_CORE_H_20260914224604
