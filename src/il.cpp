#include "il_core.h"
#include "il_buffer.h"
#include "il_io.h"
#include "il_image_format.h"

#ifdef __cplusplus
extern "C"
{
#endif

static ILContext m_context;

//------------------------------------------------------------------------------

// 返回上下文环境
ILContext* ilContext()
{
    return &m_context;
}

// 获取当前文件流函数
ILiostream* ilGetIO()
{
    return &m_context.stream;
}

// 初始化库
IL_API ILenum IL_APIENTRY ilInit()
{
    memset(&m_context, 0, sizeof(m_context));

    m_context.error            = 0;
    m_context.addressAlignment = 16;
    m_context.rowAlignment     = 4;

    m_context.jpegQuality = 80; // jpeg 压缩品质

    // 注册图像编码格式
    ilRegisterEncoding(IL_IMAGE_BMP, ilCheckBmp, ilLoadBmp, ilSaveBmp);
    ilRegisterEncoding(IL_IMAGE_PNG, ilCheckJpeg, ilLoadJpeg, ilSaveJpeg);
    ilRegisterEncoding(IL_IMAGE_PNG, ilCheckPng, ilLoadPng, ilSavePng);

    ilRegisterEncoding(IL_IMAGE_GIF, ilCheckGif, ilLoadGif, ilSaveGif);


    return IL_OK;
}

// 关闭
IL_API void IL_APIENTRY ilShutdown()
{
    memset(&m_context.stream, 0, sizeof(m_context.stream));
    m_context.instance = NULL;
}

IL_API void IL_APIENTRY ilSetInput(ILiostream* stream, void* instance)
{
    m_context.stream   = *stream;
    m_context.instance = instance;
}


// 获取最后错误信息
IL_API ILenum IL_APIENTRY ilGetError()
{
    return m_context.error;
}

const char* ilGetString(ILenum e)
{
    switch (e) {
    case IL_ERROR_OUT_OF_MEMORY:  // 内存不足
        return "out of memory";
    case IL_ERROR_INVALID_OBJECT: // 无效的对象
        return "invalid object";
    case IL_ERROR_INVALID_ENUM:   // 无效的枚举
        return "invalid enumerate";
    case IL_ERROR_INVALID_PARAM:  // 无效的参数
        return "invalid param";

    case IL_ERROR_COLOR_FORMAT: // 颜色格式错误
        return "color format";
    case IL_ERROR_IMAGE_FORMAT: // 图片格式错误
        return "image format";

    case IL_ERROR_IMAGE_ENCODER: // 编码器错误。图片的编码库错误。
        return "encoder error";
    case IL_ERROR_IMAGE_DECODER: // 解码器错误。图片的解码库错误。
        return "decoder error";

    case IL_ERROR_FILE_OPEN:   // 文件打开错误
        return "file open failed";
    case IL_ERROR_FILE_CREATE: // 文件创建错误
        return "";
    }
    return "none";
}

// 设置最后错误信息
void ilSetErrorImpl(ILerror error, const char* file, size_t line)
{
    m_context.error = error;

    #if defined(_DEBUG) || !defined(NDEBUG)
    printf("error: %s. [%s(%u)]\n", ilGetString(error), file, line);
    #endif
}

IL_API ILint IL_APIENTRY ilGetInteger(ILenum mode)
{
    switch (mode) {
    case IL_VERSION:
        return 100;
    case IL_ADDRESS_ALIGNMENT:
        return m_context.addressAlignment;
    case IL_ROW_ALIGNMENT:
        return m_context.rowAlignment;

    case IL_JPG_QUALITY:
        return m_context.jpegQuality;

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
    return 0;
}

IL_API void IL_APIENTRY ilSetInteger(ILenum mode, ILint value)
{
    switch (mode) {
    case IL_ADDRESS_ALIGNMENT:
        m_context.addressAlignment = value;
        break;
    case IL_ROW_ALIGNMENT:
        m_context.rowAlignment = value;
        break;

    case IL_JPG_QUALITY:
        m_context.jpegQuality = value;

    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_ENUM);
}

IL_API void IL_APIENTRY ilGetIntegerv(ILenum mode, ILint* param)
{
    ilSetError(IL_ERROR_INVALID_ENUM);
}

IL_API void IL_APIENTRY ilSetIntegerv(ILenum mode, ILint* param)
{
    switch (mode) {
    default:
        break;
    }
    ilSetError(IL_ERROR_INVALID_ENUM);
}

// 注册文件格式
ILuint ilRegisterEncoding(ILimage_encoding type, PFN_CheckImage pfnCheck, PFN_LoadImage pfnLoad, PFN_SaveImage pfnSave)
{
    ILuint id = 0;
    for (ILuint i = 1; i < IL_MAX_IMAGE_ENCODING; ++i) {
        if (m_context.encodings[i].type == IL_IMAGE_UNKNOWN) {
            id = i;
            break;
        }
    }

    if (id == 0) {
        return 0;
    }

    ILEncodingFunctions* encoding = &m_context.encodings[id];
    encoding->type                = type;
    encoding->check               = pfnCheck;
    encoding->load                = pfnLoad;
    encoding->save                = pfnSave;

    return id;
}

IL_API ILuint IL_APIENTRY ilLoad(ILconst_string filename, ILformat format)
{
    // const char* ext = strrchr(filename, '.');

    ILhandle file = ilOpenFile(filename, IL_IO_READ);
    if (!file) {
        fprintf(stderr, "load file failed: %s\n", filename);
        return 0;
    }

    ILuint id = 0;

    for (size_t i = 1; i < IL_MAX_IMAGE_ENCODING; ++i) {
        ILEncodingFunctions* encoding = &m_context.encodings[i];
        if (encoding->type == IL_IMAGE_UNKNOWN) {
            break;
        }

        if (encoding->check(file)) {
            id = encoding->load(file);
            break;
        }
    }

    if (id == 0) {
        fprintf(stderr, "load file failed: %s\n", filename);
    }

    ilCloseFile(file);

    return id;
}

IL_API ILboolean IL_APIENTRY ilSave(ILuint image, ILconst_string filename, ILenum Type)
{
}

#ifdef __cplusplus
}
#endif
