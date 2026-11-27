#include "il_image.h"
// #include "il_buffer.h"


#include <vector>

static std::vector<ILImage*> _m_images(64);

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

    case IL_FORMAT_ALPHA8:          return 8;
    case IL_FORMAT_ALPHA16:         return 16;

    case IL_FORMAT_LUMINANCE8:      return 8;
    case IL_FORMAT_LUMINANCE16:     return 16;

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

    case IL_FORMAT_ALPHA8:          return 1;
    case IL_FORMAT_ALPHA16:         return 1;

    case IL_FORMAT_LUMINANCE8:      return 1;
    case IL_FORMAT_LUMINANCE16:     return 1;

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

#if 0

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

#endif

// 申请索引
static ILuint ilGenerateID()
{
    ILuint id = 1;
    for (ILuint i = 1; i < _m_images.size(); ++i) {
        if (_m_images[i] == NULL) {
            id = i;
            break;
        }
    }

    // 添加索引
    if (id == _m_images.size()) {
        _m_images.push_back(NULL);
    }

    // 初始化
    ILImage* pImage = (ILImage*) ilAlloc(sizeof(ILImage));
    if (!pImage) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return 0;
    }
    memset(pImage, 0, sizeof(ILImage));

    _m_images[id] = pImage;

    return id;
}

// 删除索引
static ILboolean ilDeleteID(ILuint id)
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

// 获取图片指针
ILImage* ilGetImage(ILuint id)
{
    if (id < _m_images.size() && _m_images[id]) {
        return _m_images[id];
    }
    return NULL;
}

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILformat format)
{
    ILuint id       = ilGenerateID();
    ILImage* pImage = _m_images[id];

    //
    /*
   ILpixeltype pixelType;
   ILuint pixelSize = ilSelectDataFormat(format, &pixelType);

   if (pixelSize == 0) {
       // printf(...);
       return IL_FALSE;
   }

   ILuint rowSize = 0;

   switch (pixelType) {
   // 单组件标量类型：像素大小需要根据像素格式计算
   case IL_BYTE:
   case IL_UNSIGNED_BYTE:
   case IL_SHORT:
   case IL_UNSIGNED_SHORT:
   case IL_INT:
   case IL_UNSIGNED_INT:
   case IL_FLOAT:
   case IL_HALF_FLOAT:
       rowSize = width * ilPixelTypeBits(pixelType) / 8;
       break;
   case IL_BITMAP:
       rowSize = width * ilPixelTypeBits(pixelType) / 8;
       break;

   // 打包类型：整个像素打包进一个整数
   case IL_UNSIGNED_SHORT_4_4_4_4:         // 16 bit
   case IL_UNSIGNED_SHORT_5_6_5:           // 16 bit
   case IL_UNSIGNED_INT_24_8:              // 32 bit
   case IL_FLOAT_32_UNSIGNED_INT_24_8_REV: // 64 bit
       rowSize = width * ilPixelTypeBits(pixelType) / 8;
       break;
   default:
       // error...
       return IL_FALSE;
   }
   */

    /*
    // 计算行宽
    ILuint pixelBits = ilFormatBits(format);
    ILuint rowSize   = (width * pixelBits + 7) / 8;
    if (rowSize == 0) {
        return IL_FALSE;
    }

    // 行对齐
    ILuint align  = ilGetInteger(IL_ROW_ALIGNMENT);
    ILuint r      = rowSize % align;
    ILuint stride = r ? rowSize + (align - r) : rowSize;

    // 计算图像大小
    ILuint dataSize = stride * height * depth;

    // 申请缓冲区
    if (ilCreateBuffer(&pImage->buffer, dataSize, NULL) == IL_FALSE) {
        ilDeleteID(id);
        return 0;
    }

    */

    pImage->canvas = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);
    if (pImage->canvas == 0) {
        ilDeleteID(id);
        return 0;
    }

    // 设置属性
    pImage->format = format;
    pImage->width  = width;
    pImage->height = height;

    // printf("create image: %d x %d x %d, %d bits, stride: %d\n", width, height, depth, pixelBits, stride);
    printf("create image: %d x %d, %d bits\n", width, height, ilFormatBits(format));

    return id;
}

