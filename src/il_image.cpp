#include "il_image.h"
// #include "il_buffer.h"

#include "il_cpp.h"

static slot_array<ILImage> _m_images;

#ifdef __cplusplus
extern "C"
{
#endif

// 创建图片
IL_API ILuint IL_APIENTRY ilCreateImage(ILuint width, ILuint height, ILformat format, ILuint layers, ILenum usage)
{
    ILuint id       = _m_images.allocate();
    ILImage* pImage = _m_images.address(id);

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

    /*
    pImage->canvas = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);
    if (pImage->canvas == 0) {
        ilDeleteID(id);
        return 0;
    }
    */

    // 设置属性
    pImage->type   = IL_IMAGE_UNKNOWN;
    pImage->mode   = usage;
    pImage->format = format;
    pImage->width  = width;
    pImage->height = height;

    // printf("create image: %d x %d x %d, %d bits, stride: %d\n", width, height, depth, pixelBits, stride);
    printf("create image: %d x %d, %d bits\n", width, height, ilFormatBits(format));

    // 创建层
    if (layers != 0) {
        ilSetLayerCount(id, layers);
    }

    return id;
}

// 删除图片
IL_API ILboolean IL_APIENTRY ilDeleteImage(ILuint id)
{
    ILImage* pImage = _m_images.address(id);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    /*
    ilDeleteBuffer(&_m_images[image]->buffer);
    ilFree(_m_images[image]);
    _m_images[image] = NULL;
    */

    // 删除所有层
    if (pImage->layers) {
        for (ILuint i = 0; i < pImage->layerCount; ++i) {
            // ILuint layer = pImage->layers[i];
            // ilDeleteLayer(layer);
            ILLayer* layer = &pImage->layers[i];
            if (layer->texture) {
                ilDeleteTexture(layer->texture);
                layer->texture = 0;
            }
        }
        pImage->layers = NULL;
    }
    pImage->layerCount = 0;

    // 删除 id
    _m_images.deallocate(id);

    return IL_TRUE;
}

// 判断是否图片
IL_API ILboolean IL_APIENTRY ilIsImage(ILuint image)
{
    ILImage* pImage = _m_images.address(image);
    if (pImage) {
        return IL_TRUE;
    }
    return IL_FALSE;
}

// 判断图片是否动画
IL_API ILboolean IL_APIENTRY ilIsAnimation(ILuint image)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    return pImage->mode == IL_IMAGE_MODE_ANIMATED;
}

// 获取图片参数
IL_API ILint IL_APIENTRY ilGetImageParameter(ILuint image, ILenum mode)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    switch (mode) {
    case IL_IMAGE_TYPE:
        return pImage->type;
    case IL_IMAGE_MODE:
        return pImage->mode;
    case IL_IMAGE_ORIGIN:
        return pImage->origin;
    case IL_IMAGE_WIDTH:
        return pImage->width;
    case IL_IMAGE_HEIGHT:
        return pImage->height;
    case IL_IMAGE_FORMAT:
        return pImage->format;

        /*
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
        */

    case IL_IMAGE_LAYER_COUNT:
        return pImage->layerCount;

    case IL_IMAGE_FRAME_COUNT:
        return pImage->layerCount;

        /*
        case IL_PALETTE_TYPE:
            return ilGetTextureLevelParameter(pImage->canvas, 0, IL_PALETTE_TYPE);
        case IL_PALETTE_SIZE:
            return ilGetTextureLevelParameter(pImage->canvas, 0, IL_PALETTE_SIZE);
        */

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_PARAM);
    return 0;
}

