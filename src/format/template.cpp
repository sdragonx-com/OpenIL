#include "../il_core.h"
#include "../il_image.h"

#ifdef __cplusplus
extern "C"
{
#endif

ILboolean ilCheckPng(ILhandle file)
{
    ILubyte data[2];
    ilSeekFile(file, 0, IL_SEEK_SET);
    ilReadFile(file, data, sizeof(data));

    return data[0] == 'B' && data[1] == 'M';
}

ILuint ilLoadPng(ILhandle file)
{
    // 创建图像
    ILuint image = ilCreateImage(bmInfo.biWidth, bmInfo.biHeight, 1, format);

}

ILenum ilSavePng(ILhandle file, const ILImage* image)
{
}


#ifdef __cplusplus
}
#endif
