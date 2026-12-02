// FUN_0204641c - readable. matched: src/arm9/FUN_0204641c.c
/* Acquire a ref-counted handle to the global weapon archive ("item/weapon.zarc"). */
#include <psz_core.h>

#define g_WeaponArchive     DAT_02108d6c
#define kWeaponArchivePath  DAT_020f8f78
extern WeaponArchiveHandle DAT_02108d6c;
extern const char DAT_020f8f78[];

void WeaponArchive_Acquire(void)
{
    if (!g_WeaponArchive.zarc) {
        void *zarc = psz_new(88);
        if (zarc)
            zarc = ZARC_Open(zarc, kWeaponArchivePath);
        g_WeaponArchive.zarc = zarc;
    }
    ++g_WeaponArchive.ref_count;
}
