/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il.h

 2026-09-10 00:29:29

*/
#ifndef IL_H_20260910002929
#define IL_H_20260910002929

#include <limits.h>
#include <stdio.h>

// clang-format off

#ifdef __cplusplus
extern "C" {
#endif

//
// Platform
//

// IL_DEPRECATED
#if defined __GNUC__ && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ > 0))
    // __attribute__((deprecated)) is supported by GCC 3.1 and later.
    #define IL_DEPRECATED(D)    D __attribute__((deprecated))
#elif defined _MSC_VER && _MSC_VER >= 1300
    // __declspec(deprecated) is supported by MSVC 7.0 and later.
    #define IL_DEPRECATED(D)    __declspec(deprecated) D
#else
    #define IL_DEPRECATED (D)   D
#endif

// IL_APIENTRY
#if (_MSC_VER >= 800) || defined(_STDCALL_SUPPORTED) || defined(__BORLANDC__) || defined(__LCC__)
    #define IL_APIENTRY         __stdcall
    #define IL_PACKSTRUCT
#elif defined(__GNUC__)
    #ifdef __MINGW32__
        #define IL_APIENTRY     __stdcall
    #else
        #define IL_APIENTRY
    #endif
    #define IL_PACKSTRUCT       __attribute__((packed))
#else
    #define IL_APIENTRY
    #define IL_PACKSTRUCT
#endif

// IL_API
#if defined(__LCC__)
    #define IL_API              __stdcall
#elif defined(_WIN32)
    #ifdef IL_STATIC_LIB
        #define IL_API
    #else
        #if defined(__GNUC__)
            #define IL_API
        #elif defined(_MSC_VER)
            #ifdef _IL_BUILD_LIBRARY
                #define IL_API  __declspec(dllexport)
            #else
                #define IL_API  __declspec(dllimport)
            #endif
        #endif
    #endif
#elif __APPLE__
    #define IL_API extern
#else
    #define IL_API
#endif

//
// typedef
//

typedef char            ILchar;
typedef char*           ILstring;
typedef const char*     ILconst_string;
typedef void*           ILhandle;
typedef size_t          ILsizei;

typedef unsigned int    ILenum;
typedef unsigned char   ILboolean;
typedef unsigned int    ILbitfield;
typedef signed char     ILbyte;
typedef unsigned char   ILubyte;
typedef signed short    ILshort;
typedef unsigned short  ILushort;
typedef int     	    ILint;
typedef unsigned int    ILuint;
typedef float           ILfloat;
typedef float           ILclampf;
typedef double          ILdouble;
typedef double          ILclampd;
typedef void            ILvoid;

#ifdef _MSC_VER
    typedef __int64                ILint64;
    typedef unsigned __int64       ILuint64;
#else
    typedef long long int          ILint64;
    typedef long long unsigned int ILuint64;
#endif

#if defined(_M_X64) || defined(_M_AMD64) || defined(_M_IA64) || \
    defined(__x86_64__) || defined(__x86_64) || defined(__amd64__) || defined(__amd64) || \
    defined(_M_ARM64) || defined(__aarch64__)
    typedef ILint64 ILintptr;
    typedef ILint64 ILsizeiptr;
#else
    typedef ILint ILintptr;
    typedef ILint ILsizeiptr;
#endif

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
    // IL_FORMAT_RG                = 0x8227, // -GL_RG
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

// Image types
typedef enum ILimage_encoding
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

} ILimage_encoding, ILimage_format;

typedef enum ILtexture_type {
    // GL_TEXTURE_1D 0x0DE0
    IL_TEXTURE_2D       = 0x0DE1, // GL_TEXTURE_2D
    IL_TEXTURE_2D_ARRAY = 0x8C1A, // GL_TEXTURE_2D_ARRAY
    IL_TEXTURE_3D       = 0x806F, // GL_TEXTURE_3D
    IL_TEXTURE_CUBE_MAP = 0x8513, // GL_TEXTURE_CUBE_MAP
    // GL_TEXTURE_CUBE_MAP_ARRAY_EXT 0x9009

} ILtexture_type;

// clang-format on



// Values
#define IL_VERSION 0x1F02

#define IL_ADDRESS_ALIGNMENT  0x0E00 // 地址对齐
#define IL_ROW_ALIGNMENT      0x0E01 // 行对齐
#define IL_COLOR_QUANTIZATION 0x0640 // 颜色量化

