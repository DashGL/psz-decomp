// FUN_020be450 - readable. matched: src/arm9/FUN_020be450.c
/* Return the global 2D collision handle table singleton pointer. */
#include <psz_engine_ext.h>

void *ColTable_GetInstance(void)
{
    return g_ColTableInstance;
}
