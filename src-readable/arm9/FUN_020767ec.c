// FUN_020767ec - readable. matched: src/arm9/FUN_020767ec.c
/* Evaluate field gimmick trigger condition modes 0..4 against local flags and sub-conditions. */
#include <psz_gameplay_v5.h>

s32 FieldGimmick_TestCondition(FieldGimmickObj *gimmick, s32 cond_mode)
{
    switch (cond_mode) {
    case 0: {
        s32 flag_set = GP5_ENUM_BOOL(*gimmick->flag_ptr & GIMMICK_FLAG_TRIGGERED);
        if (flag_set)
            return 1;
        break;
    }
    case 1:
        if (FieldGimmick_TestSubCond(gimmick->cond_a))
            return 1;
        break;
    case 2:
        if (FieldGimmick_TestSubCond(gimmick->cond_b))
            return 1;
        break;
    case 3: {
        s32 alt_set = GP5_ENUM_BOOL(*gimmick->flag_ptr & GIMMICK_FLAG_ALT);
        s32 global_ready;

        if (alt_set)
            return 1;
        global_ready = GP5_SELECT_BOOL(g_GimmickGlobalStatePtr && *g_GimmickGlobalStatePtr == 3);
        if (global_ready)
            return 1;
        break;
    }
    case 4: {
        s32 alt_set = GP5_ENUM_BOOL(*gimmick->flag_ptr & GIMMICK_FLAG_ALT);
        if (alt_set)
            return 1;
        break;
    }
    default:
        return 0;
    }
    return 0;
}
