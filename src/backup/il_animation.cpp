#include "il_texture.h"
#include "il_buffer.h"
#include "il_image.h"

#include "il_cpp.h"

static slot_array<ILAnimation> _m_animations;

#ifdef __cplusplus
extern "C"
{
#endif

// 创建动画
ILuint ilCreateAnimation()
{
    ILuint id = _m_animations.generateID();

    return id;
}

// 清空动画
static void AnimationClear(ILAnimation* pAnimation)
{
    if (pAnimation->frames) {
        ilFree(pAnimation->frames);
        pAnimation->frames = NULL;
    }
    pAnimation->count   = 0;
    pAnimation->time    = 0.0f;
    pAnimation->current = 0;
}

// 删除动画
ILboolean ilDeleteAnimation(ILuint animation)
{
    ILAnimation* pAnimation = _m_animations.getPtr(animation);
    if (!pAnimation) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    AnimationClear(pAnimation);

    _m_animations.deleteID(animation);

    return IL_TRUE;
}

// 获取动画参数
ILint ilGetAnimationParameter(ILuint animation, ILenum mode)
{
    ILAnimation* pAnimation = _m_animations.getPtr(animation);
    if (!pAnimation) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    switch (mode) {
    case IL_ANIMATION_FRAME_COUNT:
        return pAnimation->count;
    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

// 设置帧数量
ILboolean ilAnimationSetCount(ILuint animation, ILuint count)
{
    ILAnimation* pAnimation = _m_animations.getPtr(animation);
    if (!pAnimation) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    if (count == 0) {
        AnimationClear(pAnimation);
        return IL_TRUE;
    }

    if (pAnimation->count == count) {
        return IL_TRUE;
    }

    // 申请帧列表
    ILFrame* pFrames = (ILFrame*) ilAlloc(sizeof(ILFrame) * count);
    if (!pFrames) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return IL_FALSE;
    }

    // 复制旧数据
    if (pAnimation->count) {
        memcpy(pFrames, pAnimation->frames, sizeof(ILFrame) * pAnimation->count);
    }

    if (pAnimation->count < count) {
        memset(pFrames + pAnimation->count, 0, sizeof(ILFrame) * (count - pAnimation->count));
    }

    // 释放旧帧列表
    ilFree(pAnimation->frames);

    // 设置参数
    pAnimation->count  = count;
    pAnimation->frames = pFrames;

    // pAnimation->time = 0.0f;
    if (pAnimation->current >= count) {
        pAnimation->current = count - 1;
    }

    return IL_TRUE;
}

#ifdef __cplusplus
}
#endif
