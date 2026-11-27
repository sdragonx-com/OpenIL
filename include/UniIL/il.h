/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il.h

 2026-09-10 00:29:29

*/
#ifndef IL_H_20260910002929
#define IL_H_20260910002929

#include <limits.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif

// clang-format off

typedef unsigned int   ILenum;
typedef unsigned char  ILboolean;
typedef unsigned int   ILbitfield;
typedef signed char    ILbyte;
typedef signed short   ILshort;
typedef int     	   ILint;
typedef size_t         ILsizei;
typedef unsigned char  ILubyte;
typedef unsigned short ILushort;
typedef unsigned int   ILuint;
typedef float          ILfloat;
typedef float          ILclampf;
typedef double         ILdouble;
typedef double         ILclampd;
typedef void           ILvoid;

#ifdef _MSC_VER
    typedef __int64                ILint64;
    typedef unsigned __int64       ILuint64;
#else
    typedef long long int          ILint64;
    typedef long long unsigned int ILuint64;
#endif

typedef char        ILchar;
typedef char*       ILstring;
typedef const char* ILconst_string;
typedef void*       ILhandle;

#define IL_NONE  0
#define IL_FALSE 0
#define IL_TRUE  1

typedef struct ILRect
{
    ILint x;
    ILint y;
    ILint w;
    ILint h;
} ILRect;

/*
// Pixel types
typedef enum ILpixeltype
{
    IL_BYTE           = 0x1400,
    IL_UNSIGNED_BYTE  = 0x1401,
    IL_SHORT          = 0x1402,
    IL_UNSIGNED_SHORT = 0x1403,
    IL_INT            = 0x1404,
    IL_UNSIGNED_INT   = 0x1405,
    IL_FLOAT          = 0x1406,
    IL_DOUBLE         = 0x140A,
    IL_HALF           = 0x140B,
    IL_HALF_FLOAT     = 0x140B,
    IL_BITMAP         = 0x1A00,
    IL_INDEX1         = 0x80E2, // GL_COLOR_INDEX1 (!GLES2)
    IL_INDEX2         = 0x80E3, // GL_COLOR_INDEX2 (!GLES2)
    IL_INDEX4         = 0x80E4, // GL_COLOR_INDEX4 (!GLES2)
    IL_INDEX8         = 0x80E5, // GL_COLOR_INDEX8 (!GLES2)

    IL_UNSIGNED_SHORT_4_4_4_4         = 0x8033,
    // IL_UNSIGNED_SHORT_5_5_5_1         = 0x8034,
    IL_UNSIGNED_SHORT_5_6_5           = 0x8363,
    // GL_UNSIGNED_INT_2_10_10_10_REV    = 0x8368,
    IL_UNSIGNED_INT_24_8              = 0x84FA,
    IL_FLOAT_32_UNSIGNED_INT_24_8_REV = 0x8DAD,

} ILdata_type;
*/

