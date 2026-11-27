#include "../il_core.h"
#include "../il_image.h"
#include "../il_layer.h"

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

typedef struct
{
    const unsigned char* data;
    size_t size;
    size_t pos;
} MemoryBuffer;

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
    ILuint image    = ilCreateImage(width, height, IL_FORMAT_RGBA);
    ILImage* pImage = ilGetImage(image);

    pImage->frames = (ILFrame*) ilAlloc(sizeof(ILFrame) * frames);
    if (!pImage->frames) {
        ilDeleteImage(image);
        ilSetError(IL_ERROR_OUT_OF_MEMORY);
        return 0;
    }
    pImage->frameCount = frames;

    // 全局调色板
    if (gif->SColorMap) {
        // ILTexture* pTexture = ilGetTexturePtr(pImage->canvas);
        // pTexture->palette   = ilCreatePalette(IL_PALETTE_RGB24, gif->SColorMap->ColorCount, gif->SColorMap->Colors);
    }

    // 解析帧数据
    for (ILuint i = 0; i < frames; ++i) {
        const SavedImage& frame = gif->SavedImages[i];
        ILFrame* pFrame         = &pImage->frames[i];

        // 获取尺寸和偏移
        const int w = frame.ImageDesc.Width;
        const int h = frame.ImageDesc.Height;

        pFrame->x      = frame.ImageDesc.Left;
        pFrame->y      = frame.ImageDesc.Top;
        pFrame->width  = w;
        pFrame->height = h;

        pFrame->texture     = ilCreateTexture(IL_TEXTURE_2D, w, h, 1, IL_FORMAT_RGBA);
        ILTexture* pTexture = ilGetTexturePtr(pFrame->texture);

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
        ILuint transparentIndex = SIZE_MAX;
        GraphicsControlBlock gcb;
        int result = DGifSavedExtensionToGCB(gif, i, &gcb);
        if (result == GIF_OK && gcb.TransparentColor != NO_TRANSPARENT_COLOR) {
            disposalMode     = gcb.DisposalMode;
            transparentIndex = gcb.TransparentColor;
        }

        // 读取数据
        // ILuint size = frame.ImageDesc.Width * frame.ImageDesc.Height;
        for (int y = 0; y < h; ++y) {
            GifByteType* src = frame.RasterBits + w * y;
            ILubyte* dest    = pTexture->levels[0].buffers[0]->data + pTexture->levels[0].stride * y;
            for (int x = 0; x < w; ++x) {
                ILuint id = src[x];
                if (id == transparentIndex) {
                    dest[0] = 0;
                    dest[1] = 0;
                    dest[2] = 0;
                    dest[3] = 0;
                }
                else {
                    GifColorType color = pal->Colors[id];
                    dest[0]            = color.Red;
                    dest[1]            = color.Green;
                    dest[2]            = color.Blue;
                    dest[3]            = 255;
                }
                dest += 4;
            }
        }

        // 解析帧延迟
        for (int j = 0; j < frame.ExtensionBlockCount; ++j) {
            const ExtensionBlock& ext = frame.ExtensionBlocks[j];
            if (ext.Function == GRAPHICS_EXT_FUNC_CODE && ext.ByteCount >= 4) {
                int delay_centisec = ext.Bytes[1] | (ext.Bytes[2] << 8);
                pFrame->duration   = delay_centisec * 10;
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
