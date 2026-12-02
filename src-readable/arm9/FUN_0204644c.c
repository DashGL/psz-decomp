// FUN_0204644c - readable. matched: src/arm9/FUN_0204644c.c
/* Reset the global weapon archive handle, deleting any open item/weapon.zarc. */
#include <psz_core.h>

typedef struct ZarcObject {
    void (**vtable)(struct ZarcObject *);
} ZarcObject;

#define g_WeaponArchive DAT_02108d6c
extern WeaponArchiveHandle DAT_02108d6c;

void WeaponArchive_Reset(void)
{
    ZarcObject *zarc;

    g_WeaponArchive.ref_count = 0;
    zarc = g_WeaponArchive.zarc;
    if (zarc) {
        if (zarc)
            zarc->vtable[1](zarc);
        g_WeaponArchive.zarc = 0;
    }
    g_WeaponArchive.state = 0;
}
