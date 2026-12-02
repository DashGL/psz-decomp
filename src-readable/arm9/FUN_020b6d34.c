// FUN_020b6d34 - readable. matched: src/arm9/FUN_020b6d34.c
/* Dispatch an element index (0..4) to the 1-based resistance slot calculator. */
#include <psz_engine_v2.h>

s32 CharStat_GetElementResist(void *actor, void *equip_set, s32 elem_idx)
{
    switch (elem_idx) {
    case 0:
        return CharStat_CalcResistBySlot(actor, equip_set, 1);
    case 1:
        return CharStat_CalcResistBySlot(actor, equip_set, 2);
    case 2:
        return CharStat_CalcResistBySlot(actor, equip_set, 3);
    case 3:
        return CharStat_CalcResistBySlot(actor, equip_set, 4);
    case 4:
        return CharStat_CalcResistBySlot(actor, equip_set, 5);
    }
    return 0;
}