//  Matching OpenGL texture sized internal format
typedef enum ILformat
{
    IL_FORMAT_NONE = 0,

    // signed normalized formats (sampler2D)
    IL_FORMAT_R8_SNORM          = 0x8F94, // GL_R8_SNORM
    IL_FORMAT_RG8_SNORM         = 0x8F95, // GL_RG8_SNORM
    IL_FORMAT_RGB8_SNORM        = 0x8F96, // GL_RGB8_SNORM
    IL_FORMAT_RGBA8_SNORM       = 0x8F97, // GL_RGBA8_SNORM

    IL_FORMAT_R16_SNORM         = 0x8F98, // GL_R16_SNORM
    IL_FORMAT_RG16_SNORM        = 0x8F99, // GL_RG16_SNORM
    IL_FORMAT_RGB16_SNORM       = 0x8F9A, // GL_RGB16_SNORM
    IL_FORMAT_RGBA16_SNORM      = 0x8F9B, // GL_RGBA16_SNORM

    // unsigned normalized formats (sampler2D)
    IL_FORMAT_R8_UNORM          = 0x8229, // GL_R8
    IL_FORMAT_RG8_UNORM         = 0x822B, // GL_RG8
    IL_FORMAT_RGB8_UNORM        = 0x8051, // GL_RGB8
    IL_FORMAT_RGBA8_UNORM       = 0x8058, // GL_RGBA8

    IL_FORMAT_R16_UNORM         = 0x822A, // GL_R16
    IL_FORMAT_RG16_UNORM        = 0x822C, // GL_RG16
    IL_FORMAT_RGB16_UNORM       = 0x8054, // GL_RGB16
    IL_FORMAT_RGBA16_UNORM      = 0x805B, // GL_RGBA16

    // signed integer formats (isampler2D)
    IL_FORMAT_R8I               = 0x8231, // GL_R8I
    IL_FORMAT_RG8I              = 0x8237, // GL_RG8I
    IL_FORMAT_RGB8I             = 0x8D8F, // GL_RGB8I
    IL_FORMAT_RGBA8I            = 0x8D8E, // GL_RGBA8I

    IL_FORMAT_R16I              = 0x8233, // GL_R16I
    IL_FORMAT_RG16I             = 0x8239, // GL_RG16I
    IL_FORMAT_RGB16I            = 0x8D89, // GL_RGB16I
    IL_FORMAT_RGBA16I           = 0x8D88, // GL_RGBA16I

    IL_FORMAT_R32I              = 0x8235, // GL_R32I
    IL_FORMAT_RG32I             = 0x823B, // GL_RG32I
    IL_FORMAT_RGB32I            = 0x8D83, // GL_RGB32I
    IL_FORMAT_RGBA32I           = 0x8D82, // GL_RGBA32I

    // unsigned integer formats (uisampler2D)
    IL_FORMAT_R8UI              = 0x8232, // GL_R8UI
    IL_FORMAT_RG8UI             = 0x8238, // GL_RG8UI
    IL_FORMAT_RGB8UI            = 0x8D7D, // GL_RGB8UI
    IL_FORMAT_RGBA8UI           = 0x8D7C, // GL_RGBA8UI

    IL_FORMAT_R16UI             = 0x8234, // GL_R16UI
    IL_FORMAT_RG16UI            = 0x823A, // GL_RG16UI
    IL_FORMAT_RGB16UI           = 0x8D77, // GL_RGB16UI
    IL_FORMAT_RGBA16UI          = 0x8D76, // GL_RGBA16UI

    IL_FORMAT_R32UI             = 0x8236, // GL_R32UI
    IL_FORMAT_RG32UI            = 0x823C, // GL_RG32UI
    IL_FORMAT_RGB32UI           = 0x8D71, // GL_RGB32UI
    IL_FORMAT_RGBA32UI          = 0x8D70, // GL_RGBA32UI

    // floating point formats (sampler2D)
    IL_FORMAT_R16F              = 0x822D, // GL_R16F
    IL_FORMAT_RG16F             = 0x822F, // GL_RG16F
    IL_FORMAT_RGB16F            = 0x881B, // GL_RGB16F
    IL_FORMAT_RGBA16F           = 0x881A, // GL_RGBA16F

    IL_FORMAT_R32F              = 0x822E, // GL_R32F
    IL_FORMAT_RG32F             = 0x8230, // GL_RG32F
    IL_FORMAT_RGB32F            = 0x8815, // GL_RGB32F
    IL_FORMAT_RGBA32F           = 0x8814, // GL_RGBA32F

    // packed formats
    IL_FORMAT_RGB9E5            = 0x8C3D, // GL_RGB9_E5
    IL_FORMAT_RG11B10F          = 0x8C3A, // GL_R11F_G11F_B10F
    IL_FORMAT_RG3B2             = 0x2A10, // GL_R3_G3_B2
    IL_FORMAT_R5G6B5            = 0x8D62, // GL_RGB565
    IL_FORMAT_RGB5A1            = 0x8057, // GL_RGB5_A1
    IL_FORMAT_RGBA4             = 0x8056, // GL_RGBA4
    IL_FORMAT_RGB10A2           = 0x906F, // GL_RGB10_A2UI

    // depth formats
    IL_FORMAT_D16               = 0x81A5, // GL_DEPTH_COMPONENT16
    IL_FORMAT_D24               = 0x81A6, // GL_DEPTH_COMPONENT24
    IL_FORMAT_D24S8             = 0x88F0, // GL_DEPTH24_STENCIL8
    IL_FORMAT_D32               = 0x81A7, // GL_DEPTH_COMPONENT32
    IL_FORMAT_D32F              = 0x8CAC, // GL_DEPTH_COMPONENT32F
    IL_FORMAT_D32FS8X24         = 0x8CAD, // GL_DEPTH32F_STENCIL8
    IL_FORMAT_S8                = 0x8D48, // GL_STENCIL_INDEX8

    // compressed formats
    IL_FORMAT_RGB_DXT1                       = 0x83F0, // GL_COMPRESSED_RGB_S3TC_DXT1_EXT
    IL_FORMAT_RGBA_DXT1                      = 0x83F1, // GL_COMPRESSED_RGBA_S3TC_DXT1_EXT
    IL_FORMAT_RGBA_DXT3                      = 0x83F2, // GL_COMPRESSED_RGBA_S3TC_DXT3_EXT
    IL_FORMAT_RGBA_DXT5                      = 0x83F3, // GL_COMPRESSED_RGBA_S3TC_DXT5_EXT
    IL_FORMAT_R_ATI1N_UNORM                  = 0x8DBB, // GL_COMPRESSED_RED_RGTC1
    IL_FORMAT_R_ATI1N_SNORM                  = 0x8DBC, // GL_COMPRESSED_SIGNED_RED_RGTC1
    IL_FORMAT_RG_ATI2N_UNORM                 = 0x8DBD, // GL_COMPRESSED_RG_RGTC2
    IL_FORMAT_RG_ATI2N_SNORM                 = 0x8DBE, // GL_COMPRESSED_SIGNED_RG_RGTC2
    IL_FORMAT_RGB_BP_UNSIGNED_FLOAT          = 0x8E8F, // GL_COMPRESSED_RGB_BPTC_UNSIGNED_FLOAT_ARB
    IL_FORMAT_RGB_BP_SIGNED_FLOAT            = 0x8E8E, // GL_COMPRESSED_RGB_BPTC_SIGNED_FLOAT_ARB
    IL_FORMAT_RGB_BP_UNORM                   = 0x8E8C, // GL_COMPRESSED_RGBA_BPTC_UNORM_ARB
    IL_FORMAT_R11_EAC_UNORM                  = 0x9270, // GL_COMPRESSED_R11_EAC
    IL_FORMAT_R11_EAC_SNORM                  = 0x9271, // GL_COMPRESSED_SIGNED_R11_EAC
    IL_FORMAT_RG11_EAC_UNORM                 = 0x9272, // GL_COMPRESSED_RG11_EAC
    IL_FORMAT_RG11_EAC_SNORM                 = 0x9273, // GL_COMPRESSED_SIGNED_RG11_EAC
    IL_FORMAT_RGB8_ETC2                      = 0x9274, // GL_COMPRESSED_RGB8_ETC2
    IL_FORMAT_SRGB8_ETC2                     = 0x9275, // GL_COMPRESSED_SRGB8_ETC2
    IL_FORMAT_RGB8_PunchThrough_Alpha1_ETC2  = 0x9276, // GL_COMPRESSED_RGB8_PUNCHTHROUGH_ALPHA1_ETC2
    IL_FORMAT_SRGB8_PunchThrough_Alpha1_ETC2 = 0x9277, // GL_COMPRESSED_SRGB8_PUNCHTHROUGH_ALPHA1_ETC2
    IL_FORMAT_RGBA8_ETC2_EAC                 = 0x9278, // GL_COMPRESSED_RGBA8_ETC2_EAC
    IL_FORMAT_SRGB8_Alpha8_ETC2_EAC          = 0x9279, // GL_COMPRESSED_SRGB8_ALPHA8_ETC2_EAC
    IL_FORMAT_RGB8_ETC1                      = 0x8D64, // GL_ETC1_RGB8_OES
    IL_FORMAT_RGBA_ASTC_4x4                  = 0x93B0, // GL_COMPRESSED_RGBA_ASTC_4x4_KHR
    IL_FORMAT_RGBA_ASTC_5x4                  = 0x93B1, // GL_COMPRESSED_RGBA_ASTC_5x4_KHR
    IL_FORMAT_RGBA_ASTC_5x5                  = 0x93B2, // GL_COMPRESSED_RGBA_ASTC_5x5_KHR
    IL_FORMAT_RGBA_ASTC_6x5                  = 0x93B3, // GL_COMPRESSED_RGBA_ASTC_6x5_KHR
    IL_FORMAT_RGBA_ASTC_6x6                  = 0x93B4, // GL_COMPRESSED_RGBA_ASTC_6x6_KHR
    IL_FORMAT_RGBA_ASTC_8x5                  = 0x93B5, // GL_COMPRESSED_RGBA_ASTC_8x5_KHR
    IL_FORMAT_RGBA_ASTC_8x6                  = 0x93B6, // GL_COMPRESSED_RGBA_ASTC_8x6_KHR
    IL_FORMAT_RGBA_ASTC_8x8                  = 0x93B7, // GL_COMPRESSED_RGBA_ASTC_8x8_KHR
    IL_FORMAT_RGBA_ASTC_10x5                 = 0x93B8, // GL_COMPRESSED_RGBA_ASTC_10x5_KHR
    IL_FORMAT_RGBA_ASTC_10x6                 = 0x93B9, // GL_COMPRESSED_RGBA_ASTC_10x6_KHR
    IL_FORMAT_RGBA_ASTC_10x8                 = 0x93BA, // GL_COMPRESSED_RGBA_ASTC_10x8_KHR
    IL_FORMAT_RGBA_ASTC_10x10                = 0x93BB, // GL_COMPRESSED_RGBA_ASTC_10x10_KHR
    IL_FORMAT_RGBA_ASTC_12x10                = 0x93BC, // GL_COMPRESSED_RGBA_ASTC_12x10_KHR
    IL_FORMAT_RGBA_ASTC_12x12                = 0x93BD, // GL_COMPRESSED_RGBA_ASTC_12x12_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_4x4          = 0x93D0, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_4x4_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_5x4          = 0x93D1, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_5x4_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_5x5          = 0x93D2, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_5x5_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_6x5          = 0x93D3, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_6x5_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_6x6          = 0x93D4, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_6x6_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_8x5          = 0x93D5, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_8x5_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_8x6          = 0x93D6, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_8x6_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_8x8          = 0x93D7, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_8x8_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_10x5         = 0x93D8, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_10x5_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_10x6         = 0x93D9, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_10x6_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_10x8         = 0x93DA, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_10x8_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_10x10        = 0x93DB, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_10x10_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_12x10        = 0x93DC, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_12x10_KHR
    IL_FORMAT_SRGB8_Alpha8_ASTC_12x12        = 0x93DD, // GL_COMPRESSED_SRGB8_ALPHA8_ASTC_12x12_KHR

    // sRGB formats (normalized)
    IL_FORMAT_SRGB8             = 0x8C41, // GL_SRGB8
    IL_FORMAT_SRGB8_ALPHA8      = 0x8C43, // GL_SRGB8_ALPHA8
    IL_FORMAT_SRGB_DXT1         = 0x8C4C, // GL_COMPRESSED_SRGB_S3TC_DXT1_EXT
    IL_FORMAT_SRGB_ALPHA_DXT1   = 0x8C4D, // GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT
    IL_FORMAT_SRGB_ALPHA_DXT3   = 0x8C4E, // GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT
    IL_FORMAT_SRGB_ALPHA_DXT5   = 0x8C4F, // GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT
    IL_FORMAT_SRGB_BP_UNORM     = 0x8E8D, // GL_COMPRESSED_SRGB_ALPHA_BPTC_UNORM_ARB

    // compatible format
    IL_FORMAT_BITMAP            = 0x1A00, // GL_BITMAP (!GLES2)
    // IL_FORMAT_INDEX             = 0x1900, // GL_COLOR_INDEX (!GLES2)
    IL_FORMAT_STENCIL           = 0x1901, // -GL_STENCIL_INDEX
    IL_FORMAT_DEPTH             = 0x1902, // -GL_DEPTH_COMPONENT
    IL_FORMAT_RED               = 0x1903, // -GL_RED
    IL_FORMAT_GREEN             = 0x1904, // -GL_GREEN
    IL_FORMAT_BLUE              = 0x1905, // -GL_BLUE
    IL_FORMAT_ALPHA             = 0x1906, // -GL_ALPHA
    IL_FORMAT_RG                = 0x8227, // -GL_RG
    IL_FORMAT_RGB               = 0x1907, // GL_RGB
    IL_FORMAT_RGBA              = 0x1908, // GL_RGBA

    IL_FORMAT_LUMINANCE         = 0x1909, // GL_LUMINANCE
    IL_FORMAT_LUMINANCE_ALPHA   = 0x190A, // GL_LUMINANCE_ALPHA

    // GL_ALPHA4 0x803B
    IL_FORMAT_ALPHA8            = 0x803C, // GL_ALPHA8
    IL_FORMAT_ALPHA16           = 0x803E, // GL_ALPHA16

    // GL_LUMINANCE4 0x803F
    IL_FORMAT_LUMINANCE8        = 0x8040, // GL_LUMINANCE8  (!GLES2)
    IL_FORMAT_LUMINANCE16       = 0x8042, // GL_LUMINANCE16 (!GLES2)

    // GL_LUMINANCE4_ALPHA4 0x8043
    // GL_LUMINANCE8_ALPHA8 0x8045
    // GL_LUMINANCE16_ALPHA16 0x8048

    // IL_FORMAT_ABGR              = 0x8000, // (!GLES2)
    IL_FORMAT_BGR               = 0x80E0, // (!GLES2)
    IL_FORMAT_BGRA              = 0x80E1, // (!GLES2)
    IL_FORMAT_INDEX1            = 0x80E2, // GL_COLOR_INDEX1 (!GLES2)
    IL_FORMAT_INDEX2            = 0x80E3, // GL_COLOR_INDEX2 (!GLES2)
    IL_FORMAT_INDEX4            = 0x80E4, // GL_COLOR_INDEX4 (!GLES2)
    IL_FORMAT_INDEX8            = 0x80E5, // GL_COLOR_INDEX8 (!GLES2)
    IL_FORMAT_RGB565            = 0x8D62, // GL_RGB565

    // GL_BGR_INTEGER 0x8D9A
    // GL_BGRA_INTEGER 0x8D9B
    // GL_BGRA8_EXT 0x93A1

} ILformat;

