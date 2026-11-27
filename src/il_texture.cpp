#include "il_texture.h"
#include "il_buffer.h"
#include "il_image.h"

#include <vector>

static std::vector<ILTexture*> _m_textures(64);

#ifdef __cplusplus
extern "C"
{
#endif

// 申请索引
static ILuint ilGenerateID()
{
    ILuint id = 1;
    for (ILuint i = 1; i < _m_textures.size(); ++i) {
        if (_m_textures[i] == NULL) {
            id = i;
            break;
        }
    }

    // 添加索引
    if (id == _m_textures.size()) {
        _m_textures.push_back(NULL);
    }

    // 初始化
    ILTexture* texture = (ILTexture*) ilAlloc(sizeof(ILTexture));
    if (!texture) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return 0;
    }
    memset(texture, 0, sizeof(ILTexture));

    _m_textures[id] = texture;

    return id;
}

// 删除索引
static ILboolean ilDeleteID(ILuint id)
{
    if (id < _m_textures.size()) {
        if (_m_textures[id]) {
            ilFree(_m_textures[id]);
            _m_textures[id] = NULL;
            return IL_TRUE;
        }
    }
    return IL_FALSE;
}

// 获取纹理指针
ILTexture* ilGetTexturePtr(ILuint id)
{
    if (id < _m_textures.size() && _m_textures[id]) {
        return _m_textures[id];
    }
    return NULL;
}

// 创建纹理
ILuint ilCreateTexture(ILtexture_type type, ILuint width, ILuint height, ILuint depth, ILformat format)
{
    // 检查参数
    if (width == 0 || height == 0) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    // check format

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
    ILuint id = ilGenerateID();
    if (!id) {
        return 0;
    }

    ILTexture* pTexture = ilGetTexturePtr(id);
    pTexture->type      = type;
    pTexture->mipmaps   = 1;

    ILSurface* pSurface = &pTexture->levels[0];

    // 申请切片空间
    pSurface->buffers = (ILBuffer**) ilAlloc(sizeof(ILBuffer*) * depth);
    if (!pSurface->buffers) {
        ilDeleteID(id);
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
            ilDeleteID(id);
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

    return id;
}

// 删除纹理
ILboolean ilDeleteTexture(ILuint id)
{
    ILTexture* pTexture = ilGetTexturePtr(id);
    if (pTexture) {
        for (ILuint level = 0; level < 17; ++level) {
            if (pTexture->levels[level].buffers) {
                for (ILuint slice = 0; slice < pTexture->levels[level].depth; ++slice) {
                    ilDeleteBuffer(pTexture->levels[level].buffers[slice]);
                    pTexture->levels[level].buffers[slice] = NULL;
                }
                ilFree(pTexture->levels[level].buffers);
            }
        }
        return IL_TRUE;
    }
    return IL_FALSE;
}

IL_API ILint IL_APIENTRY ilGetTextureParameter(ILuint id, ILenum mode)
{
    ILTexture* pTexture = ilGetTexturePtr(id);

    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    switch (mode) {
    case IL_TEXTURE_TYPE:
        return pTexture->type;
    case IL_TEXTURE_MIPMAPS:
        return pTexture->mipmaps;

    case IL_PALETTE_TYPE:
        if (pTexture->palette) {
            return pTexture->palette->type;
        }
        return IL_PALETTE_NONE;
    case IL_PALETTE_SIZE:
        if (pTexture->palette) {
            return pTexture->palette->size;
        }
        return IL_PALETTE_NONE;

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

IL_API ILint IL_APIENTRY ilGetTextureLevelParameter(ILuint id, ILuint level, ILenum mode)
{
    ILTexture* pTexture = ilGetTexturePtr(id);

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

IL_API ILint64 IL_APIENTRY ilGetTextureLevelParameter64(ILuint id, ILuint level, ILenum mode)
{
    ILTexture* pTexture = ilGetTexturePtr(id);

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
IL_API ILubyte* IL_APIENTRY ilGetTextureData(ILuint id, ILuint level, ILuint depth)
{
    ILTexture* pTexture = ilGetTexturePtr(id);
    if (!pTexture) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return NULL;
    }

    if (level >= 32) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return NULL;
    }

    if (depth >= pTexture->levels[level].depth) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return NULL;
    }

    return pTexture->levels[level].buffers[depth]->data;
}

// 获取纹理调色板
IL_API ILubyte* IL_APIENTRY ilGetTexturePalette(ILuint id)
{
    ILTexture* pTexture = ilGetTexturePtr(id);

    if (!pTexture) {
        return NULL;
    }

    if (pTexture->palette) {
        return pTexture->palette->data;
    }

    return NULL;
}

#ifdef __cplusplus
}
#endif
