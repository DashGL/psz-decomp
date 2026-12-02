// FUN_02045bb4 - readable. matched: src/arm9/FUN_02045bb4.c
// Returns 1 if slot is valid and its dual-hand weapon pool buffer is allocated.

#include <psz_effect.h>

extern void *g_WeaponPoolBases[];

int WeaponModelPool_IsSlotReady(int slot) {
    if (ItemSlot_IsValid(slot) && g_WeaponPoolBases[slot])
        return 1;
    return 0;
}