// Channel types
typedef enum ILchannel
{
    IL_CHANNEL_RED     = 0x01,
    IL_CHANNEL_GREEN   = 0x02,
    IL_CHANNEL_BLUE    = 0x04,
    IL_CHANNEL_ALPHA   = 0x08,

    IL_CHANNEL_DEPTH   = 0x10,
    IL_CHANNEL_STENCIL = 0x20,

} ILchannel;

// Palette types
typedef enum ILpalette_type
{
    IL_PALETTE_NONE,
    IL_PALETTE_RGB24,
    IL_PALETTE_RGB32,
    IL_PALETTE_RGBA32,
    IL_PALETTE_BGR24,
    IL_PALETTE_BGR32,
    IL_PALETTE_BGRA32,
} ILpalette_type;

// Image types
typedef enum ILimage_type
{
    IL_IMAGE_UNKNOWN   = 0x0000,
    IL_IMAGE_BLP       = 0x044C, //!< Blizzard Texture Format - .blp extension
    IL_IMAGE_BMP       = 0x0420, //!< Microsoft Windows Bitmap - .bmp extension
    IL_IMAGE_CHEAD     = 0x042F, //!< C-Style Header - .h extension
    IL_IMAGE_CUT       = 0x0421, //!< Dr. Halo - .cut extension
    IL_IMAGE_DCX       = 0x0438, //!< ZSoft Multi-PCX - .dcx extension
    IL_IMAGE_DDS       = 0x0437, //!< DirectDraw Surface - .dds extension
    IL_IMAGE_DICOM     = 0x044A, //!< Digital Imaging and Communications in Medicine (DICOM) - .dcm and .dicom extensions
    IL_IMAGE_DOOM      = 0x0422, //!< DooM walls - no specific extension
    IL_IMAGE_DOOM_FLAT = 0x0423, //!< DooM flats - no specific extension
    IL_IMAGE_DPX       = 0x0450, //!< Digital Picture Exchange - .dpx extension
    IL_IMAGE_EXIF      = 0x043A, //!<
    IL_IMAGE_EXR       = 0x0442, //!< OpenEXR - .exr extension
    IL_IMAGE_FITS      = 0x0449, //!< Flexible Image Transport System - .fit and .fits extensions
    IL_IMAGE_FTX       = 0x044D, //!< Heavy Metal: FAKK2 Texture - .ftx extension
    IL_IMAGE_GIF       = 0x0436, //!< Graphics Interchange Format - .gif extension
    IL_IMAGE_HDR       = 0x043F, //!< Radiance High Dynamic Range - .hdr extension
    IL_IMAGE_ICNS      = 0x0440, //!< Macintosh Icon - .icns extension
    IL_IMAGE_ICO       = 0x0424, //!< Microsoft Windows Icons and Cursors - .ico and .cur extensions
    IL_IMAGE_IFF       = 0x0447, //!< Interchange File Format - .iff extension
    IL_IMAGE_ILBM      = 0x0426, //!< Amiga IFF (FORM ILBM) - .iff, .ilbm, .lbm extensions
    IL_IMAGE_IWI       = 0x044B, //!< Call of Duty Infinity Ward Image - .iwi extension
    IL_IMAGE_JFIF      = 0x0425, //!<
    IL_IMAGE_JNG       = 0x0435, //!<
    IL_IMAGE_JP2       = 0x0441, //!< Jpeg 2000 - .jp2 extension
    IL_IMAGE_JPG       = 0x0425, //!< JPEG - .jpg, .jpe and .jpeg extensions
    IL_IMAGE_KTX       = 0x0453, //!< Khronos Texture - .ktx extension
    IL_IMAGE_LIF       = 0x0434, //!< Homeworld Texture - .lif extension
    IL_IMAGE_MDL       = 0x0431, //!< Half-Life Model Texture - .mdl extension
    IL_IMAGE_MNG       = 0x0435, //!< Multiple-image Network Graphics - .mng extension
    IL_IMAGE_MP3       = 0x0452, //!< MPEG-1 Audio Layer 3 - .mp3 extension
    IL_IMAGE_PCD       = 0x0427, //!< Kodak PhotoCD - .pcd extension
    IL_IMAGE_PCX       = 0x0428, //!< ZSoft PCX - .pcx extension
    IL_IMAGE_PIC       = 0x0429, //!< PIC - .pic extension
    IL_IMAGE_PIX       = 0x043C, //!< PIX - .pix extension
    IL_IMAGE_PNG       = 0x042A, //!< Portable Network Graphics - .png extension
    IL_IMAGE_PNM       = 0x042B, //!< Portable Any Map - .pbm, .pgm, .ppm and .pnm extensions
    IL_IMAGE_PSD       = 0x0439, //!< Adobe PhotoShop - .psd extension
    IL_IMAGE_PSP       = 0x043B, //!< PaintShop Pro - .psp extension
    IL_IMAGE_PXR       = 0x043D, //!< Pixar - .pxr extension
    IL_IMAGE_RAW       = 0x0430, //!< Raw Image Data - any extension
    IL_IMAGE_ROT       = 0x044E, //!< Homeworld 2 - Relic Texture - .rot extension
    IL_IMAGE_SGI       = 0x042C, //!< Silicon Graphics - .sgi, .bw, .rgb and .rgba extensions
    IL_IMAGE_SUN       = 0x0446, //!< Sun Raster - .sun, .ras, .rs, .im1, .im8, .im24 and .im32 extensions
    IL_IMAGE_TEXTURE   = 0x044F, //!< Medieval II: Total War Texture - .texture extension
    IL_IMAGE_TGA       = 0x042D, //!< TrueVision Targa File - .tga, .vda, .icb and .vst extensions
    IL_IMAGE_TIF       = 0x042E, //!< Tagged Image File Format - .tif and .tiff extensions
    IL_IMAGE_TPL       = 0x0448, //!< Gamecube Texture - .tpl extension
    IL_IMAGE_UTX       = 0x0451, //!< Unreal (and Unreal Tournament) Texture - .utx extension
    IL_IMAGE_VTF       = 0x0444, //!< Valve Texture Format - .vtf extension
    IL_IMAGE_WAL       = 0x0432, //!< Quake 2 Texture - .wal extension
    IL_IMAGE_WBMP      = 0x0445, //!< Wireless Bitmap - .wbmp extension
    IL_IMAGE_WDP       = 0x0443, //!< Microsoft HD Photo - .wdp and .hdp extension
    IL_IMAGE_XPM       = 0x043E, //!< X Pixel Map - .xpm extension

} ILimage_type;

