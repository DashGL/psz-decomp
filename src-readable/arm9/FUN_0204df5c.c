// FUN_0204df5c - readable. matched: src/arm9/FUN_0204df5c.c
/* Dispatch a battle support/debuff effect code to the corresponding heal, revive, or buff handler. */
#include <psz_stage_v5.h>

void BattleStatus_DispatchEffectV5(s32 source_id, s32 target_id, s32 effect_kind, s32 amount)
{
    switch (effect_kind) {
    case 11:
        BattleStatus_ApplyHealSingleV5(source_id, source_id, amount);
        break;
    case 12:
        BattleStatus_ApplyHealAreaV5(source_id, amount);
        break;
    case 13:
        FX_V5_CALL_REVIVE_3ARG(source_id, source_id, amount);
        break;
    case 14:
        BattleStatus_ApplyReviveAreaV5(source_id, amount);
        break;
    case 15:
        BattleStatus_SendBuffPacketV5(source_id, source_id, 0, amount, STAGE_V5_HANDLE_NONE);
        break;
    case 16:
        BattleStatus_ApplyAreaBuffV5(source_id, 0, amount, 0);
        break;
    case 17:
        BattleStatus_SendBuffPacketV5(source_id, source_id, 1, amount, STAGE_V5_HANDLE_NONE);
        break;
    case 18:
        BattleStatus_ApplyAreaBuffV5(source_id, 1, amount, 0);
        break;
    case 19:
        BattleStatus_SendBuffPacketV5(source_id, target_id, 0, FX_V5_NEG_U32(amount), STAGE_V5_HANDLE_NONE);
        break;
    case 20:
        BattleStatus_ApplyAreaBuffV5(source_id, 0, FX_V5_NEG_U32(amount), 0);
        break;
    case 21:
        BattleStatus_SendBuffPacketV5(source_id, target_id, 1, FX_V5_NEG_U32(amount), STAGE_V5_HANDLE_NONE);
        break;
    case 22:
        BattleStatus_ApplyAreaBuffV5(source_id, 1, FX_V5_NEG_U32(amount), 0);
        break;
    }
}
