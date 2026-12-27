#include "../il_core.h"
#include "../il_image.h"

#include <jpeg/turbojpeg.h>

#ifdef __cplusplus
extern "C"
{
#endif

ILboolean ilCheckJpeg(ILhandle file)
{
    ILubyte data[4];
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, data, sizeof(data));

    return data[0] == 0xFF && data[1] == 0xD8 && data[2] == 0xFF && (data[3] == 0xE0 || data[3] == 0xE1);
}

ILuint ilLoadJpeg(ILhandle file)
{
    // 创建图像
    //   ILuint image = ilCreateImage(bmInfo.biWidth, bmInfo.biHeight, 1, format);
}

ILuint ilLoadJpegData(const ILubyte* data, ILsizei size)
{
    // 初始化解压句柄
    tjhandle handle = tj3Init(TJINIT_DECOMPRESS);
    if (!handle) {
        printf("jpeg> init decompress failed.\n");
        return 0;
    }

    // 解析 JPEG 头部
    if (tj3DecompressHeader(handle, data, size) != 0) {
        printf("jpeg> decompress header error: %s\n", tj3GetErrorStr(handle));
        tj3Destroy(handle);
        return 0;
    }

    // 获取图像尺寸
    int width      = tj3Get(handle, TJPARAM_JPEGWIDTH);
    int height     = tj3Get(handle, TJPARAM_JPEGHEIGHT);
    int precision  = tj3Get(handle, TJPARAM_PRECISION);
    int colorspace = tj3Get(handle, TJPARAM_COLORSPACE);

    ILuint image = 0;
    ILuint texture;
    ILformat format;
    int pitch;

    if (colorspace == TJCS_GRAY) { // 灰度图像
        format = IL_FORMAT_LUMINANCE8;
    }
    else {
        if (precision == 8) {
            format    = IL_FORMAT_RGB;
            int pitch = width * 3; // 每行字节数
            // 执行解压图像数据
            image   = ilCreateImage(width, height, format, 1, IL_IMAGE_MODE_LAYERD);
            texture = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);
            ilSetLayerParameter(image, 0, IL_LAYER_TEXTURE, texture);
            ILubyte* data = ilGetTextureData(texture, 0, 0);

            if (tj3Decompress8(handle, data, size, data, pitch, TJPF_RGB) != 0) {
                printf("jpeg> decompress data error: %s\n", tj3GetErrorStr(handle));
            }
        }
        else if (precision == 12) {
            format = IL_FORMAT_RGB16I;
            pitch  = width * 6; // 每行字节数
            // 执行解压图像数据
            image   = ilCreateImage(width, height, format, 1, IL_IMAGE_MODE_LAYERD);
            texture = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);
            ilSetLayerParameter(image, 0, IL_LAYER_TEXTURE, texture);
            ILubyte* data = ilGetTextureData(texture, 0, 0);

            if (tj3Decompress16(handle, data, size, (ILushort*) data, pitch, TJPF_RGB) != 0) {
                printf("jpeg> decompress data error: %s\n", tj3GetErrorStr(handle));
            }
        }
        else if (precision == 16) {
            format = IL_FORMAT_RGB16UI;
            pitch  = width * 6; // 每行字节数
            // 执行解压图像数据
            image   = ilCreateImage(width, height, format, 1, IL_IMAGE_MODE_LAYERD);
            texture = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);
            ilSetLayerParameter(image, 0, IL_LAYER_TEXTURE, texture);
            ILubyte* data = ilGetTextureData(texture, 0, 0);

            if (tj3Decompress16(handle, data, size, (ILushort*) data, pitch, TJPF_RGB) != 0) {
                printf("jpeg> decompress data error: %s\n", tj3GetErrorStr(handle));
            }
        }
        else {
        }
    }

    // 释放句柄
    tj3Destroy(handle);

    return image;
}

ILenum ilSaveJpeg(ILhandle file, const ILImage* image)
{
}


#ifdef __cplusplus
}
#endif