typedef enum ILtexture_type {
    // GL_TEXTURE_1D 0x0DE0
    IL_TEXTURE_2D       = 0x0DE1, // GL_TEXTURE_2D
    IL_TEXTURE_2D_ARRAY = 0x8C1A, // GL_TEXTURE_2D_ARRAY
    IL_TEXTURE_3D       = 0x806F, // GL_TEXTURE_3D
    IL_TEXTURE_CUBE_MAP = 0x8513, // GL_TEXTURE_CUBE_MAP
    // GL_TEXTURE_CUBE_MAP_ARRAY_EXT 0x9009
    //#define GL_TEXTURE_CUBE_MAP_POSITIVE_X 0x8515
    //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_X 0x8516
    //#define GL_TEXTURE_CUBE_MAP_POSITIVE_Y 0x8517
    //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Y 0x8518
    //#define GL_TEXTURE_CUBE_MAP_POSITIVE_Z 0x8519
    //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Z 0x851A
} ILtexture_type;

// clang-format on

enum ILimage_attribute
{
    IL_IMAGE_TYPE,
    IL_IMAGE_WIDTH,
    IL_IMAGE_HEIGHT,
    IL_IMAGE_FORMAT,
    IL_IMAGE_STRIDE,
    IL_IMAGE_SIZE_OF_DATA,
    // IL_IMAGE_DATA,

    IL_IMAGE_LAYER_COUNT,


    IL_IMAGE_PIXEL_BYTES,
    IL_IMAGE_PIXEL_BITS,

    IL_IMAGE_FRAME_COUNT,

    IL_IMAGE_FRAME_OFFSET_X,
    IL_IMAGE_FRAME_OFFSET_Y,
    IL_IMAGE_FRAME_WIDTH,
    IL_IMAGE_FRAME_HEIGHT,
    IL_IMAGE_FRAME_DELAY,
    IL_IMAGE_FRAME_TEXTURE,

