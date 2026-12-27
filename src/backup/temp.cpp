
//
// 帧数据
//

// 帧属性
typedef enum ILframe_attributes
{
    IL_FRAME_OFFSET_X = 0x1300,
    IL_FRAME_OFFSET_Y,
    IL_FRAME_WIDTH,
    IL_FRAME_HEIGHT,
    IL_FRAME_DURATION, // 帧时长
    IL_FRAME_TEXTURE,  // 帧纹理

} ILframe_attributes;

#if 0

// 动画属性
typedef enum ILanimation_attributes
{
    IL_ANIMATION_FRAME = 0x1400,
    IL_ANIMATION_FRAME_COUNT,
    IL_ANIMATION_TIME,
    IL_ANIMATION_CURRENT_FRAME,

} ILanimation_attributes;

// 创建动画
ILuint ilCreateAnimation();

// 删除动画
ILboolean ilDeleteAnimation(ILuint animation);

//
// Layer
//

typedef enum ILlayer_type
{
    IL_LAYER_NONE,
    IL_LAYER_IMAGE,     // 图片层
    IL_LAYER_ANIMATION, // 动画层
    IL_LAYER_TEXT,      // 文本层
} ILlayer_type;

typedef enum ILlayer_attributes
{
    IL_LAYER_TYPE = 0x1500,
    IL_LAYER_WIDTH,
    IL_LAYER_HEIGHT,

    // Image Layer
    IL_LAYER_TEXTURE,

    // Animation Layer
    // IL_LAYER_FRAME_COUNT,
    // IL_LAYER_FRAME_TEXTURE,
} ILlayer_attributes;

// 创建层
ILuint ilCreateLayer(ILlayer_type type, ILint x, ILint y, ILint width, ILint height);

// 删除层
ILboolean ilDeleteLayer(ILuint layer);

// 获取层参数
ILuint ilGetLayerParameter(ILuint layer, ILenum mode);

// 获取层视口
ILboolean ilGetLayerViewport(ILuint layer, ILint* x, ILint* y, ILint* w, ILint* h);

// 设置层视口
ILboolean ilSetLayerViewport(ILuint layer, ILint x, ILint y, ILint w, ILint h);

// 获取层纹理
ILuint ilGetLayerTexture(ILuint layer);

// 设置层纹理
void ilSetLayerTexture(ILuint layer, ILuint texture);

// 添加帧
// void ilLayerAddFrame(ILuint layer, ILint x, ILint y, ILint width, ILint height, ILuint texture);
// ILuint ilGetLayerAnimationFrame(ILuint layer, ILuint frame);

// 获取层数据
// IL_API ILubyte* IL_APIENTRY ilGetLayerData(ILuint image, ILuint layer);

#endif

// 动画帧
struct ILFrame
{
    ILuint texture;  // 纹理
    ILint offsetX;   // x 偏移量
    ILint offsetY;   // y 偏移量
    ILint width;     // 宽度
    ILint height;    // 高度

    ILuint duration; // frame display time
};

// 精灵
struct ILSprite
{
    ILuint texture; // 纹理
    ILint x;        // x 坐标
    ILint y;        // y 坐标
    ILint width;    // 宽度
    ILint height;   // 高度
    // ILboolean rotate; // 是否旋转

    ILint offsetX; // x 偏移量
    ILint offsetY; // y 偏移量

    ILfloat rotate;
};

// 动画
typedef struct ILAnimation
{
    ILint width;
    ILint height;
    ILuint count;    // 帧数量
    ILFrame* frames; // 帧列表
    ILfloat time;    // 帧计时
    ILuint current;  // 当前帧
} ILAnimation;

/*


ILuint animationCount; // 动画数量
ILuint* animations;    // 动画列表

ILuint spriteCount;    // 精灵数量
ILuint* sprites;       // 精灵列表

ILuint atlasCount;     // 图集数量
ILuint* atlas;         // 图集列表
*/

// 添加帧
ILuint ilAddFrame(ILuint image, ILuint pos)
{
    ILImage* pImage = ilGetImagePtr(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    // 申请数组
    ILFrame* frames = (ILFrame*) ilAlloc(sizeof(ILFrame) * (pImage->frameCount + 1));
    if (!frames) {
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return IL_FALSE;
    }

    if (pos >= pImage->frameCount) {
        pos = pImage->frameCount;
    }

    // 插入

    // 复制前面的
    if (pos > 0) {
        memcpy(frames, pImage->frames, sizeof(ILFrame) * pos);
    }

    // 复制后面的
    if (pos < pImage->frameCount) {
        memcpy(frames + pos + 1, pImage->frames + pos, sizeof(ILFrame) * (pImage->frameCount - pos));
    }

    // 设置当前层属性
    frames[pos].offsetX = 0;
    frames[pos].offsetY = 0;
    frames[pos].width   = pImage->width;
    frames[pos].height  = pImage->height;
    frames[pos].texture = 0;

    ilFree(pImage->frames);
    pImage->frames = frames;
    ++pImage->frameCount;

    return pos;
}

// 获取图片帧参数
ILuint ilGetFrameParameter(ILuint image, ILuint frame, ILenum mode)
{
    ILImage* pImage = ilGetImagePtr(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return 0;
    }

    if (frame >= pImage->frameCount) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return 0;
    }

    ILFrame* pFrame = &pImage->frames[frame];

    switch (mode) {
    case IL_FRAME_OFFSET_X:
        return pFrame->offsetX;
    case IL_FRAME_OFFSET_Y:
        return pFrame->offsetY;
    case IL_FRAME_WIDTH:
        return pFrame->width;
    case IL_FRAME_HEIGHT:
        return pFrame->height;
    case IL_FRAME_DURATION:
        return pFrame->duration;
    case IL_FRAME_TEXTURE:
        return pFrame->texture;
    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_PARAM);
    return 0;
}

// 获取图片帧参数
ILboolean ilSetFrameParameter(ILuint image, ILuint frame, ILenum mode, ILint value)
{
    ILImage* pImage = ilGetImagePtr(image);
    if (!pImage) {
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    if (frame >= pImage->frameCount) {
        ilSetError(IL_ERROR_INVALID_PARAM);
        return IL_FALSE;
    }

    ILFrame* pFrame = &pImage->frames[frame];

    switch (mode) {
    case IL_FRAME_OFFSET_X:
        pFrame->offsetX = value;
        break;
    case IL_FRAME_OFFSET_Y:
        pFrame->offsetY = value;
        break;
    case IL_FRAME_WIDTH:
        pFrame->width = value;
        break;
    case IL_FRAME_HEIGHT:
        pFrame->height = value;
        break;
    case IL_FRAME_DURATION:
        pFrame->duration = value;
        break;
    case IL_FRAME_TEXTURE:
        pFrame->texture = value;
        break;
    default:
        ilSetError(IL_ERROR_INVALID_PARAM);
        return IL_FALSE;
    }

    return IL_TRUE;
}