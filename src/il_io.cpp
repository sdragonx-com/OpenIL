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

uint16_t be_conv16(uint16_t n)
{
    return n;
}

uint32_t be_conv32(uint32_t n)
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
    ILContext* context = ilContext();
    if (context->stream.read) {
        return context->stream.read(handle, data, size, context->instance);
    }
    else {
        FILE* file = (FILE*) handle;
        return fread(data, 1, size, file);
    }
}

ILuint ilWriteFile(ILhandle handle, const ILubyte* data, ILuint size)
{
    ILContext* context = ilContext();
    if (context->stream.write) {
        return context->stream.write(handle, data, size, context->instance);
    }
    else {
        FILE* file = (FILE*) handle;
        return fwrite(data, 1, size, file);
    }
}

ILuint ilSeekFile(ILhandle handle, ILuint pos, ILseek where)
{
    ILContext* context = ilContext();
    if (context->stream.seek) {
        return context->stream.seek(handle, pos, where, context->instance);
    }
    else {
        FILE* file = (FILE*) handle;
        return fseek(file, pos, where);
    }
}

ILuint ilTellFile(ILhandle handle)
{
    ILContext* context = ilContext();
    if (context->stream.tell) {
        return context->stream.tell(handle, context->instance);
    }
    else {
        FILE* file = (FILE*) handle;
        return ftell(file);
    }
}

ILboolean ilIsEof(ILhandle handle)
{
    ILContext* context = ilContext();
    if (context->stream.eof) {
        return context->stream.eof(handle, context->instance);
    }
    else {
        FILE* file = (FILE*) handle;
        return feof(file);
    }
}



#ifdef __cplusplus
}
#endif