    IL_PALETTE_TYPE,
    IL_PALETTE_SIZE,
    IL_PALETTE_BPP,
    IL_PALETTE_NUM_COLS,
    IL_PALETTE_BASE_TYPE,
};

enum ILlayer_attribute
{
};

// #define IL_JASC_PAL 0x0475 //!< PaintShop Pro Palette

// #define IL_LIMIT(x, m, M) (x < m ? m : (x > M ? M : x))
// #define IL_CLAMP(x)       IL_LIMIT(x, 0, 1)

#define IL_VENDOR   0x1F00
#define IL_LOAD_EXT 0x1F01
#define IL_SAVE_EXT 0x1F02


// Attribute Bits
// #define IL_ORIGIN_BIT          0x00000001
// #define IL_FILE_BIT            0x00000002
// #define IL_PAL_BIT             0x00000004
// #define IL_FORMAT_BIT          0x00000008
// #define IL_TYPE_BIT            0x00000010
// #define IL_COMPRESS_BIT        0x00000020
// #define IL_LOADFAIL_BIT        0x00000040
// #define IL_FORMAT_SPECIFIC_BIT 0x00000080
// #define IL_ALL_ATTRIB_BITS     0x000FFFFF



// Error Types
enum ILerror
{
    IL_OK = 0,

    IL_ERROR_OUT_OF_MEMORY,
    IL_ERROR_INVALID_OBJECT,
    IL_ERROR_INVALID_PARAM,
    IL_ERROR_INVALID_ENUM,

    IL_ERROR_COLOR_FORMAT,
    IL_ERROR_IMAGE_ENCODING,

    IL_ERROR_OPEN_FILE,
};

/*
#define IL_NO_ERROR             0x0000
#define IL_INVALID_ENUM         0x0501
#define IL_OUT_OF_MEMORY        0x0502
#define IL_FORMAT_NOT_SUPPORTED 0x0503
#define IL_INTERNAL_ERROR       0x0504
#define IL_INVALID_VALUE        0x0505
#define IL_ILLEGAL_OPERATION    0x0506
#define IL_ILLEGAL_FILE_VALUE   0x0507
#define IL_INVALID_FILE_HEADER  0x0508
#define IL_INVALID_PARAM        0x0509
#define IL_COULD_NOT_OPEN_FILE  0x050A
#define IL_INVALID_EXTENSION    0x050B
#define IL_FILE_ALREADY_EXISTS  0x050C
#define IL_OUT_FORMAT_SAME      0x050D
#define IL_STACK_OVERFLOW       0x050E
#define IL_STACK_UNDERFLOW      0x050F
#define IL_INVALID_CONVERSION   0x0510
#define IL_BAD_DIMENSIONS       0x0511
#define IL_FILE_READ_ERROR      0x0512 // 05/12/2002: Addition by Sam.
#define IL_FILE_WRITE_ERROR     0x0512
*/

#define IL_LIB_GIF_ERROR  0x05E1
#define IL_LIB_JPEG_ERROR 0x05E2
#define IL_LIB_PNG_ERROR  0x05E3
#define IL_LIB_TIFF_ERROR 0x05E4
#define IL_LIB_MNG_ERROR  0x05E5
#define IL_LIB_JP2_ERROR  0x05E6
#define IL_LIB_EXR_ERROR  0x05E7
#define IL_UNKNOWN_ERROR  0x05FF


// Origin Definitions
#define IL_ORIGIN_SET        0x0600
#define IL_ORIGIN_LOWER_LEFT 0x0601
#define IL_ORIGIN_UPPER_LEFT 0x0602
#define IL_ORIGIN_MODE       0x0603


// Format and Type Mode Definitions
#define IL_FORMAT_SET  0x0610
#define IL_FORMAT_MODE 0x0611
#define IL_TYPE_SET    0x0612
#define IL_TYPE_MODE   0x0613


// File definitions
#define IL_FILE_OVERWRITE 0x0620
#define IL_FILE_MODE      0x0621

enum ILaccess
{
    IL_IO_READ,
    IL_IO_WRITE,
};

// Palette definitions
#define IL_CONV_PAL 0x0630


// Load fail definitions
#define IL_DEFAULT_ON_FAIL 0x0632


// Key color and alpha definitions
#define IL_USE_KEY_COLOR 0x0635
#define IL_BLIT_BLEND    0x0636


// Interlace definitions
#define IL_SAVE_INTERLACED 0x0639
#define IL_INTERLACE_MODE  0x063A


// Quantization definitions
#define IL_QUANTIZATION_MODE 0x0640
#define IL_WU_QUANT          0x0641
#define IL_NEU_QUANT         0x0642
#define IL_NEU_QUANT_SAMPLE  0x0643
#define IL_MAX_QUANT_INDEXS  0x0644 // XIX : ILint : Maximum number of colors to reduce to, default of 256. and has a range of 2-256
#define IL_MAX_QUANT_INDICES 0x0644 // Redefined, since the above #define is misspelled


// Hints
#define IL_FASTEST          0x0660
#define IL_LESS_MEM         0x0661
#define IL_DONT_CARE        0x0662
#define IL_MEM_SPEED_HINT   0x0665
#define IL_USE_COMPRESSION  0x0666
#define IL_NO_COMPRESSION   0x0667
#define IL_COMPRESSION_HINT 0x0668


// Compression
#define IL_NVIDIA_COMPRESS 0x0670
#define IL_SQUISH_COMPRESS 0x0671


// Subimage types
#define IL_SUB_NEXT   0x0680
#define IL_SUB_MIPMAP 0x0681
#define IL_SUB_LAYER  0x0682


// Compression definitions
#define IL_COMPRESS_MODE 0x0700
#define IL_COMPRESS_NONE 0x0701
#define IL_COMPRESS_RLE  0x0702
#define IL_COMPRESS_LZO  0x0703
#define IL_COMPRESS_ZLIB 0x0704


// File format-specific values
#define IL_TGA_CREATE_STAMP        0x0710
#define IL_JPG_QUALITY             0x0711
#define IL_PNG_INTERLACE           0x0712
#define IL_TGA_RLE                 0x0713
#define IL_BMP_RLE                 0x0714
#define IL_SGI_RLE                 0x0715
#define IL_TGA_ID_STRING           0x0717
#define IL_TGA_AUTHNAME_STRING     0x0718
#define IL_TGA_AUTHCOMMENT_STRING  0x0719
#define IL_PNG_AUTHNAME_STRING     0x071A
#define IL_PNG_TITLE_STRING        0x071B
#define IL_PNG_DESCRIPTION_STRING  0x071C
#define IL_TIF_DESCRIPTION_STRING  0x071D
#define IL_TIF_HOSTCOMPUTER_STRING 0x071E
#define IL_TIF_DOCUMENTNAME_STRING 0x071F
#define IL_TIF_AUTHNAME_STRING     0x0720
#define IL_JPG_SAVE_FORMAT         0x0721
#define IL_CHEAD_HEADER_STRING     0x0722
#define IL_PCD_PICNUM              0x0723
#define IL_PNG_ALPHA_INDEX         0x0724 // currently has no effect!
#define IL_JPG_PROGRESSIVE         0x0725
#define IL_VTF_COMP                0x0726


