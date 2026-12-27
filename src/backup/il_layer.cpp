#include "il_texture.h"
#include "il_buffer.h"
#include "il_image.h"

#include <vector>

static std::vector<ILLayer*> _m_layers(64);

#ifdef __cplusplus
extern "C"
{
#endif

// 申请索引
static ILuint ilGenerateID()
{
    ILuint id = 1;
    for (ILuint i = 1; i < _m_layers.size(); ++i) {
        if (_m_layers[i] == NULL) {
            id = i;
            break;
        }
    }

    // 添加索引
    if (id == _m_layers.size()) {
        _m_layers.push_back(NULL);
    }

    // 初始化
    ILLayer* layer = (ILLayer*) ilAlloc(sizeof(ILLayer));
    if (!layer) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return NULL;
    }
    memset(layer, 0, sizeof(ILLayer));

    _m_layers[id] = layer;

    return id;
}

// 删除索引
static ILboolean ilDeleteID(ILuint id)
{
    if (id < _m_layers.size()) {
        if (_m_layers[id]) {
            ilFree(_m_layers[id]);
            _m_layers[id] = NULL;
            return IL_TRUE;
        }
    }
    return IL_FALSE;
}

// 获取层指针
ILLayer* ilGetLayerPtr(ILuint id)
{
    if (id < _m_layers.size() && _m_layers[id]) {
        return _m_layers[id];
    }
    return NULL;
}

// 创建层
ILuint ilCreateLayer(ILlayer_type type, ILint x, ILint y, ILint width, ILint height)
{
    ILuint id = ilGenerateID();

    if (!id) {
        return id;
    }

    ILLayer* pLayer = ilGetLayerPtr(id);
    pLayer->type    = type;
    pLayer->x       = x;
    pLayer->y       = y;
    pLayer->width   = width;
    pLayer->height  = height;

    return id;
}

// 删除层
ILboolean ilDeleteLayer(ILuint id)
{
    ILLayer* pLayer = ilGetLayerPtr(id);
    if (pLayer) {
        if (pLayer->texture) {
            ilDeleteTexture(pLayer->texture);
        }

        switch (pLayer->type) {
        case IL_LAYER_IMAGE:
            ilDeleteTexture(pLayer->texture);
            pLayer->texture = 0;
            break;
        case IL_LAYER_ANIMATION:
            /*
            if (pLayer->animation.frames) {
                ilFree(pLayer->animation.frames);
                pLayer->animation.frames = NULL;
            }
            pLayer->animation.count = 0;
            */
            break;
        }

        ilDeleteID(id);

        return IL_TRUE;
    }
    return IL_FALSE;
}

// 获取层参数
ILuint ilGetLayerParameter(ILuint layer, ILenum mode)
{
    ILLayer* pLayer = ilGetLayerPtr(layer);
    if (pLayer) {
        switch (mode) {
        case IL_LAYER_TYPE:
            return pLayer->type;
        case IL_LAYER_WIDTH:
            return pLayer->width;
        case IL_LAYER_HEIGHT:
            return pLayer->height;

        // Image Layer
        case IL_LAYER_TEXTURE:
            if (pLayer->type == IL_LAYER_IMAGE) {
                return pLayer->texture;
            }

        // Animation Layer
        // case IL_LAYER_FRAME_COUNT:
            // return
            //            if (pLayer->type == IL_LAYER_IMAGE) {
            //                return pLayer->animation.count;
            //            }
            //        case IL_LAYER_FRAME_TEXTURE:
            //            if (pLayer->type == IL_LAYER_IMAGE) {
            //                return pLayer->animation.frames[]
            //            }
        default:
            break;
        }
    }
    // err
    return 0;
}

// ILuint ilGetLayerAnimationFrame(ILuint layer, ILuint frame)
//{
//     ILLayer* pLayer = ilGetLayerPtr(layer);
//     if (pLayer) {
//         switch (pLayer->type) {
//         case IL_LAYER_IMAGE:
//             return pLayer->texture;
//             break;
//         case IL_LAYER_ANIMATION:
//             if (frame < pLayer->animation.count) {
//                 return pLayer->animation.frames[frame].texture;
//             }
//             break;
//         }
//     }
//     return 0;
// }

#ifdef __cplusplus
}
#endif