// 删除图片
IL_API void IL_APIENTRY ilDeleteImage(ILuint id)
{
    ILImage* pImage = ilGetImage(id);
    if (pImage) {
        /*
        ilDeleteBuffer(&_m_images[image]->buffer);
        ilFree(_m_images[image]);
        _m_images[image] = NULL;
        */
        if (pImage->layers) {
            for (ILuint i = 0; i < pImage->layerCount; ++i) {
                ILuint layer = pImage->layers[i];
                ilDeleteLayer(layer);
            }
            pImage->layers = NULL;
        }
        pImage->layerCount = 0;
    }
}

// 判断是否图片
IL_API ILboolean IL_APIENTRY ilIsImage(ILuint image)
{
    ILImage* pImage = ilGetImage(image);
    if (pImage) {
        return IL_TRUE;
    }
    return IL_FALSE;
}

// 获取图片参数
IL_API ILint IL_APIENTRY ilGetImageParameter(ILuint image, ILenum mode)
{
    ILImage* pImage = ilGetImage(image);
    if (!pImage) {
        ilSetError(IL_ERROR_OPEN_FILE);
        return 0;
    }

    switch (mode) {
    case IL_IMAGE_TYPE:
        return pImage->type;
    case IL_IMAGE_WIDTH:
        return pImage->width;
    case IL_IMAGE_HEIGHT:
        return pImage->height;
    case IL_IMAGE_FORMAT:
        return pImage->format;

    case IL_IMAGE_STRIDE: {
        ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        if (pTexture) {
            return pTexture->levels[0].stride;
        }
        return 0;
    }
    case IL_IMAGE_SIZE_OF_DATA: {
        ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        if (pTexture) {
            return pTexture->levels[0].buffers[0]->size;
        }
        return 0;
    }

    case IL_IMAGE_LAYER_COUNT:
        return pImage->layerCount;

    case IL_IMAGE_FRAME_COUNT:
        return pImage->frameCount;

    case IL_PALETTE_TYPE:
        return ilGetTextureLevelParameter(pImage->canvas, 0, IL_PALETTE_TYPE);
    case IL_PALETTE_SIZE:
        return ilGetTextureLevelParameter(pImage->canvas, 0, IL_PALETTE_SIZE);
    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_PARAM);
    return 0;
}

// 获取图片数据
IL_API ILubyte* IL_APIENTRY ilGetImageData(ILuint image)
{
    ILImage* pImage = ilGetImage(image);
    if (pImage) {
        ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        if (pTexture) {
            return pTexture->levels[0].buffers[0]->data;
        }
    }
    return 0;
}

// 获取图片全局调色板数据
IL_API ILubyte* IL_APIENTRY ilGetGlobalPalette(ILuint image)
{
    ILImage* pImage = ilGetImage(image);
    if (pImage) {
        ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        if (pTexture && pTexture->palette) {
            return pTexture->palette->data;
        }
    }
    return NULL;
}

// 获取图片帧参数
ILuint ilGetFrameParameter(ILuint image, ILuint frame, ILenum mode)
{
    ILImage* pImage = ilGetImage(image);
    if (!pImage) {
        ilSetError(IL_ERROR_OPEN_FILE);
        return 0;
    }

    if (frame >= pImage->frameCount) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    ILFrame* pFrame = &pImage->frames[frame];

    switch (mode) {
    case IL_IMAGE_FRAME_OFFSET_X:
        return pFrame->x;
    case IL_IMAGE_FRAME_OFFSET_Y:
        return pFrame->y;
    case IL_IMAGE_FRAME_WIDTH:
        return pFrame->width;
    case IL_IMAGE_FRAME_HEIGHT:
        return pFrame->height;
    case IL_IMAGE_FRAME_DELAY:
        return pFrame->duration;
    case IL_IMAGE_FRAME_TEXTURE:
        return pFrame->texture;
    }

    ilSetError(IL_ERROR_INVALID_PARAM);
    return 0;
}