// DXTC definitions
#define IL_DXTC_FORMAT      0x0705
#define IL_DXT1             0x0706
#define IL_DXT2             0x0707
#define IL_DXT3             0x0708
#define IL_DXT4             0x0709
#define IL_DXT5             0x070A
#define IL_DXT_NO_COMP      0x070B
#define IL_KEEP_DXTC_DATA   0x070C
#define IL_DXTC_DATA_FORMAT 0x070D
#define IL_3DC              0x070E
#define IL_RXGB             0x070F
#define IL_ATI1N            0x0710
#define IL_DXT1A            0x0711 // Normally the same as IL_DXT1, except for nVidia Texture Tools.

// Environment map definitions
#define IL_CUBEMAP_POSITIVEX 0x00000400
#define IL_CUBEMAP_NEGATIVEX 0x00000800
#define IL_CUBEMAP_POSITIVEY 0x00001000
#define IL_CUBEMAP_NEGATIVEY 0x00002000
#define IL_CUBEMAP_POSITIVEZ 0x00004000
#define IL_CUBEMAP_NEGATIVEZ 0x00008000
#define IL_SPHEREMAP         0x00010000


// Values
#define IL_VERSION_NUM 0x0DE2


#define IL_NUM_FACES   0x0DE1
#define IL_NUM_IMAGES  0x0DF1
#define IL_NUM_MIPMAPS 0x0DF2
#define IL_NUM_LAYERS  0x0DF3

#define IL_ACTIVE_IMAGE  0x0DF4
#define IL_ACTIVE_MIPMAP 0x0DF5
#define IL_ACTIVE_LAYER  0x0DF6
#define IL_ACTIVE_FACE   0x0E00

#define IL_CUR_IMAGE       0x0DF7
#define IL_IMAGE_DURATION  0x0DF8
#define IL_IMAGE_PLANESIZE 0x0DF9
#define IL_IMAGE_BPC       0x0DFA
#define IL_IMAGE_OFFX      0x0DFB
#define IL_IMAGE_OFFY      0x0DFC
#define IL_IMAGE_CUBEFLAGS 0x0DFD
#define IL_IMAGE_ORIGIN    0x0DFE
#define IL_IMAGE_CHANNELS  0x0DFF

#define IL_ADDRESS_ALIGNMENT 0x0E00
#define IL_ROW_ALIGNMENT     0x0E01


#if defined __GNUC__ && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ > 0))
    // __attribute__((deprecated)) is supported by GCC 3.1 and later.
    #define DEPRECATED(D) D __attribute__((deprecated))
#elif defined _MSC_VER && _MSC_VER >= 1300
    // __declspec(deprecated) is supported by MSVC 7.0 and later.
    #define DEPRECATED(D) __declspec(deprecated) D
#else
    #define DEPRECATED (D) D
#endif

//
// Section shamelessly modified from the glut header.
//

// This is from Win32's <windef.h>
#if (_MSC_VER >= 800) || defined(_STDCALL_SUPPORTED) || defined(__BORLANDC__) || defined(__LCC__)
    #define IL_APIENTRY __stdcall
    #define IL_PACKSTRUCT
// #elif defined(linux) || defined(MACOSX) || defined(__CYGWIN__) //fix bug 840364
#elif defined(__GNUC__)
    // this should work for any of the above commented platforms
    // plus any platform using GCC
    #ifdef __MINGW32__
        #define IL_APIENTRY __stdcall
    #else
        #define IL_APIENTRY
    #endif
    #define IL_PACKSTRUCT __attribute__((packed))
#else
    #define IL_APIENTRY
    #define IL_PACKSTRUCT
#endif

// This is from Win32's <wingdi.h> and <winnt.h>
#if defined(__LCC__)
    #define IL_API __stdcall
#elif defined(_WIN32) // changed 20031221 to fix bug 840421
    #ifdef IL_STATIC_LIB
        #define IL_API
    #else
        #if defined(__GNUC__)
            #define IL_API
        #elif defined(_MSC_VER)
            #ifdef _IL_BUILD_LIBRARY
                #define IL_API __declspec(dllexport)
            #else
                #define IL_API __declspec(dllimport)
            #endif
        #endif
    #endif
#elif __APPLE__
    #define IL_API extern
#else
    #define IL_API
#endif

typedef enum ILseek
{
    IL_SEEK_SET = 0,
    IL_SEEK_CUR = 1,
    IL_SEEK_END = 2,
    IL_EOF      = -1,
} ILseek;

typedef ILuint(IL_APIENTRY* PFN_ReadFile)(ILhandle file, ILubyte* data, ILuint size, void* instance);
typedef ILuint(IL_APIENTRY* PFN_WriteFile)(ILhandle file, const ILubyte* data, ILuint size, void* instance);
typedef ILuint(IL_APIENTRY* PFN_SeekFile)(ILhandle file, ILuint pos, ILseek where, void* instance);
typedef ILuint(IL_APIENTRY* PFN_TellFile)(ILhandle file, void* instance);
typedef ILboolean(IL_APIENTRY* PFN_IsEOF)(ILhandle file, void* instance);

typedef struct ILiostream
{
    PFN_ReadFile read;
    PFN_WriteFile write;
    PFN_SeekFile seek;
    PFN_TellFile tell;
    PFN_IsEOF eof;

} ILiostream;

IL_API void IL_APIENTRY ilSetInput(ILiostream* stream, void* instance);



/*

// Callback functions for file reading

typedef void(IL_APIENTRY* fCloseRProc)(ILhandle);
typedef ILboolean(IL_APIENTRY* fEofProc)(ILhandle);
typedef ILint(IL_APIENTRY* fGetcProc)(ILhandle);
typedef ILhandle(IL_APIENTRY* fOpenRProc)(ILconst_string);
typedef ILint(IL_APIENTRY* fReadProc)(void*, ILuint, ILuint, ILhandle);
typedef ILint(IL_APIENTRY* fSeekRProc)(ILhandle, ILint, ILint);
typedef ILint(IL_APIENTRY* fTellRProc)(ILhandle);

// Callback functions for file writing
typedef void(IL_APIENTRY* fCloseWProc)(ILhandle);
typedef ILhandle(IL_APIENTRY* fOpenWProc)(ILconst_string);
typedef ILint(IL_APIENTRY* fPutcProc)(ILubyte, ILhandle);
typedef ILint(IL_APIENTRY* fSeekWProc)(ILhandle, ILint, ILint);
typedef ILint(IL_APIENTRY* fTellWProc)(ILhandle);
typedef ILint(IL_APIENTRY* fWriteProc)(const void*, ILuint, ILuint, ILhandle);

// Callback functions for allocation and deallocation
typedef void*(IL_APIENTRY* mAlloc)(const ILsizei);
typedef void(IL_APIENTRY* mFree)(const void* CONST_RESTRICT);

// Registered format procedures
typedef ILenum(IL_APIENTRY* IL_LOADPROC)(ILconst_string);
typedef ILenum(IL_APIENTRY* IL_SAVEPROC)(ILconst_string);
*/