// 设置图片参数
IL_API ILboolean IL_APIENTRY ilSetImageParameter(ILuint image, ILenum mode, ILint value)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    switch (mode) {
    case IL_IMAGE_TYPE:
        break;
    case IL_IMAGE_MODE:
        pImage->mode = value;
    case IL_IMAGE_ORIGIN:
        pImage->origin = value;
    case IL_IMAGE_WIDTH:
        pImage->width = value;
        break;
    case IL_IMAGE_HEIGHT:
        pImage->height = value;
        break;
    case IL_IMAGE_FORMAT:
        // pImage->format=value;
        break;

    case IL_IMAGE_STRIDE:
    case IL_IMAGE_SIZE_OF_DATA:
        break;

    case IL_IMAGE_LAYER_COUNT: // 设置层数量
    case IL_IMAGE_FRAME_COUNT: // 设置帧数量
        ilSetLayerCount(image, value);
        break;

        /*
        case IL_IMAGE_FRAME_COUNT: // 设置帧数量
        {
            ILuint count = value;

            // 申请数组
            ILFrame* frames = (ILFrame*) ilAlloc(sizeof(ILFrame) * count);
            if (!frames) {
                ilSetError(IL_ERROR_OUT_OF_MEMORY);
                return IL_FALSE;
            }

            // 复制旧数据
            if (pImage->frames && pImage->frameCount) {
                memcpy(frames, pImage->frames, sizeof(ILFrame) * std::min(pImage->frameCount, count));
            }

            // 初始化剩余
            if (count > pImage->frameCount) {
                memset(frames + pImage->frameCount, 0, sizeof(ILFrame) * (count - pImage->frameCount));
            }
            else { // 释放纹理
                // todo...
            }

            ilFree(pImage->frames);
            pImage->frames     = frames;
            pImage->frameCount = count;

            break;
        }
        */

        /*
        case IL_PALETTE_TYPE:
            return ilGetTextureLevelParameter(pImage->canvas, 0, IL_PALETTE_TYPE);
        case IL_PALETTE_SIZE:
            return ilGetTextureLevelParameter(pImage->canvas, 0, IL_PALETTE_SIZE);
        default:
            break;
        */

    default:
        ilSetError(IL_ERROR_INVALID_PARAM);
        return IL_FALSE;
    }

    return IL_TRUE;
}

// 获取图片数据
/*
IL_API ILubyte* IL_APIENTRY ilGetImageData(ILuint image)
{
    ILImage* pImage = _m_images.address(image);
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
    ILImage* pImage = _m_images.address(image);
    if (pImage) {
        ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        if (pTexture && pTexture->palette) {
            return pTexture->palette->data;
        }
    }
    return NULL;
}
*/

//------------------------------------------------------------------------------
// 层
//------------------------------------------------------------------------------

ILLayer* ilCreateLayer()
{
    return NULL;
}

ILboolean ilDeleteLayer(ILLayer* layer)
{
    if (!layer) {
        return IL_FALSE;
    }

    if (layer->texture) {
        ilDeleteTexture(layer->texture);
        layer->texture = IL_NONE;
    }

    return IL_TRUE;
}

// 设置层数量
ILboolean ilSetLayerCount(ILuint image, ILuint count)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    // 申请数组
    ILLayer* layers = (ILLayer*) ilAlloc(sizeof(ILLayer) * count);
    if (!layers) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return IL_FALSE;
    }

    // 复制旧数据
    if (pImage->layers && pImage->layerCount) {
        memcpy(layers, pImage->layers, sizeof(ILLayer) * std::min(pImage->layerCount, count));
    }

    // 初始化剩余
    if (count > pImage->layerCount) {
        memset(layers + pImage->layerCount, 0, sizeof(ILLayer) * (count - pImage->layerCount));
    }
    else if (count < pImage->layerCount) { // 释放纹理
        for (ILuint i = count; i < pImage->layerCount; ++i) {
            if (pImage->layers[i].texture) {
                // todo...
            }
        }
    }

    ilFree(pImage->layers);
    pImage->layers     = layers;
    pImage->layerCount = count;

    return IL_TRUE;
}

