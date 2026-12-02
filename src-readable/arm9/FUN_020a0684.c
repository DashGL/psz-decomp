// FUN_020a0684 - readable. matched: src/arm9/FUN_020a0684.c
/* Query either the primary (mode 0) or secondary (mode 2) embedded child trigger. */
#include <psz_hud_sys.h>

int StageDualTrigger_CheckState(StageDualTriggerObj *dual_obj, int mode)
{
    switch (mode) {
    case 0:
        if (StageChildTrigger_IsActive(&dual_obj->trigger_a))
            return 1;
        break;
    case 2:
        if (StageChildTrigger_IsActive(&dual_obj->trigger_b))
            return 1;
        break;
    }
    return 0;
}
