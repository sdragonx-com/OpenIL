#include "il_core.h"
#include "il_buffer.h"
#include "il_io.h"
#include "il_format.h"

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

    // 注册图像编码格式
    ilRegisterEncoding(IL_IMAGE_BMP, ilCheckBmp, ilLoadBmp, ilSaveBmp);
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

// 注册文件格式
ILuint ilRegisterEncoding(ILimage_type type, PFN_CheckImage pfnCheck, PFN_LoadImage pfnLoad, PFN_SaveImage pfnSave)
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

    ILimage_encoding* encoding = &m_context.encodings[id];
    encoding->type             = type;
    encoding->check            = pfnCheck;
    encoding->load             = pfnLoad;
    encoding->save             = pfnSave;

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
        ILimage_encoding* encoding = &m_context.encodings[i];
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
