// FUN_0204e01c - readable. matched: src/arm9/FUN_0204e01c.c
/* Encode a Shifta/Deband/Jellen/Zalure buff packet and transmit it if the caster is a party actor. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void BattleStatus_SendBuffPacketV5(s32 caster_id, u32 target_id, u32 buff_type, s32 raw_val, s32 dur_override)
{
    if (BattleStatus_IsPlayerKindV5(caster_id) || BattleStatus_IsNpcKindV5(caster_id)) {
        u32 mag_val = (raw_val < 0) ? STAGE_V5_U32(-raw_val) : STAGE_V5_U32(raw_val);
        u32 auto_dur = (mag_val * 10 + 1800) << FX32_SHIFT;
        bool is_valid = true;
        BattleBuffNetMsgCppV5 msg;
        s32 tier_level;

        NetPkt_SetTypeV5(&msg, 2, 14, 16);
        if (buff_type <= 1)
            msg.buff_type = STAGE_V5_U8(buff_type);
        else
            is_valid = false;
        if (raw_val > 0)
            tier_level = (raw_val - 1) / 5 + 1;
        else
            tier_level = (raw_val + 1) / 5 - 1;
        msg.buff_level = STAGE_V5_U8(tier_level);
        if (dur_override < 0)
            msg.duration = auto_dur;
        else
            msg.duration = STAGE_V5_U32(dur_override);
        if (is_valid) {
            msg.target_id = STAGE_V5_S32(target_id);
            NetPkt_SendV5(&msg);
        }
    }
}

#ifdef __cplusplus
}
#endif
