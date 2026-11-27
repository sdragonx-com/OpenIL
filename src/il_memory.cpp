#include "il_core.h"

#include <memory.h>
#include <string>

#ifdef __cplusplus
extern "C"
{
#endif

// allocate memory space.
void* ilAlloc(ILsizei size)
{
    return malloc(size);
}


// free up memory space.
void ilFree(void* ptr)
{
    free(ptr);
}


#ifdef __cplusplus
}
#endif
