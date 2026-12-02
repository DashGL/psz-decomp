// FUN_0204e0d8 - readable. matched: src/arm9/FUN_0204e0d8.c
/* Broadcast a buff or debuff packet to all allied or hostile actors within the technique's radius. */
#include <psz_stage_v5.h>

void BattleStatus_ApplyAreaBuffV5(s32 caster_id, s32 buff_type, s32 raw_val, u32 radius)
{
    s32 tech_code = STAGE_V5_HANDLE_NONE;

    if (buff_type == 0)
        tech_code = (raw_val > 0) ? 7 : 9;
    else if (buff_type == 1)
        tech_code = (raw_val > 0) ? 8 : 10;
    if (tech_code == STAGE_V5_HANDLE_NONE)
        return;

    if (!radius) {
        u8 *raw_rec = TechParamDB_GetRecordV5(tech_code, raw_val);
        FX_V5_READ_TECH_RADIUS(raw_rec, radius);
    }

    {
        s32 first_id = 0;
        s32 last_id = 0;
        if ((ActorId_IsPlayerV5(caster_id) && raw_val > 0)
            || (ActorId_IsEnemyV5(caster_id) && raw_val < 0)) {
            first_id = FX_V5_AOE_PLAYER_FIRST;
            last_id = FX_V5_AOE_PLAYER_LAST;
        } else if ((ActorId_IsPlayerV5(caster_id) && raw_val < 0)
            || (ActorId_IsEnemyV5(caster_id) && raw_val > 0)) {
            first_id = FX_V5_AOE_ENEMY_FIRST;
            last_id = FX_V5_AOE_ENEMY_LAST;
        }

        if (first_id != last_id) {
            s32 target_id;
            for (target_id = first_id; target_id <= last_id; target_id++) {
                if (BattleStatus_IsInRadiusV5(caster_id, target_id, radius))
                    BattleStatus_SendBuffPacketV5(caster_id, target_id, buff_type, raw_val, STAGE_V5_HANDLE_NONE);
            }
        }
    }
}
