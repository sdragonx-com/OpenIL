#include "../il_core.h"

#include <gif/gif_lib.h>

#ifdef __cplusplus
extern "C"
{
#endif

ILboolean ilCheckGif(ILhandle file)
{
    ILubyte data[3];
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, data, sizeof(data));
    ilSeekFile(file, 0, IL_SEEK_SET);

    return data[0] == 'G' && data[1] == 'I' && data[2] == 'F';
}

static int gif_read_fn(GifFileType* gif, GifByteType* data, int size)
{
    ILhandle file = (ILhandle) gif->UserData;

    return (int) ilReadFile(file, data, size);
}

ILuint ilLoadGif(ILhandle file)
{
    int error;
    GifFileType* gif = DGifOpen(file, gif_read_fn, &error);

    // 解析所有帧
    if (DGifSlurp(gif) != GIF_OK) {
        printf("gif> read gif data failed.\n");
        DGifCloseFile(gif, &error);
        return false;
    }

    const ILuint width  = gif->SWidth;
    const ILuint height = gif->SHeight;
    const ILuint frames = gif->ImageCount;

    // 创建图像
    ILuint image = ilCreateImage(width, height, IL_FORMAT_RGBA, frames, IL_IMAGE_MODE_ANIMATED);

    ilSetImageParameter(image, IL_IMAGE_ORIGIN, IL_ORIGIN_UPPER_LEFT);

    // 全局调色板
    if (gif->SColorMap) {
        // ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        // pTexture->palette   = ilCreatePalette(IL_PALETTE_RGB24, gif->SColorMap->ColorCount, gif->SColorMap->Colors);
    }

    // 解析帧数据
    for (ILuint i = 0; i < frames; ++i) {
        const SavedImage& frame = gif->SavedImages[i];

        // add frame

        // 获取尺寸和偏移
        const int x = frame.ImageDesc.Left;
        const int y = frame.ImageDesc.Top;
        const int w = frame.ImageDesc.Width;
        const int h = frame.ImageDesc.Height;

        ILuint texture = ilCreateTexture(IL_TEXTURE_2D, w, h, 1, IL_FORMAT_RGBA);
        // ILTexture* pTexture = ilGetTexturePtr(pFrame->texture);

        ilSetFrameParameter(image, i, IL_FRAME_OFFSET_X, x);
        ilSetFrameParameter(image, i, IL_FRAME_OFFSET_Y, y);
        ilSetFrameParameter(image, i, IL_FRAME_WIDTH, w);
        ilSetFrameParameter(image, i, IL_FRAME_HEIGHT, h);
        ilSetFrameParameter(image, i, IL_FRAME_TEXTURE, texture);

        // 局部调色板
        if (frame.ImageDesc.ColorMap) {
            // pTexture->palette = ilCreatePalette(IL_PALETTE_RGB24, frame.ImageDesc.ColorMap->ColorCount, frame.ImageDesc.ColorMap->Colors);
        }

        // 确定调色板（局部优先，否则全局）
        ColorMapObject* pal = frame.ImageDesc.ColorMap ? frame.ImageDesc.ColorMap : gif->SColorMap;
        if (!pal) {
            // return false; // 没有调色板无法转换
        }

        // 透明色
        int disposalMode        = 0;
        ILuint transparentIndex = (ILuint) NO_TRANSPARENT_COLOR;
        GraphicsControlBlock gcb;
        int result = DGifSavedExtensionToGCB(gif, i, &gcb);
        if (result == GIF_OK) {
            disposalMode     = gcb.DisposalMode;
            transparentIndex = gcb.TransparentColor;
        }
        ilSetFrameParameter(image, i, IL_FRAME_DISPOSAL, disposalMode);

        // 读取数据
        ILubyte* dest = ilGetTextureData(texture, 0, 0);
        ILuint stride = ilGetTextureLevelParameter(texture, 0, IL_TEXTURE_STRIDE);
        for (int y = 0; y < h; ++y) {
            GifByteType* src = frame.RasterBits + w * y;
            ILubyte* line    = dest + stride * y;
            for (int x = 0; x < w; ++x) {
                ILuint id = src[x];
                if (id == transparentIndex) {
                    line[0] = 0;
                    line[1] = 0;
                    line[2] = 0;
                    line[3] = 0;
                }
                else {
                    GifColorType color = pal->Colors[id];
                    line[0]            = color.Red;
                    line[1]            = color.Green;
                    line[2]            = color.Blue;
                    line[3]            = 255;
                }
                line += 4;
            }
        }

        // 解析帧延迟
        for (int j = 0; j < frame.ExtensionBlockCount; ++j) {
            const ExtensionBlock& ext = frame.ExtensionBlocks[j];
            if (ext.Function == GRAPHICS_EXT_FUNC_CODE && ext.ByteCount >= 4) {
                int delay_centisec = ext.Bytes[1] | (ext.Bytes[2] << 8);
                ilSetFrameParameter(image, i, IL_FRAME_DURATION, delay_centisec * 10);
                break;
            }
        }
    }

    return image;
}

ILenum ilSaveGif(ILhandle file, const ILImage* image)
{
}


#ifdef __cplusplus
}
#endif
