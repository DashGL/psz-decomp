// FUN_020ba50c - readable. matched: src/arm9/FUN_020ba50c.c
/* Return the byte size recorded by the most recent FileLoader operation. */
#include <psz_engine.h>

s32 FileLoader_GetLastSize(void)
{
    return g_FileLoaderLastSize;
}
