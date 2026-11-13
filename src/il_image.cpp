#include "il_image.h"
#include "il_buffer.h"

//
// [normalized 1   compressed 1 6 type 8 channels 4 bits 12

#include <vector>

static std::vector<ILImage*> _m_images(32);

#ifdef __cplusplus
extern "C"
{
#endif

// clang-format off

// 获取像素格式的位数
IL_API int ilFormatBits(ILformat format)
{
    switch (format) {
    //========== 基础颜色格式 ==========
    case IL_FORMAT_RED:             return 8;   // 1 × 8
    // case IL_FORMAT_GREEN:           return 8;   // 已弃用
    // case IL_FORMAT_BLUE:            return 8;   // 已弃用
    // case IL_FORMAT_ALPHA:           return 8;   // 已弃用
    case IL_FORMAT_RG:              return 16;  // 2 × 8
    case IL_FORMAT_RGB:             return 24;  // 3 × 8
    case IL_FORMAT_RGBA:            return 32;  // 4 × 8

    case IL_FORMAT_LUMINANCE:       return 8;   // 1 × 8，兼容旧版
    case IL_FORMAT_LUMINANCE_ALPHA: return 16;  // 2 × 8

    //========== BGR/BGRA格式 ==========
    case IL_FORMAT_BGR:             return 24;  // 3 × 8
    case IL_FORMAT_BGRA:            return 32;  // 4 × 8

    //========== 标准化颜色格式 ==========
    // 8 bits
    case IL_FORMAT_R8_SNORM:        return 8;   // 1 × 8
    case IL_FORMAT_RG8_SNORM:       return 16;  // 2 × 8
    case IL_FORMAT_RGB8_SNORM:      return 24;  // 3 × 8
    case IL_FORMAT_RGBA8_SNORM:     return 32;  // 4 × 8

    case IL_FORMAT_R8_UNORM:        return 8;   // 1 × 8
    case IL_FORMAT_RG8_UNORM:       return 16;  // 2 × 8
    case IL_FORMAT_RGB8_UNORM:      return 24;  // 3 × 8
    case IL_FORMAT_RGBA8_UNORM:     return 32;  // 4 × 8

    case IL_FORMAT_SRGB8:           return 24;  // 3 × 8
    case IL_FORMAT_SRGB8_ALPHA8:    return 32;  // 4 × 8

    // 16 bits
    case IL_FORMAT_R16_SNORM:       return 16;  // 1 × 16
    case IL_FORMAT_RG16_SNORM:      return 32;  // 2 × 16
    case IL_FORMAT_RGB16_SNORM:     return 48;  // 3 × 16
    case IL_FORMAT_RGBA16_SNORM:    return 64;  // 4 × 16

    case IL_FORMAT_R16_UNORM:       return 16;  // 1 × 16
    case IL_FORMAT_RG16_UNORM:      return 32;  // 2 × 16
    case IL_FORMAT_RGB16_UNORM:     return 48;  // 3 × 16
    case IL_FORMAT_RGBA16_UNORM:    return 64;  // 4 × 16

    // gles 3.2
    case IL_FORMAT_RGBA4:           return 16;  // 4 × 4
    // case IL_FORMAT_RGB5_A1:         return 16;  // 5 + 5 + 5 + 1
    case IL_FORMAT_RGB565:          return 16;  // 5 + 6 + 5
    // case IL_FORMAT_RGB10_A2:        return 32;  // 10 + 10 + 10 + 2
    // case IL_FORMAT_RGB10_A2UI:      return 32;  // 10 + 10 + 10 + 2

    //========== 整数格式 ==========
    case IL_FORMAT_R8I:             return 8;   // 1 × 8
    case IL_FORMAT_R8UI:            return 8;   // 1 × 8
    case IL_FORMAT_R16I:            return 16;  // 1 × 16
    case IL_FORMAT_R16UI:           return 16;  // 1 × 16
    case IL_FORMAT_R32I:            return 32;  // 1 × 32
    case IL_FORMAT_R32UI:           return 32;  // 1 × 32
    case IL_FORMAT_RG8I:            return 16;  // 2 × 8
    case IL_FORMAT_RG8UI:           return 16;  // 2 × 8
    case IL_FORMAT_RG16I:           return 32;  // 2 × 16
    case IL_FORMAT_RG16UI:          return 32;  // 2 × 16
    case IL_FORMAT_RG32I:           return 64;  // 2 × 32
    case IL_FORMAT_RG32UI:          return 64;  // 2 × 32
    case IL_FORMAT_RGB8I:           return 24;  // 3 × 8
    case IL_FORMAT_RGB8UI:          return 24;  // 3 × 8
    case IL_FORMAT_RGB16I:          return 48;  // 3 × 16
    case IL_FORMAT_RGB16UI:         return 48;  // 3 × 16
    case IL_FORMAT_RGB32I:          return 96;  // 3 × 32
    case IL_FORMAT_RGB32UI:         return 96;  // 3 × 32
    case IL_FORMAT_RGBA8I:          return 32;  // 4 × 8
    case IL_FORMAT_RGBA8UI:         return 32;  // 4 × 8
    case IL_FORMAT_RGBA16I:         return 64;  // 4 × 16
    case IL_FORMAT_RGBA16UI:        return 64;  // 4 × 16
    case IL_FORMAT_RGBA32I:         return 128; // 4 × 32
    case IL_FORMAT_RGBA32UI:        return 128; // 4 × 32

    //========== 浮点格式 ==========
    case IL_FORMAT_R16F:            return 16;  // 1 × 16
    case IL_FORMAT_RG16F:           return 32;  // 2 × 16
    case IL_FORMAT_RGB16F:          return 48;  // 3 × 16
    case IL_FORMAT_RGBA16F:         return 64;  // 4 × 16
    case IL_FORMAT_R32F:            return 32;  // 1 × 32
    case IL_FORMAT_RG32F:           return 64;  // 2 × 32
    case IL_FORMAT_RGB32F:          return 96;  // 3 × 32
    case IL_FORMAT_RGBA32F:         return 128; // 4 × 32

    // case IL_FORMAT_RGB9_E5:         return 32;  // 9 + 9 + 9 + 5
    // case IL_FORMAT_R11F_G11F_B10F:  return 32;  // 11 + 11 + 10

    //========== 索引/特殊格式 ==========
    // case IL_FORMAT_INDEX:           return 8; // 已弃用
    case IL_FORMAT_INDEX1:          return 1;
    case IL_FORMAT_INDEX2:          return 2;
    case IL_FORMAT_INDEX4:          return 4;
    case IL_FORMAT_INDEX8:          return 8;

    //========== 深度蒙板格式 ==========

    // 深度格式
    case IL_FORMAT_D16:             return 16;
    case IL_FORMAT_D24:             return 24;
    case IL_FORMAT_D32:             return 32;
    case IL_FORMAT_D32F:            return 32;

    // 模板格式
    case IL_FORMAT_S8:              return 8;
    //case IL_FORMAT_S16:              return 16;

    // 深度模板格式
    case IL_FORMAT_D24S8:           return 32;  // 24 + 8
    case IL_FORMAT_D32FS8X24:       return 64;  // 32 + 8(打包到 64)
    default:
        break;
    }

    return 0;
}

// 获取像素格式的通道数量
IL_API int ilFormatChannels(ILformat format)
{
    switch (format) {
    //========== 基础颜色格式 ==========
    case IL_FORMAT_RED:             return 1;
    // case IL_FORMAT_GREEN:           return 1; // 已弃用
    // case IL_FORMAT_BLUE:            return 1; // 已弃用
    // case IL_FORMAT_ALPHA:           return 1; // 已弃用
    case IL_FORMAT_RG:              return 2;
    case IL_FORMAT_RGB:             return 3;
    case IL_FORMAT_RGBA:            return 4;
    case IL_FORMAT_LUMINANCE:       return 1; // 兼容旧版
    case IL_FORMAT_LUMINANCE_ALPHA: return 2;

    //========== BGR/BGRA格式 ==========
    case IL_FORMAT_BGR:             return 3;
    case IL_FORMAT_BGRA:            return 4;

    //========== 标准化颜色格式 ==========
    // 8
    case IL_FORMAT_R8_SNORM:        return 1;
    case IL_FORMAT_RG8_SNORM:       return 2;
    case IL_FORMAT_RGB8_SNORM:      return 3;
    case IL_FORMAT_RGBA8_SNORM:     return 4;

    case IL_FORMAT_R8_UNORM:        return 1;
    case IL_FORMAT_RG8_UNORM:       return 2;
    case IL_FORMAT_RGB8_UNORM:      return 3;
    case IL_FORMAT_RGBA8_UNORM:     return 4;

    case IL_FORMAT_SRGB8:           return 3;
    case IL_FORMAT_SRGB8_ALPHA8:    return 4;

    // 16
    case IL_FORMAT_R16_SNORM:       return 1;
    case IL_FORMAT_RG16_SNORM:      return 2;
    case IL_FORMAT_RGB16_SNORM:     return 3;
    case IL_FORMAT_RGBA16_SNORM:    return 4;

    case IL_FORMAT_R16_UNORM:       return 1;
    case IL_FORMAT_RG16_UNORM:      return 2;
    case IL_FORMAT_RGB16_UNORM:     return 3;
    case IL_FORMAT_RGBA16_UNORM:    return 4;

    // gles 3.2
    case IL_FORMAT_RGBA4:           return 4;
    case IL_FORMAT_RGB565:          return 3;

    //========== 整数格式 ==========
    case IL_FORMAT_R8I:             return 1;
    case IL_FORMAT_R8UI:            return 1;
    case IL_FORMAT_R16I:            return 1;
    case IL_FORMAT_R16UI:           return 1;
    case IL_FORMAT_R32I:            return 1;
    case IL_FORMAT_R32UI:           return 1;
    case IL_FORMAT_RG8I:            return 2;
    case IL_FORMAT_RG8UI:           return 2;
    case IL_FORMAT_RG16I:           return 2;
    case IL_FORMAT_RG16UI:          return 2;
    case IL_FORMAT_RG32I:           return 2;
    case IL_FORMAT_RG32UI:          return 2;
    case IL_FORMAT_RGB8I:           return 3;
    case IL_FORMAT_RGB8UI:          return 3;
    case IL_FORMAT_RGB16I:          return 3;
    case IL_FORMAT_RGB16UI:         return 3;
    case IL_FORMAT_RGB32I:          return 3;
    case IL_FORMAT_RGB32UI:         return 3;
    case IL_FORMAT_RGBA8I:          return 4;
    case IL_FORMAT_RGBA8UI:         return 4;
    case IL_FORMAT_RGBA16I:         return 4;
    case IL_FORMAT_RGBA16UI:        return 4;
    case IL_FORMAT_RGBA32I:         return 4;
    case IL_FORMAT_RGBA32UI:        return 4;

    //========== 浮点格式 ==========
    case IL_FORMAT_R16F:            return 1;
    case IL_FORMAT_RG16F:           return 2;
    case IL_FORMAT_RGB16F:          return 3;
    case IL_FORMAT_RGBA16F:         return 4;
    case IL_FORMAT_R32F:            return 1;
    case IL_FORMAT_RG32F:           return 2;
    case IL_FORMAT_RGB32F:          return 3;
    case IL_FORMAT_RGBA32F:         return 4;

    //========== 索引/特殊格式 ==========
    // case IL_FORMAT_INDEX:           return 1; // 已弃用
    case IL_FORMAT_INDEX1:          return 1;
    case IL_FORMAT_INDEX2:          return 1;
    case IL_FORMAT_INDEX4:          return 1;
    case IL_FORMAT_INDEX8:          return 1;

    //========== 深度蒙板格式 ==========

    case IL_FORMAT_D16:     // 深度格式
    case IL_FORMAT_D24:
    case IL_FORMAT_D32:
        return 1;

    case IL_FORMAT_D32F:
        return 1;

    case IL_FORMAT_S8:      // 模板格式
        return 1;

    case IL_FORMAT_D24S8:   // 深度模板格式
    case IL_FORMAT_D32FS8X24:
        return 2;
    default:
        break;
    }

    return 0;
}

// 返回像素格式的像素类型
IL_API int ilFormatPixelType(ILformat format)
{
    switch (format) {
    //========== 基础颜色格式 ==========
    case IL_FORMAT_RED:             return IL_UNSIGNED_BYTE;
    // case IL_FORMAT_GREEN:           return IL_UNSIGNED_BYTE;
    // case IL_FORMAT_BLUE:            return IL_UNSIGNED_BYTE;
    // case IL_FORMAT_ALPHA:           return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RG:              return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RGB:             return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RGBA:            return IL_UNSIGNED_BYTE;
    case IL_FORMAT_LUMINANCE:       return IL_UNSIGNED_BYTE;
    case IL_FORMAT_LUMINANCE_ALPHA: return IL_UNSIGNED_BYTE;

    //========== BGR/BGRA格式 ==========
    case IL_FORMAT_BGR:             return IL_UNSIGNED_BYTE;
    case IL_FORMAT_BGRA:            return IL_UNSIGNED_BYTE;

    //========== 标准化颜色格式 ==========
    // 8
    case IL_FORMAT_R8_SNORM:        return IL_BYTE;
    case IL_FORMAT_RG8_SNORM:       return IL_BYTE;
    case IL_FORMAT_RGB8_SNORM:      return IL_BYTE;
    case IL_FORMAT_RGBA8_SNORM:     return IL_BYTE;

    case IL_FORMAT_R8_UNORM:        return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RG8_UNORM:       return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RGB8_UNORM:      return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RGBA8_UNORM:     return IL_UNSIGNED_BYTE;

    case IL_FORMAT_SRGB8:           return IL_UNSIGNED_BYTE;
    case IL_FORMAT_SRGB8_ALPHA8:    return IL_UNSIGNED_BYTE;

    // 16
    case IL_FORMAT_R16_SNORM:       return IL_SHORT;
    case IL_FORMAT_RG16_SNORM:      return IL_SHORT;
    case IL_FORMAT_RGB16_SNORM:     return IL_SHORT;
    case IL_FORMAT_RGBA16_SNORM:    return IL_SHORT;

    case IL_FORMAT_R16_UNORM:       return IL_UNSIGNED_SHORT;
    case IL_FORMAT_RG16_UNORM:      return IL_UNSIGNED_SHORT;
    case IL_FORMAT_RGB16_UNORM:     return IL_UNSIGNED_SHORT;
    case IL_FORMAT_RGBA16_UNORM:    return IL_UNSIGNED_SHORT;

    // gles 3.2
    case IL_FORMAT_RGBA4:           return IL_UNSIGNED_SHORT_4_4_4_4;
    case IL_FORMAT_RGB565:          return IL_UNSIGNED_SHORT_5_6_5;

    //========== 整数格式 ==========
    case IL_FORMAT_R8I:             return IL_BYTE;
    case IL_FORMAT_R8UI:            return IL_UNSIGNED_BYTE;
    case IL_FORMAT_R16I:            return IL_SHORT;
    case IL_FORMAT_R16UI:           return IL_UNSIGNED_SHORT;
    case IL_FORMAT_R32I:            return IL_INT;
    case IL_FORMAT_R32UI:           return IL_UNSIGNED_INT;
    case IL_FORMAT_RG8I:            return IL_BYTE;
    case IL_FORMAT_RG8UI:           return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RG16I:           return IL_SHORT;
    case IL_FORMAT_RG16UI:          return IL_UNSIGNED_SHORT;
    case IL_FORMAT_RG32I:           return IL_INT;
    case IL_FORMAT_RG32UI:          return IL_UNSIGNED_INT;
    case IL_FORMAT_RGB8I:           return IL_BYTE;
    case IL_FORMAT_RGB8UI:          return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RGB16I:          return IL_SHORT;
    case IL_FORMAT_RGB16UI:         return IL_UNSIGNED_SHORT;
    case IL_FORMAT_RGB32I:          return IL_INT;
    case IL_FORMAT_RGB32UI:         return IL_UNSIGNED_INT;
    case IL_FORMAT_RGBA8I:          return IL_BYTE;
    case IL_FORMAT_RGBA8UI:         return IL_UNSIGNED_BYTE;
    case IL_FORMAT_RGBA16I:         return IL_SHORT;
    case IL_FORMAT_RGBA16UI:        return IL_UNSIGNED_SHORT;
    case IL_FORMAT_RGBA32I:         return IL_INT;
    case IL_FORMAT_RGBA32UI:        return IL_UNSIGNED_INT;

    //========== 浮点格式 ==========
    case IL_FORMAT_R16F:            return IL_HALF_FLOAT;
    case IL_FORMAT_RG16F:           return IL_HALF_FLOAT;
    case IL_FORMAT_RGB16F:          return IL_HALF_FLOAT;
    case IL_FORMAT_RGBA16F:         return IL_HALF_FLOAT;
    case IL_FORMAT_R32F:            return IL_FLOAT;
    case IL_FORMAT_RG32F:           return IL_FLOAT;
    case IL_FORMAT_RGB32F:          return IL_FLOAT;
    case IL_FORMAT_RGBA32F:         return IL_FLOAT;

    //========== 索引/特殊格式 ==========
    // case IL_FORMAT_INDEX:           return IL_BITMAP;
    case IL_FORMAT_INDEX1:          return IL_BITMAP;
    case IL_FORMAT_INDEX2:          return IL_BITMAP;
    case IL_FORMAT_INDEX4:          return IL_BITMAP;
    case IL_FORMAT_INDEX8:          return IL_BITMAP;

    //========== 深度蒙板格式 ==========

    case IL_FORMAT_D16:     // 深度格式
    case IL_FORMAT_D24:
    case IL_FORMAT_D32:
        return IL_UNSIGNED_INT;

    case IL_FORMAT_D32F:
        return IL_FLOAT;

    case IL_FORMAT_S8:      // 模板格式
        return IL_UNSIGNED_BYTE;

    case IL_FORMAT_D24S8:   // 深度模板格式
        return IL_UNSIGNED_INT_24_8;

    case IL_FORMAT_D32FS8X24:
        return IL_FLOAT_32_UNSIGNED_INT_24_8_REV;

    default:
        break;
    }

    return IL_FORMAT_NONE;
}

// 返回像素类型位数
IL_API int ilPixelTypeBits(ILpixeltype type)
{
    switch (type) {
    // 单组件标量类型：像素大小需要根据像素格式计算
    case IL_BYTE:               return 8;
    case IL_UNSIGNED_BYTE:      return 8;
    case IL_SHORT:              return 16;
    case IL_UNSIGNED_SHORT:     return 16;
    case IL_INT:                return 32;
    case IL_UNSIGNED_INT:       return 32;
    case IL_FLOAT:              return 32;
    case IL_HALF_FLOAT:         return 16;
    case IL_BITMAP:             return 1; // compatibility profile
    case IL_INDEX1:             return 1;
    case IL_INDEX2:             return 2;
    case IL_INDEX4:             return 4;
    case IL_INDEX8:             return 8;

    // 打包类型：整个像素打包进一个整数
    case IL_UNSIGNED_SHORT_4_4_4_4:         return 16; // 16 bit
    case IL_UNSIGNED_SHORT_5_6_5:           return 16;
    case IL_UNSIGNED_INT_24_8:              return 32; // 32 bit
    case IL_FLOAT_32_UNSIGNED_INT_24_8_REV: return 64; // 64 bit
    default:
        return 0;
    }
}

// clang-format on

// 申请索引
ILuint ilGenerateID()
{
    ILuint id = 1;
    for (ILuint i = 1; i < _m_images.size(); ++i) {
        if (_m_images[i] == NULL) {
            id = i;
            break;
        }
    }

    // 索引错误
    if (id == _m_images.size()) {
        _m_images.push_back(NULL);
    }

    // 初始化图片
    _m_images[id] = (ILImage*) ilAlloc(sizeof(ILImage));
    memset(_m_images[id], 0, sizeof(ILImage));

    return id;
}

// 删除索引
ILboolean ilDeleteID(ILuint id)
{
    if (id < _m_images.size()) {
        if (_m_images[id]) {
            ilFree(_m_images[id]);
            _m_images[id] = NULL;
            return IL_TRUE;
        }
    }
    return IL_FALSE;
}

// 获取图片
ILImage* ilGetImage(ILuint id)
{
    if (id < _m_images.size() && _m_images[id]) {
        return _m_images[id];
    }
    return NULL;
}

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILuint depth, ILformat format)
{
    ILuint id       = ilGenerateID();
    ILImage* pImage = _m_images[id];

    if (ilCreateBuffer(&pImage->buffer, width, height, depth, format, NULL) == IL_FALSE) {
        ilDeleteID(id);
        id = 0;
    }

    return id;
}