//
// Functions
//

IL_API ILenum IL_APIENTRY ilInit();
IL_API void IL_APIENTRY ilShutdown();

//
// Texture
//

// 创建纹理
ILuint ilCreateTexture(ILtexture_type type, ILuint width, ILuint height, ILuint depth, ILformat format);

// 删除纹理
ILboolean ilDeleteTexture(ILuint id);

enum
{
    IL_TEXTURE_TYPE,
    IL_TEXTURE_MIPMAPS,

    IL_TEXTURE_FORMAT,
    IL_TEXTURE_WIDTH,
    IL_TEXTURE_HEIGHT,
    IL_TEXTURE_DEPTH,
    IL_TEXTURE_STRIDE,
    IL_TEXTURE_SLICE_SIZE,
    IL_TEXTURE_DATA_SIZE,
    // IL_TEXTURE_DATA,
};

IL_API ILint IL_APIENTRY ilGetTextureParameter(ILuint id, ILenum mode);


IL_API ILint IL_APIENTRY ilGetTextureLevelParameter(ILuint id, ILuint level, ILenum mode);
IL_API ILint64 IL_APIENTRY ilGetTextureLevelParameter64(ILuint id, ILuint level, ILenum mode);

// 获取纹理数据
IL_API ILubyte* IL_APIENTRY ilGetTextureData(ILuint id, ILuint level, ILuint depth);

// 获取纹理调色板
IL_API ILubyte* IL_APIENTRY ilGetTexturePalette(ILuint id);

//
// Layer
//

enum ILlayer_type
{
    IL_LAYER_IMAGE,
    IL_LAYER_ANIMATION,
};

enum
{
    IL_LAYER_TYPE,
    IL_LAYER_WIDTH,
    IL_LAYER_HEIGHT,

    // Image Layer
    IL_LAYER_TEXTURE,

    // Animation Layer
    IL_LAYER_FRAME_COUNT,
    // IL_LAYER_FRAME_TEXTURE,
};

// 创建层
ILuint ilCreateLayer(ILlayer_type type, ILint x, ILint y, ILint width, ILint height);

// 删除层
ILboolean ilDeleteLayer(ILuint layer);

// 添加层
ILboolean ilAddLayer(ILuint image, ILuint pos, ILuint layer);

// 获取层
ILuint ilGetLayer(ILuint image, ILuint pos);

// 设置层矩形
ILboolean ilGetLayerRect(ILuint image, ILuint layer, ILint* x, ILint* y, ILint* w, ILint* h);

// 设置层矩形
ILboolean ilSetLayerRect(ILuint image, ILuint layer, ILint x, ILint y, ILint w, ILint h);

ILuint ilGetLayerParameter(ILuint layer, ILenum mode);

// ILuint ilGetLayerAnimationFrame(ILuint layer, ILuint frame);

//
// 帧数据
//



//
// Image
//

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILformat format);

// 删除图片
IL_API void IL_APIENTRY ilDeleteImage(ILuint image);
// IL_API void IL_APIENTRY ilDeleteImages(ILuint* images, ILsizei count);

// ilCreateImage2D
// ilCreateImage3D
// ilCreateImageCube

IL_API ILboolean IL_APIENTRY ilIsImage(ILuint image);


// 获取图片参数
IL_API ILint IL_APIENTRY ilGetImageParameter(ILuint image, ILenum mode);

// 获取图片数据
IL_API ILubyte* IL_APIENTRY ilGetImageData(ILuint image);

// IL_API ILubyte* IL_APIENTRY ilGetImageData(ILuint image, ILuint level, );

// 获取图片全局调色板数据
IL_API ILubyte* IL_APIENTRY ilGetGlobalPalette(ILuint image);


// 获取图片帧参数
ILuint ilGetFrameParameter(ILuint image, ILuint frame, ILenum mode);

// 获取帧数据
IL_API ILubyte* IL_APIENTRY ilGetFrameData(ILuint image, ILuint frame);

// 获取层数据
IL_API ILubyte* IL_APIENTRY ilGetLayerData(ILuint image, ILuint layer);


IL_API ILuint IL_APIENTRY ilLoad(ILconst_string filename, ILformat format);
IL_API ILboolean IL_APIENTRY ilSave(ILuint image, ILconst_string filename, ILenum Type);

// IL_API ILboolean IL_APIENTRY ilActiveImage(ILuint image, ILuint );
IL_API ILboolean IL_APIENTRY ilActiveFace(ILuint image, ILuint face);
// IL_API ILboolean IL_APIENTRY ilActiveLayer(ILuint image, ILuint layer);
IL_API ILboolean IL_APIENTRY ilActiveMipmap(ILuint image, ILuint mipmap);

IL_API ILboolean IL_APIENTRY ilBlit(
    ILuint dest, ILint destX, ILint destY, ILint destZ,
    ILuint source, ILuint srcX, ILuint srcY, ILuint srcZ,
    ILuint width, ILuint height, ILuint depth
);

IL_API ILuint IL_APIENTRY ilClone(ILuint image);

IL_API ILuint IL_APIENTRY ilClear(ILuint image, ILclampf red, ILclampf green, ILclampf blue, ILclampf alpha);

IL_API ILboolean IL_APIENTRY ilDefaultImage(void);

IL_API ILboolean IL_APIENTRY ilConvertImage(ILenum DestFormat, ILenum DestType);

// IL_API ILubyte* IL_APIENTRY ilCompressDXT(ILubyte* Data, ILuint Width, ILuint Height, ILuint Depth, ILenum DXTCFormat, ILuint* DXTCSize);
// IL_API ILboolean IL_APIENTRY ilCompressFunc(ILenum Mode);

IL_API ILboolean IL_APIENTRY ilDisable(ILenum Mode);
IL_API ILboolean IL_APIENTRY ilEnable(ILenum Mode);

IL_API void IL_APIENTRY ilSetPixels(ILint XOff, ILint YOff, ILint ZOff, ILuint Width, ILuint Height, ILuint Depth, ILenum Format, ILenum Type, void* Data);

// IL_API ILubyte* IL_APIENTRY ilGetAlpha(ILenum Type);

IL_API ILint IL_APIENTRY ilGetInteger(ILenum mode);
IL_API void IL_APIENTRY ilGetIntegerv(ILenum mode, ILint* param);


// 获取最后错误信息
IL_API ILenum IL_APIENTRY ilGetError();

