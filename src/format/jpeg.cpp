#include "../il_core.h"
#include "../il_image.h"

#include <stdlib.h>
#include <setjmp.h>
#include <jpeg/jpeglib.h>

#ifdef __cplusplus
extern "C"
{
#endif

// 自定义错误处理，防止 libjpeg 默认 error_exit 直接终止进程
struct my_error_mgr
{
    struct jpeg_error_mgr pub;
    jmp_buf setjmp_buffer;
};

static void my_error_exit(j_common_ptr cinfo)
{
    struct my_error_mgr* myerr = (struct my_error_mgr*) cinfo->err;
    // (*cinfo->err->output_message)(cinfo);
    char msg[JMSG_LENGTH_MAX] = { 0 };
    (*cinfo->err->format_message)(cinfo, msg);
    printf("jpeg> error: %s\n", msg);

    longjmp(myerr->setjmp_buffer, 1);
}

// 辅助函数：将颜色空间枚举转为可读字符串
const char* get_color_space_name(J_COLOR_SPACE cs)
{
    switch (cs) {
    case JCS_UNKNOWN: return "UNKNOWN";
    case JCS_GRAYSCALE: return "GRAYSCALE";
    case JCS_RGB: return "RGB";
    case JCS_YCbCr: return "YCbCr";
    case JCS_CMYK: return "CMYK";
    case JCS_YCCK: return "YCCK";
    default: return "OTHER";
    }
}

static inline void CMYK_TO_RGB(ILubyte* dest_ptr, ILubyte c, ILubyte m, ILubyte y, ILubyte k)
{
    dest_ptr[0] = (ILubyte) ((255 - c) * (255 - k) / 255);
    dest_ptr[1] = (ILubyte) ((255 - m) * (255 - k) / 255);
    dest_ptr[2] = (ILubyte) ((255 - y) * (255 - k) / 255);
}

// 输出 cinfo 信息
static void print_info(struct jpeg_decompress_struct* cinfo)
{
    printf("JPEG infomation:\n");

    // 基本信息 (文件头解析出的信息)
    printf("[input]\n");
    printf("  size: %u x %u\n", cinfo->image_width, cinfo->image_height);
    printf("  components: %d\n", cinfo->num_components);
    printf("  color space: %s\n", get_color_space_name(cinfo->jpeg_color_space));
    printf("  data precision : %d bits\n", cinfo->data_precision);

    // 输出配置 (解码时使用的配置)
    printf("[output]\n");
    printf("  size: %u x %u\n", cinfo->output_width, cinfo->output_height);
    printf("  components: %d\n", cinfo->output_components);
    printf("  color space: %s\n", get_color_space_name(cinfo->out_color_space));

    // 解码进度
    printf("[progress]\n");
    printf("  output scanline : %u / %u\n", cinfo->output_scanline, cinfo->output_height);

    // 性能与特性标志
    printf("[flags & features]\n");
    printf("  DCT Method : %d\n", cinfo->dct_method);
    printf("  Do Fancy Upsampling : %s\n", cinfo->do_fancy_upsampling ? "YES" : "NO");
    printf("  Do Block Smoothing : %s\n", cinfo->do_block_smoothing ? "YES" : "NO");
    printf("  Buffered Image : %s\n", cinfo->buffered_image ? "YES" : "NO");
    printf("  Progressive Mode : %s\n", cinfo->progressive_mode ? "YES" : "NO");
    printf("\n");
}

ILboolean ilCheckJpeg(ILhandle file)
{
    ILubyte data[4];
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, data, sizeof(data));
    ilSeekFile(file, 0, IL_SEEK_SET);

    return data[0] == 0xFF && data[1] == 0xD8 && data[2] == 0xFF && (data[3] == 0xE0 || data[3] == 0xE1);
}