// 添加层
ILboolean ilAddLayer(ILuint image, ILuint pos, ILuint layer)
{
    ILImage* pImage = ilGetImage(image);
    if (pImage) {
        // 申请数组
        ILuint* layers = (ILuint*) ilAlloc(sizeof(ILuint) * (pImage->layerCount + 1));
        if (!layers) {
            ilSetError(IL_ERROR_OUT_OF_MEMORY);
            return IL_FALSE;
        }

        // 添加
        if (pos > 0) {
            memcpy(layers, pImage->layers, sizeof(ILuint) * pos);
        }
        layers[pos] = layer;
        if (pos < pImage->layerCount) {
            memcpy(layers + pos + 1, pImage->layers + pos, sizeof(ILuint) * (pImage->layerCount - pos));
        }

        ilFree(pImage->layers);
        pImage->layers = layers;
        ++pImage->layerCount;

        return IL_TRUE;
    }
    return IL_FALSE;
}

// 获取层
ILuint ilGetLayer(ILuint image, ILuint pos)
{
    ILImage* pImage = ilGetImage(image);
    if (pImage) {
        if (pos < pImage->layerCount) {
            return pImage->layers[pos];
        }
    }
    return 0;
}

/*
// 获取图片数据
IL_API ILubyte* IL_APIENTRY ilGetData(ILuint image)
{
    ILImage* pImage = ilGetImage(image);
    if (pImage) {
        return pImage->buffer.data;
    }
    return NULL;
}

IL_API ILubyte* IL_APIENTRY ilGetTextureData(ILuint image, ILuint texture, ILuint level, ILuint depth)
{
    ILImage* pImage = ilGetImage(image);
    if (!pImage) {
        return NULL;
    }

    if (texture >= pImage->textureCount) {
        return NULL;
    }

    if (level >= pImage->textures[texture].mipmaps) {
        return NULL;
    }

    if (depth >= pImage->textures[texture].levels[0].depth) {
        return NULL;
    }

    return pImage->textures[texture].levels[level].buffers[depth].data;
}

// 获取帧数据
IL_API ILubyte* IL_APIENTRY ilGetFrameData(ILuint image, ILuint frame)
{
    ILImage* pImage = ilGetImage(image);
    if (!pImage) {
        return NULL;
    }

    if (frame >= pImage->textureCount) {
        return NULL;
    }

    return pImage->textures[frame].levels[0].buffers[0].data;
}

// 获取层数据
IL_API ILubyte* IL_APIENTRY ilGetLayerData(ILuint image, ILuint layer)
{
    return NULL;
}
*/

// 申请调色板
ILPalette* ilCreatePalette(ILpalette_type type, ILuint size, const ILvoid* data)
{
    ILuint channels = 0;
    switch (type) {
    case IL_PALETTE_RGB24:
    case IL_PALETTE_BGR24:
        channels = 3;
        break;
    case IL_PALETTE_RGB32:
    case IL_PALETTE_RGBA32:
    case IL_PALETTE_BGR32:
    case IL_PALETTE_BGRA32:
        channels = 4;
        break;
    default:
        ilSetError(IL_ERROR_INVALID_PARAM);
        return IL_FALSE;
    }

    // 计算数据大小
    ILuint dataSize = channels * size;

    // 申请缓冲区
    ILPalette* palette = (ILPalette*) ilAlloc(sizeof(ILPalette) + dataSize);
    if (!palette) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return IL_FALSE;
    }

    // 复制数据
    if (data) {
        memcpy(palette->data, data, dataSize);
    }

    // 设置属性
    palette->type = type;
    palette->size = dataSize;

    return palette;
}

// 释放调色板
ILboolean ilDeletePalette(ILPalette* palette)
{
    if (palette) {
        ilFree(palette);
        return IL_TRUE;
    }
    return IL_FALSE;
}



#ifdef __cplusplus
}
#endif
