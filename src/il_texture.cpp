#include "il_texture.h"
#include "il_buffer.h"
#include "il_image.h"

#include "il_cpp.h"

static slot_array<ILTexture> _m_textures;

#ifdef __cplusplus
extern "C"
{
#endif

// 创建纹理
ILuint ilCreateTexture(ILtexture_type type, ILuint width, ILuint height, ILuint depth, ILformat format)
{
    // 检查参数
    if (width == 0 || height == 0) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    // 检查纹理类型
    ILuint slices;
    switch (type) {
    case IL_TEXTURE_2D:
        slices = 1;
        break;
    case IL_TEXTURE_2D_ARRAY:
    case IL_TEXTURE_3D:
        if (depth == 0) {
            ilSetError(IL_ERROR_INVALID_PARAM);
            return 0;
        }
        slices = depth;
        break;
    case IL_TEXTURE_CUBE_MAP:
        slices = 6;
        break;
    default:
        ilSetError(IL_ERROR_INVALID_ENUM);
        return 0;
    }

    // 计算行宽
    ILuint pixelBits = ilFormatBits(format);
    ILsizei rowSize  = (width * pixelBits + 7) / 8;
    if (rowSize == 0) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    // 行对齐
    ILsizei align  = ilGetInteger(IL_ROW_ALIGNMENT);
    ILsizei r      = rowSize % align;
    ILsizei stride = r ? rowSize + (align - r) : rowSize;

    // 计算图像大小
    ILsizei dataSize = stride * height;

    // 申请纹理对象
    ILuint texture = _m_textures.allocate();
    if (!texture) {
        return 0;
    }

    ILTexture* pTexture = _m_textures.address(texture);
    pTexture->type      = type;
    pTexture->mipmaps   = 1;

    ILSurface* pSurface = &pTexture->levels[0];

    // 申请切片空间
    pSurface->buffers = (ILBuffer**) ilAlloc(sizeof(ILBuffer*) * depth);
    if (!pSurface->buffers) {
        _m_textures.deallocate(texture);
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return 0;
    }
    memset(pSurface->buffers, 0, sizeof(sizeof(ILBuffer*) * depth));

    // 申请缓冲区
    for (ILuint i = 0; i < slices; ++i) {
        pSurface->buffers[i] = ilCreateBuffer(dataSize, NULL);
        if (!pSurface->buffers[i]) {
            for (ILuint j = 0; j < i; ++j) {
                ilDeleteBuffer(pSurface->buffers[j]);
                pSurface->buffers[j] = NULL;
            }
            ilFree(pSurface->buffers);
            _m_textures.deallocate(texture);
            ilSetError(IL_ERROR_OUT_OF_MEMORY);
            return 0;
        }
        pSurface->buffers[i]->size = dataSize;
    }

    // 设置面属性
    pSurface->format = format;
    pSurface->width  = width;
    pSurface->height = height;
    pSurface->depth  = slices;
    pSurface->stride = stride;

    return texture;
}

// 删除纹理
ILboolean ilDeleteTexture(ILuint texture)
{
    ILTexture* pTexture = _m_textures.address(texture);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    for (ILuint level = 0; level < IL_TEXTURE_MAX_LEVELS; ++level) {
        ILSurface* pSurface = &pTexture->levels[level];
        if (pSurface->buffers) {
            for (ILuint slice = 0; slice < pSurface->depth; ++slice) {
                ilDeleteBuffer(pSurface->buffers[slice]);
                pSurface->buffers[slice] = NULL;
            }
            ilFree(pSurface->buffers);
            pSurface->depth   = 0;
            pSurface->buffers = NULL;
        }
    }

    return _m_textures.deallocate(texture);
}

// 获取纹理参数
IL_API ILint IL_APIENTRY ilGetTextureParameter(ILuint texture, ILenum mode)
{
    ILTexture* pTexture = _m_textures.address(texture);

    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    switch (mode) {
    case IL_TEXTURE_TYPE:
        return pTexture->type;
    case IL_TEXTURE_MIPMAP_LEVELS:
        return pTexture->mipmaps;

    case IL_PALETTE_TYPE:
        if (pTexture->palette) {
            return pTexture->palette->type;
        }
        return IL_PALETTE_NONE;
    case IL_PALETTE_COUNT:
        if (pTexture->palette) {
            return pTexture->palette->size / (ilPaletteBits(pTexture->palette->type) / 8);
        }
        return 0;
    case IL_PALETTE_DATA_SIZE:
        if (pTexture->palette) {
            return pTexture->palette->size;
        }
        return 0;

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

// 获取纹理 Mipmaps 层参数
IL_API ILint IL_APIENTRY ilGetTextureLevelParameter(ILuint texture, ILuint level, ILenum mode)
{
    ILTexture* pTexture = _m_textures.address(texture);

    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    if (level >= pTexture->mipmaps) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    switch (mode) {
    case IL_TEXTURE_FORMAT:
        return pTexture->levels[level].format;
    case IL_TEXTURE_WIDTH:
        return pTexture->levels[level].width;
    case IL_TEXTURE_HEIGHT:
        return pTexture->levels[level].height;
    case IL_TEXTURE_DEPTH:
        return pTexture->levels[level].depth;
    case IL_TEXTURE_STRIDE:
        return pTexture->levels[level].stride;
    case IL_TEXTURE_SLICE_SIZE: {
        ILSurface* pSurface = &pTexture->levels[level];
        return pSurface->width * pSurface->stride;
    }
    case IL_TEXTURE_DATA_SIZE: {
        ILSurface* pSurface = &pTexture->levels[level];
        return pSurface->width * pSurface->stride * pSurface->depth;
    }

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

IL_API ILint64 IL_APIENTRY ilGetTextureLevelParameter64(ILuint texture, ILuint level, ILenum mode)
{
    ILTexture* pTexture = _m_textures.address(texture);

    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    if (level >= pTexture->mipmaps) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    switch (mode) {
    case IL_TEXTURE_FORMAT:
        return pTexture->levels[level].format;
    case IL_TEXTURE_WIDTH:
        return pTexture->levels[level].width;
    case IL_TEXTURE_HEIGHT:
        return pTexture->levels[level].height;
    case IL_TEXTURE_DEPTH:
        return pTexture->levels[level].depth;
    case IL_TEXTURE_STRIDE:
        return pTexture->levels[level].stride;
    case IL_TEXTURE_SLICE_SIZE: {
        ILSurface* pSurface = &pTexture->levels[level];
        return pSurface->width * pSurface->stride;
    }
    case IL_TEXTURE_DATA_SIZE: {
        ILSurface* pSurface = &pTexture->levels[level];
        return pSurface->width * pSurface->stride * pSurface->depth;
    }

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

// 获取纹理数据
IL_API ILubyte* IL_APIENTRY ilGetTextureData(ILuint texture, ILuint level, ILuint slice)
{
    ILTexture* pTexture = _m_textures.address(texture);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return NULL;
    }

    if (level >= 32) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return NULL;
    }

    if (slice >= pTexture->levels[level].depth) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return NULL;
    }

    return pTexture->levels[level].buffers[slice]->data;
}

// 获取纹理调色板数据
IL_API ILubyte* IL_APIENTRY ilGetTexturePalette(ILuint texture)
{
    ILTexture* pTexture = _m_textures.address(texture);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return NULL;
    }

    if (pTexture->palette) {
        return pTexture->palette->data;
    }

    return NULL;
}

// 设置纹理调色板
IL_API ILboolean IL_APIENTRY ilSetTexturePalette(ILuint texture, ILpalette_type type, ILuint size, const ILvoid* data)
{
    ILTexture* pTexture = _m_textures.address(texture);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    if (pTexture->palette) {
        ilDeletePalette(pTexture->palette);
    }

    pTexture->palette = ilCreatePalette(type, size, data);

    return NULL;
}

// 根据格式读取调色板
IL_API ILsizei IL_APIENTRY ilReadTexturePalette(ILuint texture, ILpalette_type format, ILubyte* palette)
{
    ILTexture* pTexture = _m_textures.address(texture);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    if (!pTexture->palette) {
        // ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    return ilReadPalette(pTexture->palette, format, palette);
}

IL_API void IL_APIENTRY ilReadPixels(
    ILuint texture,
    ILint x, ILint y, ILint z,
    ILuint width, ILuint height, ILuint depth,
    ILenum format, void* Data
)
{
    ILTexture* pTexture = _m_textures.address(texture);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return ;
    }
}

#ifdef __cplusplus
}
#endif
