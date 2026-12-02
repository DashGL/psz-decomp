// FUN_020464c8 - readable. matched: src/arm9/FUN_020464c8.c
/* Clear the state word of the global weapon archive. */
#include <psz_core.h>

#define g_WeaponArchive G_02108D6C
extern WeaponArchiveHandle G_02108D6C;

void WeaponArchive_ClearState(void)
{
    g_WeaponArchive.state = 0;
}