// 删除图片
IL_API void IL_APIENTRY ilDeleteImage(ILuint image)
{
    if (image < _m_images.size() && _m_images[image]) {
        ilDeleteBuffer(&_m_images[image]->buffer);
        ilFree(_m_images[image]);
        _m_images[image] = NULL;
    }
}

// 判断是否图片
IL_API ILboolean IL_APIENTRY ilIsImage(ILuint image)
{
    if (image < _m_images.size() && _m_images[image]) {
        return IL_TRUE;
    }
    return IL_FALSE;
}

// 获取图片参数
IL_API ILint IL_APIENTRY ilGetImageParameter(ILuint image, ILenum mode)
{
    ILImage* pImage = ilGetImage(image);
    if (!pImage) {
        ilSetError(IL_COULD_NOT_OPEN_FILE);
        return -1;
    }

    switch (mode) {
    case IL_IMAGE_WIDTH:
        return pImage->buffer.width;
    case IL_IMAGE_HEIGHT:
        return pImage->buffer.height;
    case IL_IMAGE_DEPTH:
        return pImage->buffer.depth;
    case IL_IMAGE_SIZE_OF_DATA:
        return pImage->buffer.size;
    case IL_IMAGE_FORMAT:
        return pImage->buffer.format;
    case IL_IMAGE_TYPE:
        return pImage->type;
    case IL_PALETTE_TYPE:
        return pImage->palette.type;
    case IL_PALETTE_SIZE:
        return pImage->palette.size;
    default:
        break;
    }

    ilSetError(IL_INVALID_PARAM);
    return 0;
}

// 获取图片数据
IL_API ILubyte* IL_APIENTRY ilGetData(ILuint image)
{
    if (image < _m_images.size() && _m_images[image]) {
        return _m_images[image]->buffer.data;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
