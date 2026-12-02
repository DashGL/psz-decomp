// FUN_020464bc - readable. matched: src/arm9/FUN_020464bc.c
/* Return the current state word of the global weapon archive. */
#include <psz_core.h>

#define g_WeaponArchive G_02108D6C
extern WeaponArchiveHandle G_02108D6C;

int WeaponArchive_GetState(void)
{
    return g_WeaponArchive.state;
}
