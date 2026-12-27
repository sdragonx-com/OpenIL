#include "../il_core.h"
#include "../il_image.h"

#ifdef __cplusplus
extern "C"
{
#endif

// clang-format off

#if !defined(_WINGDI_)

;
#pragma pack(push, 1)

// BMP 数据
typedef struct tagBITMAP
{
    int32_t bmType;
    int32_t bmWidth;
    int32_t bmHeight;
    int32_t bmWidthBytes;
    uint16_t bmPlanes;
    uint16_t bmBitsPixel;
    void* bmBits;
} BITMAP;

// BMP 文件结构：BITMAPFILEHEADER + BITMAPINFOHEADER + PALETTE + DATA
typedef struct tagBITMAPFILEHEADER
{
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
} BITMAPFILEHEADER;

typedef struct tagBITMAPINFOHEADER
{
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BITMAPINFOHEADER;

typedef struct tagRGBQUAD
{
    uint8_t rgbBlue;
    uint8_t rgbGreen;
    uint8_t rgbRed;
    uint8_t rgbReserved;
} RGBQUAD;

typedef struct tagBITMAPINFO
{
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD bmiColors[1];
} BITMAPINFO;

#pragma pack(pop)

#endif // _WINGDI_
// clang-format on

ILboolean ilCheckBmp(ILhandle file)
{
    ILubyte data[2];
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, data, sizeof(data));

    return data[0] == 'B' && data[1] == 'M';
}

ILuint ilLoadBmp(ILhandle file)
{
    BITMAPFILEHEADER bmFile;
    BITMAPINFOHEADER bmInfo;

    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, (ILubyte*) &bmFile, sizeof(bmFile));
    ilReadFile(file, (ILubyte*) &bmInfo, sizeof(bmInfo));

    ILformat format;

    // 判断格式
    switch (bmInfo.biBitCount) {
    case 1:
        format = IL_FORMAT_INDEX1;
        break;
    case 2:
        format = IL_FORMAT_INDEX2;
        break;
    case 4:
        format = IL_FORMAT_INDEX4;
        break;
    case 8:
        format = IL_FORMAT_INDEX8;
        break;
    case 24:
        format = IL_FORMAT_BGR;
        break;
    case 32:
        format = IL_FORMAT_BGRA;
        break;
    default:
        format = IL_FORMAT_NONE;
        break;
    }

    if (format == IL_FORMAT_NONE) {
        // printf("...")
        return 0;
    }

    // 创建图像
    ILuint image   = ilCreateImage(bmInfo.biWidth, bmInfo.biHeight, format, 1, IL_IMAGE_MODE_LAYERD);
    ILuint texture = ilCreateTexture(IL_TEXTURE_2D, bmInfo.biWidth, bmInfo.biHeight, 1, format);

    ilSetImageParameter(image, IL_IMAGE_ORIGIN, bmInfo.biHeight < 0 ? IL_ORIGIN_UPPER_LEFT : IL_ORIGIN_LOWER_LEFT);
    ilSetLayerParameter(image, 0, IL_LAYER_TEXTURE, texture);

    // 读取调色板
    if (bmInfo.biBitCount <= 8) {
        ILuint paletteCount = 1 << bmInfo.biBitCount;
        ilSetTexturePalette(texture, IL_PALETTE_BGR32, paletteCount, NULL);
        ILubyte* data = ilGetTexturePalette(texture);
        ilReadFile(file, data, paletteCount * 4);
    }

    // 读取图片数据
    ILubyte* data = ilGetTextureData(texture, 0, 0);
    ILuint size   = ilGetTextureLevelParameter(texture, 0, IL_TEXTURE_SLICE_SIZE);
    ilReadFile(file, data, size);

    return image;
}

ILenum ilSaveBmp(ILhandle file, const ILImage* image)
{
    return 0;
}

ILenum ilSaveBmp1(ILhandle file, int width, int height, int pixelbits, int stride, void* data, void* palette)
{
    // __cgl_unused(stride);

    BITMAPFILEHEADER bmFile;
    BITMAPINFOHEADER bmInfo;
    // RGBQUAD pal[256] = { RGBQUAD() };
    int paletteSize = (pixelbits < 15) ? 4 * (1 << pixelbits) : 0;
    int linebytes;

    // 计算行宽
    if (pixelbits < 8) {
        int pixels = 8 / pixelbits;
        linebytes  = (width + pixels - 1) / pixels;
    }
    else {
        linebytes = width * (pixelbits / 8);
    }

    linebytes += 3;
    linebytes &= ~3;

    // 填充bmpinfo结构
    bmInfo.biSize          = le_conv32(sizeof(BITMAPINFOHEADER));
    bmInfo.biWidth         = le_conv32(width);
    bmInfo.biHeight        = le_conv32(height);
    bmInfo.biPlanes        = le_conv16(1);
    bmInfo.biBitCount      = le_conv16(pixelbits);
    bmInfo.biCompression   = 0;
    bmInfo.biSizeImage     = le_conv32(linebytes * height);
    bmInfo.biXPelsPerMeter = 0;
    bmInfo.biYPelsPerMeter = 0;
    bmInfo.biClrUsed       = le_conv32(paletteSize);
    bmInfo.biClrImportant  = 0;

    // 填充文件头
    bmFile.bfType      = le_conv16(0x4D42); // 'BM' WINDOWS_BITMAP_SIGNATURE
    bmFile.bfSize      = le_conv32(sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * paletteSize + bmInfo.biSizeImage);
    bmFile.bfReserved1 = 0;
    bmFile.bfReserved2 = 0;
    bmFile.bfOffBits   = le_conv32(sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * paletteSize);

    // 写入数据
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilWriteFile(file, (ILubyte*) &bmFile, sizeof(BITMAPFILEHEADER));
    ilWriteFile(file, (ILubyte*) &bmInfo, sizeof(BITMAPINFOHEADER));

    // 写入调色板数据
    if (paletteSize) {
        ilWriteFile(file, (ILubyte*) palette, sizeof(RGBQUAD) * paletteSize);
    }

    // 写入图像数据
    if ((linebytes & 3) == 0) {
        ilWriteFile(file, (ILubyte*) data, linebytes * height);
    }
    else {
        // 如果源数据未对齐。。。再更新吧
        // CGL_LOG("pixel align error.\n");
        return -1;
    }

    return 0;
}

#ifdef __cplusplus
}
#endif
