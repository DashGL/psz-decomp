// FUN_0209926c - readable. matched: src/arm9/FUN_0209926c.c
/* Unpack an NPC action command pair, compute its cast/charge cooldown frames, and halt or face the target. */
#include <psz_ui_v7.h>

void NpcActionQueue_BeginAction(NpcActionQueue *queue, s32 mode, s32 packed_action)
{
    NpcActionPair act_pair;
    NpcActionPair raw_pair;
    s32 npc_lvl;
    s32 packed_u16 = UIV7_TO_U16(packed_action);

    raw_pair.kind = packed_u16;
    raw_pair.sub_id = packed_u16 >> 8;
    act_pair = raw_pair;
    queue->action_kind = UIV7_VOLATILE_S8(act_pair.kind);
    queue->action_sub_id = UIV7_VOLATILE_S8(act_pair.sub_id);
    queue->_pad06 = 0;
    queue->cooldown_frames = 0;
    npc_lvl = NpcDataStore_GetLevel(NpcDataStore_GetInstance(), queue->parent_ctx->npc_index);
    {
        s32 act_kind = act_pair.kind;
        if (act_kind == NPC_AI_RANGE_KIND_MELEE) {
            if (act_pair.sub_id == 4)
                queue->cooldown_frames = NPC_QUEUE_HEAVY_COOLDOWN;
        } else if (act_kind == NPC_AI_RANGE_KIND_TECH_A) {
            if (act_pair.sub_id % 2)
                queue->cooldown_frames = 10 * TechParam_GetRecord(act_pair.sub_id / 2, npc_lvl)[13];
        } else if (act_kind == NPC_AI_RANGE_KIND_TECH_B) {
            if (act_pair.sub_id % 2)
                queue->cooldown_frames = 10 * TechParam_GetRecord(act_pair.sub_id / 2 + 5, npc_lvl)[13];
        }
    }
    if (queue->cooldown_frames > 0) {
        VecFx32 snap_pos;
        NpcCmd_StopAction(queue->parent_ctx->cmd_handle);
        snap_pos = queue->parent_ctx->target_pos;
        NpcActionQueue_SnapTarget(queue, &snap_pos);
        NpcCmd_FacePosition(queue->parent_ctx->cmd_handle, &snap_pos);
    } else if (mode == 1) {
        NpcCmd_StopAction(queue->parent_ctx->cmd_handle);
        queue->cooldown_frames = NPC_QUEUE_SHORT_COOLDOWN;
    }
}