// 原点模式
typedef enum ILorigin_mode
{
    IL_ORIGIN_LOWER_LEFT = 0x8CA1,
    IL_ORIGIN_UPPER_LEFT = 0x8CA2,
} ILorigin_mode;

// 帧清除模式
typedef enum ILdisposal_mode
{
    IL_DISPOSAL_NONE,       // No disposal specified
    IL_DISPOSAL_DO_NOT,     // Leave image in place
    IL_DISPOSAL_BACKGROUND, // Set area too background color
    IL_DISPOSAL_PREVIOUS,   // Restore to previous content
} ILdisposal_mode;

// 颜色量化
typedef enum ILcolor_quant
{
    IL_COLOR_QUANT_DEFAULT,
    IL_COLOR_QUANT_WU,

} ILcolor_quant;

// Error Types
enum ILerror
{
    IL_OK = 0,

    IL_ERROR_OUT_OF_MEMORY = 0x0500, // 内存不足
    IL_ERROR_INVALID_OBJECT,         // 无效的对象
    IL_ERROR_INVALID_ENUM,           // 无效的枚举
    IL_ERROR_INVALID_PARAM,          // 无效的参数

    IL_ERROR_COLOR_FORMAT,           // 颜色格式错误
    IL_ERROR_IMAGE_FORMAT,           // 图片格式错误

    IL_ERROR_IMAGE_ENCODER,          // 编码器错误。图片的编码库错误。
    IL_ERROR_IMAGE_DECODER,          // 解码器错误。图片的解码库错误。

    IL_ERROR_FILE_OPEN,              // 文件打开错误
    IL_ERROR_FILE_CREATE,            // 文件创建错误
    // IL_ERROR_FILE_IS_EXISTS, // 文件已经存在
};

