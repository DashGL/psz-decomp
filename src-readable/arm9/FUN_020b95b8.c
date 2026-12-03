// FUN_020b95b8 - readable. matched: src/arm9/FUN_020b95b8.c
/* Populate a reduced actor defense parameter block (elemental resists, evasion, max HP, kind-2 flag, and status masks). */
#include "psz_arm9_final_d.h"

extern "C" void FdCombat_BuildDefenseLite(FdBattleActor *actor, FdDefenseParam *out, int unused_arg)
{
    FdEquipItem accessory;
    int elem_idx;

    if (actor->get_accessory(&accessory) == 1) {
        for (elem_idx = 0; elem_idx < 5; elem_idx++)
            out->elem_resist[elem_idx] = FdStat_CalcUnitResist(actor->stat_sub, &accessory, elem_idx);
    } else {
        for (elem_idx = 0; elem_idx < 5; elem_idx++)
            out->elem_resist[elem_idx] = 0;
    }
    out->evade_base = FdStat_GetEvadeBase(actor->stat_sub);
    out->evade_bonus = FdStat_GetEvadeBonus(actor->stat_sub);
    out->evade_extra = FdStat_GetEvadeExtra(actor->stat_sub);
    out->max_hp = actor->max_hp;
    if (actor->actor_kind == 2)
        out->def_flags |= 1;
    {
        void *status_ptr = &actor->status_mgr;
        out->status_a = FdStatus_GetMask(status_ptr);
        out->status_b = FdStatus_GetMask(status_ptr);
    }
}