ILuint ilLoadJpeg(ILhandle file)
{
    FILE* infile = (FILE*) file;

    struct jpeg_decompress_struct cinfo;
    struct my_error_mgr jerr;
    ILuint image     = 0;
    ILboolean isCmyk = IL_FALSE;

    memset(&cinfo, 0, sizeof(cinfo));

    cinfo.err           = jpeg_std_error(&jerr.pub);
    jerr.pub.error_exit = my_error_exit;
    if (setjmp(jerr.setjmp_buffer)) {
        jpeg_destroy_decompress(&cinfo);
        // fclose(infile);
        // free(image_data);
        return 0;
    }

    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);

    ILformat format;

    // 根据内部色彩空间调整输出
    // 如果是 CMYK/YCCK，强制以 CMYK 输出，然后手动转 RGB
    switch (cinfo.jpeg_color_space) {
    case JCS_GRAYSCALE: // 灰度
        format = IL_FORMAT_LUMINANCE8;
        break;
    case JCS_RGB:
    case JCS_YCbCr:
        cinfo.out_color_space = JCS_RGB;
        format                = IL_FORMAT_RGB;
        break;
    case JCS_CMYK:
    case JCS_YCCK:
        cinfo.out_color_space = JCS_CMYK;
        isCmyk                = IL_TRUE;
        format                = IL_FORMAT_RGB;
        break;
    default:
        my_error_exit((j_common_ptr) &cinfo);
        return 0;
    }

    // 开始解码
    jpeg_start_decompress(&cinfo);

    ILint width        = cinfo.output_width;
    ILint height       = cinfo.output_height;
    ILsizei row_stride = cinfo.output_width * cinfo.output_components;

    print_info(&cinfo);

    image          = ilCreateImage(width, height, format, 1, IL_IMAGE_MODE_LAYERD);
    ILuint texture = ilCreateTexture(IL_TEXTURE_2D, width, height, 1, format);

    ilSetImageParameter(image, IL_IMAGE_ORIGIN, IL_ORIGIN_UPPER_LEFT);
    ilSetLayerParameter(image, 0, IL_LAYER_TEXTURE, texture);

    ILsizei dstStride = ilGetTextureLevelParameter(texture, 0, IL_TEXTURE_STRIDE);
    ILubyte* data     = ilGetTextureData(texture, 0, 0);
    JDIMENSION dim;
    ILubyte c, m, y, k;

    if (cinfo.data_precision == 8) {
        JSAMPARRAY buffer8 = (*cinfo.mem->alloc_sarray)((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);
        const ILubyte* source_ptr;
        ILubyte* dest_ptr;

        while (cinfo.output_scanline < cinfo.output_height) {
            dest_ptr = data + dstStride * cinfo.output_scanline;

            dim = jpeg_read_scanlines(&cinfo, buffer8, 1); // ++cinfo.output_scanline
            if (dim == 0) {
                // 数据错误
                break;
            }

            source_ptr = buffer8[0];

            if (isCmyk) {
                if (cinfo.saw_Adobe_marker) { // Adobe 生成的 CMYK JPEG 通常是反相的 (0 代表 100% 墨水)
                    for (int x = 0; x < width; ++x) {
                        c = (ILubyte) (255 - source_ptr[0]);
                        m = (ILubyte) (255 - source_ptr[1]);
                        y = (ILubyte) (255 - source_ptr[2]);
                        k = (ILubyte) (255 - source_ptr[3]);
                        CMYK_TO_RGB(dest_ptr, c, m, y, k);
                        source_ptr += 4;
                        ++source_ptr;
                    }
                }
                else {
                    for (int x = 0; x < width; ++x) {
                        CMYK_TO_RGB(dest_ptr, source_ptr[0], source_ptr[1], source_ptr[2], source_ptr[3]);
                        source_ptr += 4;
                        dest_ptr += 3;
                    }
                }
            }
            else { // GRAYSCALE or RGB
                memcpy(dest_ptr, source_ptr, row_stride);
            }
        }
    }
    else if (cinfo.data_precision == 12) {
        J12SAMPARRAY buffer12 = (J12SAMPARRAY) (*cinfo.mem->alloc_sarray)((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);
        J12SAMPLE* source_ptr;
        ILubyte* dest_ptr;

        while (cinfo.output_scanline < cinfo.output_height) {
            dest_ptr = data + dstStride * cinfo.output_scanline;

            dim = jpeg12_read_scanlines(&cinfo, buffer12, 1);
            if (dim == 0) {
                // 数据错误
                break;
            }

            source_ptr = buffer12[0];

            if (isCmyk) {
                if (cinfo.saw_Adobe_marker) { // Adobe 生成的 CMYK JPEG 通常是反相的 (0 代表 100% 墨水)
                    for (int x = 0; x < width; ++x) {
                        c = (ILubyte) (255 - (source_ptr[0] >> 4));
                        m = (ILubyte) (255 - (source_ptr[1] >> 4));
                        y = (ILubyte) (255 - (source_ptr[2] >> 4));
                        k = (ILubyte) (255 - (source_ptr[3] >> 4));
                        CMYK_TO_RGB(dest_ptr, c, m, y, k);
                        source_ptr += 4;
                        ++source_ptr;
                    }
                }
                else {
                    for (int x = 0; x < width; ++x) {
                        c = (ILubyte) (source_ptr[0] >> 4);
                        m = (ILubyte) (source_ptr[1] >> 4);
                        y = (ILubyte) (source_ptr[2] >> 4);
                        k = (ILubyte) (source_ptr[3] >> 4);
                        CMYK_TO_RGB(dest_ptr, c, m, y, k);
                        source_ptr += 4;
                        dest_ptr += 3;
                    }
                }
            }
            else { // GRAYSCALE or RGB
                for (ILsizei x = 0; x < row_stride; x++) {
                    J12SAMPLE value = source_ptr[x];
                    dest_ptr[x]     = (ILubyte) (value >> 4);
                }
            }
        }
    }
    else if (cinfo.data_precision == 16) {
        J16SAMPARRAY buffer16 = (J16SAMPARRAY) (*cinfo.mem->alloc_sarray)((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);
        J16SAMPLE* source_ptr;
        ILubyte* dest_ptr;

        while (cinfo.output_scanline < cinfo.output_height) {
            dest_ptr = data + dstStride * cinfo.output_scanline;

            dim = jpeg16_read_scanlines(&cinfo, buffer16, 1);
            if (dim == 0) {
                // 数据错误
                break;
            }

            source_ptr = buffer16[0];

            if (isCmyk) {
                if (cinfo.saw_Adobe_marker) { // Adobe 生成的 CMYK JPEG 通常是反相的 (0 代表 100% 墨水)
                    for (int x = 0; x < width; ++x) {
                        c = (ILubyte) (255 - (source_ptr[0] >> 8));
                        m = (ILubyte) (255 - (source_ptr[1] >> 8));
                        y = (ILubyte) (255 - (source_ptr[2] >> 8));
                        k = (ILubyte) (255 - (source_ptr[3] >> 8));
                        CMYK_TO_RGB(dest_ptr, c, m, y, k);
                        source_ptr += 4;
                        ++source_ptr;
                    }
                }
                else {
                    for (int x = 0; x < width; ++x) {
                        c = (ILubyte) (source_ptr[0] >> 8);
                        m = (ILubyte) (source_ptr[1] >> 8);
                        y = (ILubyte) (source_ptr[2] >> 8);
                        k = (ILubyte) (source_ptr[3] >> 8);
                        CMYK_TO_RGB(dest_ptr, c, m, y, k);
                        source_ptr += 4;
                        dest_ptr += 3;
                    }
                }
            }
            else { // GRAYSCALE or RGB
                for (ILsizei x = 0; x < row_stride; x++) {
                    J12SAMPLE value = source_ptr[x];
                    dest_ptr[x]     = (ILubyte) (value >> 4);
                }
            }
        }
    }

    if (cinfo.output_scanline < cinfo.output_height) {
        jpeg_abort_decompress(&cinfo);
    }
    else {
        jpeg_finish_decompress(&cinfo);
    }

    jpeg_destroy_decompress(&cinfo);

    return image;
}

ILuint ilLoadJpegData(const ILubyte* data, ILsizei size)
{
    /*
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
    */
}

ILenum ilSaveJpeg(ILhandle file, const ILImage* image)
{
}


#ifdef __cplusplus
}
#endif