// 添加层
ILuint ilAddLayer(ILuint image, ILuint pos)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    // 申请数组
    ILLayer* layers = (ILLayer*) ilAlloc(sizeof(ILLayer) * (pImage->layerCount + 1));
    if (!layers) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return IL_FALSE;
    }

    if (pos >= pImage->layerCount) {
        pos = pImage->layerCount;
    }

    // 插入

    // 复制前面的
    if (pos > 0) {
        memcpy(layers, pImage->layers, sizeof(ILLayer) * pos);
    }

    // 复制后面的
    if (pos < pImage->layerCount) {
        memcpy(layers + pos + 1, pImage->layers + pos, sizeof(ILLayer) * (pImage->layerCount - pos));
    }

    // 设置当前层属性
    layers[pos].type    = 0;
    layers[pos].x       = 0;
    layers[pos].y       = 0;
    layers[pos].width   = pImage->width;
    layers[pos].height  = pImage->height;
    layers[pos].texture = 0;

    ilFree(pImage->layers);
    pImage->layers = layers;
    ++pImage->layerCount;

    return pos;
}

// 获取层
// ILuint ilGetLayer(ILuint image, ILuint pos)
//{
//    ILImage* pImage = _m_images.address(image);
//    if (pImage) {
//        if (pos < pImage->layerCount) {
//            return pImage->layers[pos];
//        }
//    }
//    return 0;
//}

// 获取层参数
ILint ilGetLayerParameter(ILuint image, ILuint layer, ILenum mode)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    if (layer >= pImage->layerCount) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    switch (mode) {
    case IL_LAYER_OFFSET_X:
        return pImage->layers[layer].x;
    case IL_LAYER_OFFSET_Y:
        return pImage->layers[layer].y;
    case IL_LAYER_WIDTH:
        return pImage->layers[layer].width;
    case IL_LAYER_HEIGHT:
        return pImage->layers[layer].height;
    case IL_LAYER_TEXTURE:
        return pImage->layers[layer].texture;
    case IL_FRAME_DURATION:
        return pImage->layers[layer].duration;
    case IL_FRAME_DISPOSAL:
        return pImage->layers[layer].disposal;
    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

// 设置层参数
ILboolean ilSetLayerParameter(ILuint image, ILuint layer, ILenum mode, ILint value)
{
    ILImage* pImage = _m_images.address(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    if (layer >= pImage->layerCount) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return IL_FALSE;
    }

    switch (mode) {
    case IL_LAYER_OFFSET_X:
        pImage->layers[layer].x = value;
        break;
    case IL_LAYER_OFFSET_Y:
        pImage->layers[layer].y = value;
        break;
    case IL_LAYER_WIDTH:
        pImage->layers[layer].width = value;
        break;
    case IL_LAYER_HEIGHT:
        pImage->layers[layer].height = value;
        break;
    case IL_LAYER_TEXTURE:
        pImage->layers[layer].texture = value;
        break;
    case IL_FRAME_DURATION:
        pImage->layers[layer].duration = value;
        break;
    case IL_FRAME_DISPOSAL:
        pImage->layers[layer].disposal = value;
        break;
    default:
        ilSetError(IL_ERROR_INVALID_ENUM);
        return IL_FALSE;
    }

    return IL_TRUE;
}

//------------------------------------------------------------------------------
// 帧
//------------------------------------------------------------------------------

// 添加帧
ILuint ilAddFrame(ILuint image, ILuint pos)
{
    return ilAddLayer(image, pos);
}

// 获取图片帧参数
ILuint ilGetFrameParameter(ILuint image, ILuint frame, ILenum mode)
{
    return ilGetLayerParameter(image, frame, mode);
}

// 获取图片帧参数
ILboolean ilSetFrameParameter(ILuint image, ILuint frame, ILenum mode, ILint value)
{
    return ilSetLayerParameter(image, frame, mode, value);
}

/*
// 获取图片数据
IL_API ILubyte* IL_APIENTRY ilGetData(ILuint image)
{
    ILImage* pImage = _m_images.address(image);
    if (pImage) {
        return pImage->buffer.data;
    }
    return NULL;
}

IL_API ILubyte* IL_APIENTRY ilGetTextureData(ILuint image, ILuint texture, ILuint level, ILuint depth)
{
    ILImage* pImage = _m_images.address(image);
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
    ILImage* pImage = _m_images.address(image);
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

#ifdef __cplusplus
}
#endif
