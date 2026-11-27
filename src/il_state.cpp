#include "il_core.h"

static ILenum _m_error = IL_OK;         // 最后错误信息

static ILuint _m_addressAlignment = 16; // 地址对齐
static ILuint _m_rowAlignment     = 4;  // 行对齐


#ifdef __cplusplus
extern "C"
{
#endif

// 获取最后错误信息
IL_API ILenum IL_APIENTRY ilGetError()
{
    return _m_error;
}

// 设置最后错误信息
void ilSetError(ILenum error)
{
    _m_error = error;
}

IL_API ILint IL_APIENTRY ilGetInteger(ILenum mode)
{
    switch (mode) {
    case IL_ADDRESS_ALIGNMENT:
        return _m_addressAlignment;
    case IL_ROW_ALIGNMENT:
        return _m_rowAlignment;
    default:
        break;
    }

    ilSetError(IL_ERROR_INVALID_PARAM);
    return 0;
}

IL_API void IL_APIENTRY ilGetIntegerv(ILenum mode, ILint* param)
{

    ilSetError(IL_ERROR_INVALID_PARAM);
}

#ifdef __cplusplus
}
#endif