/*




IL_API ILboolean IL_APIENTRY ilDxtcDataToImage(void);
IL_API ILboolean IL_APIENTRY ilDxtcDataToSurface(void);

IL_API void IL_APIENTRY ilFlipSurfaceDxtcData(void);
IL_API ILboolean IL_APIENTRY ilFormatFunc(ILenum Mode);



IL_API ILboolean IL_APIENTRY ilGetBoolean(ILenum Mode);
IL_API void IL_APIENTRY ilGetBooleanv(ILenum Mode, ILboolean* Param);

IL_API ILuint IL_APIENTRY ilGetDXTCData(void* Buffer, ILuint BufferSize, ILenum DXTCFormat);
IL_API ILenum IL_APIENTRY ilGetError(void);

IL_API ILuint IL_APIENTRY ilGetLumpPos(void);
IL_API ILubyte* IL_APIENTRY ilGetPalette(void);
IL_API ILconst_string IL_APIENTRY ilGetString(ILenum StringName);
IL_API void IL_APIENTRY ilHint(ILenum Target, ILenum Mode);
IL_API ILboolean IL_APIENTRY ilInvertSurfaceDxtcDataAlpha(void);
IL_API void IL_APIENTRY ilInit(void);
IL_API ILboolean IL_APIENTRY ilImageToDxtcData(ILenum Format);
IL_API ILboolean IL_APIENTRY ilIsDisabled(ILenum Mode);
IL_API ILboolean IL_APIENTRY ilIsEnabled(ILenum Mode);

IL_API ILboolean IL_APIENTRY ilIsValid(ILenum Type, ILconst_string filename);
IL_API ILboolean IL_APIENTRY ilIsValidF(ILenum Type, ILhandle File);
IL_API ILboolean IL_APIENTRY ilIsValidL(ILenum Type, void* Lump, ILuint Size);
IL_API void IL_APIENTRY ilKeyColor(ILclampf Red, ILclampf Green, ILclampf Blue, ILclampf Alpha);
IL_API ILboolean IL_APIENTRY ilLoad(ILenum Type, ILconst_string filename);
IL_API ILboolean IL_APIENTRY ilLoadF(ILenum Type, ILhandle File);
IL_API ILboolean IL_APIENTRY ilLoadImage(ILconst_string filename);
IL_API ILboolean IL_APIENTRY ilLoadL(ILenum Type, const void* Lump, ILuint Size);
IL_API ILboolean IL_APIENTRY ilLoadPal(ILconst_string filename);
IL_API void IL_APIENTRY ilModAlpha(ILdouble AlphaValue);
IL_API ILboolean IL_APIENTRY ilOriginFunc(ILenum Mode);
IL_API ILboolean IL_APIENTRY ilOverlayImage(ILuint Source, ILint XCoord, ILint YCoord, ILint ZCoord);
IL_API void IL_APIENTRY ilPopAttrib(void);
IL_API void IL_APIENTRY ilPushAttrib(ILuint Bits);
IL_API void IL_APIENTRY ilRegisterFormat(ILenum Format);
IL_API ILboolean IL_APIENTRY ilRegisterLoad(ILconst_string Ext, IL_LOADPROC Load);
IL_API ILboolean IL_APIENTRY ilRegisterMipNum(ILuint Num);
IL_API ILboolean IL_APIENTRY ilRegisterNumFaces(ILuint Num);
IL_API ILboolean IL_APIENTRY ilRegisterNumImages(ILuint Num);
IL_API void IL_APIENTRY ilRegisterOrigin(ILenum Origin);
IL_API void IL_APIENTRY ilRegisterPal(void* Pal, ILuint Size, ILenum Type);
IL_API ILboolean IL_APIENTRY ilRegisterSave(ILconst_string Ext, IL_SAVEPROC Save);
IL_API void IL_APIENTRY ilRegisterType(ILenum Type);
IL_API ILboolean IL_APIENTRY ilRemoveLoad(ILconst_string Ext);
IL_API ILboolean IL_APIENTRY ilRemoveSave(ILconst_string Ext);
IL_API void IL_APIENTRY ilResetMemory(void); // Deprecated
IL_API void IL_APIENTRY ilResetRead(void);
IL_API void IL_APIENTRY ilResetWrite(void);

IL_API ILuint IL_APIENTRY ilSaveF(ILenum Type, ILhandle File);
IL_API ILboolean IL_APIENTRY ilSaveImage(ILconst_string filename);
IL_API ILuint IL_APIENTRY ilSaveL(ILenum Type, void* Lump, ILuint Size);
IL_API ILboolean IL_APIENTRY ilSavePal(ILconst_string filename);
IL_API ILboolean IL_APIENTRY ilSetAlpha(ILdouble AlphaValue);
IL_API ILboolean IL_APIENTRY ilSetData(void* Data);
IL_API ILboolean IL_APIENTRY ilSetDuration(ILuint Duration);
IL_API void IL_APIENTRY ilSetInteger(ILenum Mode, ILint Param);
IL_API void IL_APIENTRY ilSetMemory(mAlloc, mFree);

IL_API void IL_APIENTRY ilSetRead(fOpenRProc, fCloseRProc, fEofProc, fGetcProc, fReadProc, fSeekRProc, fTellRProc);
IL_API void IL_APIENTRY ilSetString(ILenum Mode, const char* String);
IL_API void IL_APIENTRY ilSetWrite(fOpenWProc, fCloseWProc, fPutcProc, fSeekWProc, fTellWProc, fWriteProc);
IL_API void IL_APIENTRY ilShutDown(void);
IL_API ILboolean IL_APIENTRY ilSurfaceToDxtcData(ILenum Format);
IL_API ILboolean IL_APIENTRY ilTexImage(ILuint Width, ILuint Height, ILuint Depth, ILubyte NumChannels, ILenum Format, ILenum Type, void* Data);
IL_API ILboolean IL_APIENTRY ilTexImageDxtc(ILint w, ILint h, ILint d, ILenum DxtFormat, const ILubyte* data);
IL_API ILenum IL_APIENTRY ilTypeFromExt(ILconst_string filename);
IL_API ILboolean IL_APIENTRY ilTypeFunc(ILenum Mode);
IL_API ILboolean IL_APIENTRY ilLoadData(ILconst_string filename, ILuint Width, ILuint Height, ILuint Depth, ILubyte Bpp);
IL_API ILboolean IL_APIENTRY ilLoadDataF(ILhandle File, ILuint Width, ILuint Height, ILuint Depth, ILubyte Bpp);
IL_API ILboolean IL_APIENTRY ilLoadDataL(void* Lump, ILuint Size, ILuint Width, ILuint Height, ILuint Depth, ILubyte Bpp);
IL_API ILboolean IL_APIENTRY ilSaveData(ILconst_string filename);

*/

#ifdef __cplusplus
}
#endif

#endif // IL_H_20260910002929
