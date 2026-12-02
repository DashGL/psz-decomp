// FUN_020464b0 - readable. matched: src/arm9/FUN_020464b0.c
/* Return the current reference count of the global weapon archive. */
#include <psz_core.h>

#define g_WeaponArchive G_02108D6C
extern WeaponArchiveHandle G_02108D6C;

int WeaponArchive_GetRefCount(void)
{
    return g_WeaponArchive.ref_count;
}
