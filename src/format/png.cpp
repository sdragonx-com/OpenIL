#include "../il_core.h"
#include "../il_image.h"

#include <png/png.h>

#ifdef __cplusplus
extern "C"
{
#endif

ILboolean ilCheckPng(ILhandle file)
{
    ILubyte data[8];
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, data, sizeof(data));

    return png_sig_cmp(data, 0, 8) == 0;
}

// 自定义错误处理函数
static void png_error_fn(png_structp png_ptr, png_const_charp error_msg)
{
    fprintf(stderr, "png> %s\n", error_msg);

    // 调用 longjmp 跳回 setjmp 点
    longjmp(png_jmpbuf(png_ptr), 1);
}

static void read_file_fn(png_structp png_ptr, png_bytep outBytes, png_size_t byteCountToRead)
{
    FILE* file = (FILE*) png_get_io_ptr(png_ptr);
    fread(outBytes, 1, byteCountToRead, file);
}

static const char* color_type_to_string(png_byte colorType)
{
    switch (colorType) {
    case PNG_COLOR_TYPE_GRAY:
        return "GRAY";
    case PNG_COLOR_TYPE_RGB:
        return "RGB";
    case PNG_COLOR_TYPE_PALETTE:
        return "PALETTE";
    case PNG_COLOR_TYPE_GRAY_ALPHA:
        return "GRAY_ALPHA";
    case PNG_COLOR_TYPE_RGBA:
        return "RGBA";
    default:
        return "Unknown";
    }
}

ILuint ilLoadPng(ILhandle file)
{
    png_structp png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, png_error_fn, NULL);
    png_infop info_ptr  = png_create_info_struct(png_ptr);
    ILuint image        = 0;

    if (!png_ptr || !info_ptr) {
        fprintf(stderr, "png_create_read_struct failed.\n");
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        return 0;
    }


    if (!info_ptr) {
        fprintf(stderr, "png_create_info_struct failed.\n");
        png_destroy_read_struct(&png_ptr, NULL, NULL);
        return 0;
    }

    // 设置错误处理跳转点
    if (setjmp(png_jmpbuf(png_ptr))) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        if (image) {
            ilDeleteImage(image);
        }
        return 0;
    }

    // 绑定文件 I/O，并告知已读取的签名字节数
    // png_init_io(png_ptr, (FILE*) file);
    png_set_read_fn(png_ptr, file, read_file_fn);
    png_set_sig_bytes(png_ptr, 8);

    // 读取文件头信息
    png_read_info(png_ptr, info_ptr);

    ILuint width       = (ILuint) png_get_image_width(png_ptr, info_ptr);
    ILuint height      = (ILuint) png_get_image_height(png_ptr, info_ptr);
    png_byte colorType = png_get_color_type(png_ptr, info_ptr);
    png_byte bitDepth  = png_get_bit_depth(png_ptr, info_ptr);
    png_byte channels  = png_get_channels(png_ptr, info_ptr);

    printf("png> load image: %d x %d, %d bits, color: %s, channels: %d\n", width, height, (int) bitDepth, color_type_to_string(colorType), (int) channels);

    /*
    if (bit_depth == 16)
        png_set_strip_16(png_ptr);               // 16 位 -> 8 位
    if (color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_palette_to_rgb(png_ptr);         // 调色板 -> RGB

    if (png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS))
        png_set_tRNS_to_alpha(png_ptr);          // tRNS -> alpha 通道
    if (color_type == PNG_COLOR_TYPE_RGB ||
        color_type == PNG_COLOR_TYPE_GRAY ||
        color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_filler(png_ptr, 0xFF, PNG_FILLER_AFTER); // 补 alpha=255
    if (color_type == PNG_COLOR_TYPE_GRAY ||
        color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
        png_set_gray_to_rgb(png_ptr); // 灰度 -> RGB
    */

    if (colorType == PNG_COLOR_TYPE_GRAY && bitDepth < 8) {
        png_set_expand_gray_1_2_4_to_8(png_ptr); // 低位深灰度 -> 8 位
        bitDepth = 8;
    }

    png_read_update_info(png_ptr, info_ptr);

    ILformat format;
    switch (colorType) {
    case PNG_COLOR_TYPE_GRAY: // 灰度 [1, 2, 4, 8, 16] bits
        switch (bitDepth) {
        // case 1: case 2: case 4: break;
        case 8:
            format = IL_FORMAT_LUMINANCE8;
            break;
        case 16:
            format = IL_FORMAT_LUMINANCE16;
            break;
        default:
            ilSetError(IL_ERROR_COLOR_FORMAT);
            png_error(png_ptr, "format error.");
            break;
        }
        break;
    case PNG_COLOR_TYPE_PALETTE: // 调色板 [1, 2, 4, 8] bits
        switch (bitDepth) {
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
        default:
            ilSetError(IL_ERROR_COLOR_FORMAT);
            png_error(png_ptr, "format error.");
            break;
        }
        break;
    case PNG_COLOR_TYPE_RGB:
        format = IL_FORMAT_RGB;
        break;
    case PNG_COLOR_TYPE_RGBA:
        format = IL_FORMAT_RGBA;
        break;
    case PNG_COLOR_TYPE_GRAY_ALPHA:
        format = IL_FORMAT_LUMINANCE_ALPHA;
        break;
    default:
        ilSetError(IL_ERROR_COLOR_FORMAT);
        png_error(png_ptr, "format error.");
        break;
    }

    // 创建图像
    image          = ilCreateImage(width, height, format, 1, IL_IMAGE_MODE_LAYERD);
    ILuint texture = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);

    ilSetImageParameter(image, IL_IMAGE_ORIGIN, IL_ORIGIN_UPPER_LEFT);
    ilSetLayerParameter(image, 0, IL_LAYER_TEXTURE, texture);

    // 获取行字节数
    // int row_bytes = png_get_rowbytes(png_ptr, info_ptr);

    // 逐行读取图像
    ILubyte* pLine = ilGetTextureData(texture, 0, 0);
    ILuint stride  = ilGetTextureLevelParameter(texture, 0, IL_TEXTURE_STRIDE);
    for (ILuint y = 0; y < height; ++y) {
        png_read_row(png_ptr, pLine, NULL);
        pLine += stride;
    }

    // 读取 RGB 调色板
    if (colorType == PNG_COLOR_TYPE_PALETTE) {
        ILpalette_type paletteType   = IL_PALETTE_RGB32;
        ILubyte paletteData[256 * 4] = { 0 };

        png_colorp rgbData;
        int paletteCount;
        if (png_get_PLTE(png_ptr, info_ptr, &rgbData, &paletteCount) & PNG_INFO_PLTE) {
            ILubyte* dest = paletteData;
            for (int i = 0; i < paletteCount; ++i) {
                memcpy(dest, rgbData, 3);
                dest += 4;
                ++rgbData;
            }
        }

        // 读取 Alpha 调色板
        if (png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS)) {
            png_bytep alphaData;
            png_get_tRNS(png_ptr, info_ptr, &alphaData, &paletteCount, NULL);
            ILubyte* dest = paletteData;
            for (int i = 0; i < paletteCount; ++i) {
                dest[3] = alphaData[i];
                dest += 4;
            }
            paletteType = IL_PALETTE_RGBA32;
        }

        ilSetTexturePalette(texture, paletteType, paletteCount, paletteData);
    }

    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);

    return image;
}

ILenum ilSavePng(ILhandle file, const ILImage* image)
{
}


#ifdef __cplusplus
}
#endif
