// FUN_02051ca8 - readable. matched: src/arm9/FUN_02051ca8.c
/* Map a combat action kind ID to its callback mode index and invoke CombatMode_InvokeCallback. */
#include <psz_combat.h>

void CombatMode_SelectByKind(u32 kind_id)
{
    switch (kind_id) {
    case 1:  CombatMode_InvokeCallback(2);  break;
    case 0:  CombatMode_InvokeCallback(1);  break;
    case 3:  CombatMode_InvokeCallback(4);  break;
    case 9:  CombatMode_InvokeCallback(5);  break;
    case 7:  CombatMode_InvokeCallback(6);  break;
    case 12: CombatMode_InvokeCallback(7);  break;
    case 8:  CombatMode_InvokeCallback(8);  break;
    case 4:  CombatMode_InvokeCallback(12); break;
    case 5:  CombatMode_InvokeCallback(12); break;
    case 10: CombatMode_InvokeCallback(9);  break;
    case 11: CombatMode_InvokeCallback(9);  break;
    case 6:  CombatMode_InvokeCallback(9);  break;
    case 13: CombatMode_InvokeCallback(10); break;
    case 17: CombatMode_InvokeCallback(5);  break;
    case 15: CombatMode_InvokeCallback(13); break;
    default: CombatMode_InvokeCallback(0);  break;
    }
}
