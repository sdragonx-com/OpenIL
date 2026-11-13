#include "il_core.h"
#include "il_buffer.h"

#include "il_format.h"

#ifdef __cplusplus
extern "C"
{
#endif



//------------------------------------------------------------------------------

IL_API ILuint IL_APIENTRY ilLoad(ILconst_string filename, ILformat format)
{
    // const char* ext = strrchr(filename, '.');

    ILhandle file = ilOpenFile(filename, IL_IO_READ);
    if (!file) {
        fprintf(stderr, "load file failed: %s\n", filename);
        return 0;
    }

    ILuint id = 0;

    if (ilCheckBmp(file)) {
        id = ilLoadBmp(file);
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
