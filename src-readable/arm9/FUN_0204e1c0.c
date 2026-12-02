// FUN_0204e1c0 - readable. matched: src/arm9/FUN_0204e1c0.c
/* Update an actor's attack/defense buff state and spawn the matching buff or debuff visual effect. */
#include <psz_stage_v5.h>

void BattleStatus_ApplyActorBuffV5(s32 actor_id, u32 buff_type, s32 buff_level, s32 duration)
{
    void *reg_entry = StageActorRegistry_FindV5(g_StageActorRegistryV5, actor_id);

    if (reg_entry) {
        StageActorV5 *actor = StageActor_AsStatusHostV5(reg_entry);
        if (actor) {
            u8 *status_comp = actor->status_comp;
            if (status_comp
                && buff_type <= 1
                && buff_level >= FX_V5_BUFF_MIN_LEVEL
                && buff_level <= FX_V5_BUFF_MAX_LEVEL
                && duration >= 0) {
                StatusBuffBlockV5 buff_blk;
                PlayerAtkEventV5 fx_ev;
                s32 kind_flag;

                StatusComp_ReadBuffsV5(status_comp, &buff_blk);
                buff_blk.entries[buff_type].level = buff_level;
                buff_blk.entries[buff_type].duration = duration;
                StatusComp_WriteBuffsV5(status_comp, &buff_blk);

                AtkEvent_InitV5(&fx_ev);
                fx_ev.pos = actor->pos;
                fx_ev.owner_id = actor_id;
                fx_ev.atk_type = FX_V5_ATK_TYPE_BUFF_UP;
                if (buff_level < 0) {
                    fx_ev.atk_type = FX_V5_ATK_TYPE_BUFF_DOWN;
                    buff_level = -buff_level;
                }
                kind_flag = 0;
                if (buff_type == 1)
                    kind_flag = 1;
                AtkEvent_SpawnV5(&fx_ev, buff_level, kind_flag);
            }
        }
    }
}
