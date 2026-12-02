// FUN_020a92d4 - readable. matched: src/arm9/FUN_020a92d4.c
/* Dispatch one of six player condition predicates (IDs 0..5) and return its boolean outcome. */
#include <psz_hud_sys.h>

int PlayerCond_Evaluate(void *cond_ctx, u32 cond_id)
{
    int outcome = 0;

    switch (cond_id) {
    case 0:
        outcome = PlayerCond_CheckAlive(cond_ctx);
        break;
    case 1:
        outcome = PlayerCond_CheckAreaOpen(cond_ctx);
        break;
    case 2:
        outcome = PlayerCond_CheckMeterFull(cond_ctx);
        break;
    case 3:
        outcome = PlayerCond_CheckCase3(cond_ctx);
        break;
    case 4:
        outcome = PlayerCond_CheckEquipMatch(cond_ctx);
        break;
    case 5:
        outcome = PlayerCond_CheckCase5(cond_ctx);
        break;
    }
    return outcome;
}
