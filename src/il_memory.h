/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_memory.h

 2026-09-14 22:52:06

*/
#ifndef IL_MEMORY_H_20260914225206
#define IL_MEMORY_H_20260914225206

#include <UniIL/il.h>

#ifdef __cplusplus
extern "C"
{
#endif

void* ilAlloc(ILsizei size); // allocate memory space.
void ilFree(void* ptr);     // free up memory space.

#ifdef __cplusplus
}
#endif

#endif // IL_MEMORY_H_20260914225206
