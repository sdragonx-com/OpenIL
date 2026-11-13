#include "il_core.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

uint16_t le_conv16(uint16_t n)
{
    return n;
}

uint32_t le_conv32(uint32_t n)
{
    return n;
}

ILhandle ilOpenFile(ILconst_string filename, ILenum access)
{
    FILE* fin = fopen(filename, access == IL_IO_READ ? "rb" : "wb");
    if (!fin) {
        return NULL;
    }

    return (ILhandle) fin;
}

void ilCloseFile(ILhandle handle)
{
    FILE* file = (FILE*) handle;
    fclose(file);
}

ILuint ilReadFile(ILhandle handle, ILubyte* data, ILuint size)
{
    FILE* file = (FILE*) handle;
    return fread(data, 1, size, file);
}

ILuint ilWriteFile(ILhandle handle, const ILubyte* data, ILuint size)
{
    FILE* file = (FILE*) handle;
    return fwrite(data, 1, size, file);
}

ILuint ilSeekFile(ILhandle handle, ILuint pos, ILenum where)
{
    FILE* file = (FILE*) handle;
    return fseek(file, pos, where);
}

#ifdef __cplusplus
}
#endif
