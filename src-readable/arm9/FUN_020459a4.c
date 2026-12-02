// FUN_020459a4 - readable. matched: src/arm9/FUN_020459a4.c
// Returns 1 if slot is valid and its item model pool buffer is allocated.

#include <psz_effect.h>

extern void *g_ItemPoolBases[];

int ItemModelPool_IsSlotReady(int slot) {
    if (ItemSlot_IsValid(slot) && g_ItemPoolBases[slot])
        return 1;
    return 0;
}