/*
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



enum ILaccess
{
    IL_IO_READ,
    IL_IO_WRITE,
};

// Key color and alpha definitions
// #define IL_USE_KEY_COLOR 0x0635
// #define IL_BLIT_BLEND    0x0636

// Compression
// #define IL_NVIDIA_COMPRESS 0x0670
// #define IL_SQUISH_COMPRESS 0x0671

// Compression definitions
// #define IL_COMPRESS_MODE 0x0700
// #define IL_COMPRESS_NONE 0x0701
// #define IL_COMPRESS_RLE  0x0702
// #define IL_COMPRESS_LZO  0x0703
// #define IL_COMPRESS_ZLIB 0x0704

// File format-specific values
// #define IL_TGA_CREATE_STAMP        0x0710
#define IL_JPG_QUALITY 0x0711
// #define IL_PNG_INTERLACE           0x0712
// #define IL_TGA_RLE                 0x0713
// #define IL_BMP_RLE                 0x0714
// #define IL_SGI_RLE                 0x0715
// #define IL_TGA_ID_STRING           0x0717
// #define IL_TGA_AUTHNAME_STRING     0x0718
// #define IL_TGA_AUTHCOMMENT_STRING  0x0719
// #define IL_PNG_AUTHNAME_STRING     0x071A
// #define IL_PNG_TITLE_STRING        0x071B
// #define IL_PNG_DESCRIPTION_STRING  0x071C
// #define IL_TIF_DESCRIPTION_STRING  0x071D
// #define IL_TIF_HOSTCOMPUTER_STRING 0x071E
// #define IL_TIF_DOCUMENTNAME_STRING 0x071F
// #define IL_TIF_AUTHNAME_STRING     0x0720
// #define IL_JPG_SAVE_FORMAT         0x0721
// #define IL_CHEAD_HEADER_STRING     0x0722
// #define IL_PCD_PICNUM              0x0723
// #define IL_PNG_ALPHA_INDEX         0x0724 // currently has no effect!
// #define IL_JPG_PROGRESSIVE         0x0725
// #define IL_VTF_COMP                0x0726

// DXTC definitions
// #define IL_DXTC_FORMAT      0x0705
// #define IL_DXT1             0x0706
// #define IL_DXT2             0x0707
// #define IL_DXT3             0x0708
// #define IL_DXT4             0x0709
// #define IL_DXT5             0x070A
// #define IL_DXT_NO_COMP      0x070B
// #define IL_KEEP_DXTC_DATA   0x070C
// #define IL_DXTC_DATA_FORMAT 0x070D
// #define IL_3DC              0x070E
// #define IL_RXGB             0x070F
// #define IL_ATI1N            0x0710
// #define IL_DXT1A            0x0711 // Normally the same as IL_DXT1, except for nVidia Texture Tools.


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


//------------------------------------------------------------------------------
// API
//------------------------------------------------------------------------------

IL_API ILenum IL_APIENTRY ilInit();
IL_API void IL_APIENTRY ilShutdown();

//
// Global
//

// 获取最后错误信息
IL_API ILenum IL_APIENTRY ilGetError();

IL_API ILint IL_APIENTRY ilGetInteger(ILenum mode);
IL_API void IL_APIENTRY ilGetIntegerv(ILenum mode, ILint* param);

IL_API void IL_APIENTRY ilSetInteger(ILenum mode, ILint value);
IL_API void IL_APIENTRY ilSetIntegerv(ILenum mode, ILint* param);

// 获取像素格式的位数
IL_API ILuint IL_APIENTRY ilFormatBits(ILformat format);

// 获取像素格式的通道数量
IL_API int IL_APIENTRY ilFormatChannels(ILformat format);

// 计算行对齐
IL_API ILuint IL_APIENTRY ilFormatRowStride(ILformat format, ILuint width, ILuint align);


//
// 调色板
//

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

// 调色板属性
typedef enum ILpalette_attributes
{
    IL_PALETTE_TYPE = 0x1200,
    IL_PALETTE_COUNT,
    IL_PALETTE_DATA_SIZE,
} ILpalette_attributes;

// 返回调色板格式的位数
ILuint ilPaletteBits(ILpalette_type type);

//
// Texture
//

// 纹理属性
typedef enum ILtexture_attributes
{
    IL_TEXTURE_TYPE = 0x1000,
    IL_TEXTURE_MIPMAP_LEVELS,

    IL_TEXTURE_FORMAT,
    IL_TEXTURE_WIDTH,
    IL_TEXTURE_HEIGHT,
    IL_TEXTURE_DEPTH,
    IL_TEXTURE_STRIDE,
    IL_TEXTURE_SLICE_SIZE,
    IL_TEXTURE_DATA_SIZE,
    // IL_TEXTURE_DATA,

    IL_TEXTURE_COMPRESSED,
    IL_TEXTURE_COMPARE_MODE,
    IL_TEXTURE_COMPRESSED_SIZE,

    IL_TEXTURE_CUBE_MAP_POSITIVE_X = 0,
    IL_TEXTURE_CUBE_MAP_NEGATIVE_X,
    IL_TEXTURE_CUBE_MAP_POSITIVE_Y,
    IL_TEXTURE_CUBE_MAP_NEGATIVE_Y,
    IL_TEXTURE_CUBE_MAP_POSITIVE_Z,
    IL_TEXTURE_CUBE_MAP_NEGATIVE_Z,

} ILtexture_attributes;

// 创建纹理
ILuint ilCreateTexture(ILtexture_type type, ILuint width, ILuint height, ILuint depth, ILformat format);

// 删除纹理
ILboolean ilDeleteTexture(ILuint texture);

// 获取纹理参数
IL_API ILint IL_APIENTRY ilGetTextureParameter(ILuint texture, ILenum mode);

// 获取纹理 Mipmaps 层参数
IL_API ILint IL_APIENTRY ilGetTextureLevelParameter(ILuint texture, ILuint level, ILenum mode);
IL_API ILint64 IL_APIENTRY ilGetTextureLevelParameter64(ILuint texture, ILuint level, ILenum mode);

// 获取纹理数据
IL_API ILubyte* IL_APIENTRY ilGetTextureData(ILuint texture, ILuint level, ILuint slice);

// IL_API ILubyte* IL_APIENTRY ilMapTexture(ILuint texture, ILuint level, ILuint slice);
// IL_API void IL_APIENTRY ilUnmapTexture(ILuint texture);

// 获取纹理调色板数据
IL_API ILubyte* IL_APIENTRY ilGetTexturePalette(ILuint texture);

// 设置纹理调色板
IL_API ILboolean IL_APIENTRY ilSetTexturePalette(ILuint texture, ILpalette_type type, ILuint size, const ILvoid* data);

// 根据格式读取调色板
IL_API ILsizei IL_APIENTRY ilReadTexturePalette(ILuint texture, ILpalette_type format, ILubyte* palette);

IL_API void IL_APIENTRY ilReadPixels(
    ILuint texture,
    ILint x, ILint y, ILint z,
    ILuint width, ILuint height, ILuint depth,
    ILenum format, void* Data
);

//
// Image
//

typedef enum ILimage_mode
{
    IL_IMAGE_MODE_LAYERD,
    IL_IMAGE_MODE_ANIMATED,
    IL_IMAGE_MODE_ATLAS,
    IL_IMAGE_MODE_VECTOR,
} ILimage_mode;

typedef enum ILimage_attributes
{
    IL_IMAGE_TYPE = 0x1600,
    IL_IMAGE_MODE,
    IL_IMAGE_ORIGIN,
    IL_IMAGE_WIDTH,
    IL_IMAGE_HEIGHT,
    IL_IMAGE_FORMAT,
    IL_IMAGE_STRIDE,
    IL_IMAGE_SIZE_OF_DATA,
    // IL_IMAGE_DATA,

    IL_IMAGE_LAYER_COUNT, // 层数量
    IL_IMAGE_FRAME_COUNT, // 帧数量

    IL_FRAME_OFFSET_X = 0x1200,
    IL_FRAME_OFFSET_Y,
    IL_FRAME_WIDTH,
    IL_FRAME_HEIGHT,
    IL_FRAME_TEXTURE,  // 帧纹理
    IL_FRAME_DURATION, // 帧时长
    IL_FRAME_DISPOSAL, // 帧清除模式

    IL_LAYER_OFFSET_X = 0x1200,
    IL_LAYER_OFFSET_Y,
    IL_LAYER_WIDTH,
    IL_LAYER_HEIGHT,
    IL_LAYER_TEXTURE,
    IL_LAYER_BLEND, // 层混合模式

} ILimage_attributes;

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILformat format, ILuint layers, ILenum usage);

// 删除图片
IL_API ILboolean IL_APIENTRY ilDeleteImage(ILuint image);
// IL_API void IL_APIENTRY ilDeleteImages(ILuint* images, ILsizei count);

// 判断是否图片
IL_API ILboolean IL_APIENTRY ilIsImage(ILuint image);

// 判断图片是否动画
IL_API ILboolean IL_APIENTRY ilIsAnimation(ILuint image);

// 获取图片数据
// IL_API ILubyte* IL_APIENTRY ilGetImageData(ILuint image);

// 获取图片全局调色板数据
IL_API ILubyte* IL_APIENTRY ilGetGlobalPalette(ILuint image);


// 获取图片参数
IL_API ILint IL_APIENTRY ilGetImageParameter(ILuint image, ILenum mode);

// 设置图片参数
IL_API ILboolean IL_APIENTRY ilSetImageParameter(ILuint image, ILenum mode, ILint value);


//------------------------------------------------------------------------------

// 添加层
ILuint ilAddLayer(ILuint image, ILuint pos);

// 获取层
// ILuint ilGetLayer(ILuint image, ILuint pos);

// ILuint ilSetLayerTexture(ILuint image, ILuint layer, ILuint texture);

// 获取层参数
ILint ilGetLayerParameter(ILuint image, ILuint layer, ILenum mode);

// 设置层参数
ILboolean ilSetLayerParameter(ILuint image, ILuint layer, ILenum mode, ILint value);


//------------------------------------------------------------------------------

// 添加帧
ILuint ilAddFrame(ILuint image, ILuint pos);

// 获取图片帧参数
ILuint ilGetFrameParameter(ILuint image, ILuint frame, ILenum mode);

// 获取图片帧参数
ILboolean ilSetFrameParameter(ILuint image, ILuint frame, ILenum mode, ILint value);

// 获取帧数据
IL_API ILubyte* IL_APIENTRY ilGetFrameData(ILuint image, ILuint frame);


//------------------------------------------------------------------------------

IL_API ILuint IL_APIENTRY ilLoad(ILconst_string filename, ILformat format);
IL_API ILboolean IL_APIENTRY ilSave(ILuint image, ILconst_string filename, ILenum Type);

/*

// ilLoadAnimation()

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
