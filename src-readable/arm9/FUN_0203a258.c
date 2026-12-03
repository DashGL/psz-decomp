// FUN_0203a258 - readable. matched: src/arm9/FUN_0203a258.c
/* Update player status ailments and buffs, sync status packets over the network, and refresh status FX/tint. */
#define FB_SELF_0203A258
#define FB_USE_INLINE_BLOCK_PRAGMAS
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerObj_UpdateStatusEffects(FbStatusPlayer *player)
{
    FbTransform43 node_xform;
    FbMat33U32 node_mat;
    FbVec3U32 fx_pos_a, fx_pos_b;
    s8 net_packet[8];
    int active_status, prev_status, idx, buff_a, buff_b, old_buff_a, old_buff_b;

    if (player->IsMode(1) || player->IsMode(3))
        FbBuffMgr_Tick(FB_STATUS_BUFF_MGR(player));

    active_status = player->GetActiveStatus();
    prev_status = -1;
    for (idx = 0; idx < 6; idx++) {
        if (player->HasFlagBit(FB_STATUS_BIT_ARR_VOL(idx))) {
            prev_status = idx;
            break;
        }
    }

    buff_a = FbBuffMgr_GetLevel(FB_STATUS_BUFF_MGR(player), 0);
    buff_b = FbBuffMgr_GetLevel(FB_STATUS_BUFF_MGR(player), 1);
    old_buff_a = FB_STATUS_PREV_A_S8(player);
    old_buff_b = FB_STATUS_PREV_B_S8(player);

    if (player->IsMode(1) && FbNetSession_IsActive(g_FbNetSessionPtr) &&
        (active_status != prev_status || buff_a != old_buff_a || buff_b != old_buff_b)) {
        net_packet[0] = 1;
        net_packet[1] = 0;
        net_packet[2] = 0;
        net_packet[3] = 0;
        net_packet[2] = 2;
        net_packet[3] = 27;
        net_packet[0] = 2;
        net_packet[4] = -1;
        for (idx = 0; idx < 2; idx++)
            net_packet[5 + idx] = 0;
        net_packet[7] = 0;
        net_packet[4] = FB_S8(active_status);
        net_packet[5] = FB_S8(buff_a);
        net_packet[6] = FB_S8(buff_b);
        FbNet_SendPacket(net_packet);
    }

    if (FB_IS_LOCAL_U32(FB_STATUS_ENTITY_ID(player))) {
        if (FB_STATUS_MODEL(player) && fb_model_is_visible(FB_STATUS_MODEL(player))) {
            int was_frozen = FB_SELECT_BOOL(prev_status == 1);
            int is_frozen = FB_SELECT_BOOL(active_status == 1);

            if ((!was_frozen && is_frozen) || (was_frozen && !is_frozen) || (is_frozen && !FB_STATUS_FX_A(player))) {
                if (is_frozen) {
                    FbPlayer_ClearStatusFx(player);
                    FB_STATUS_FX_A(player) = FbPlayer_SpawnStatusFx(player, 63, 0);
                    if (FB_STATUS_FX_A(player)) {
                        FB_STATUS_FX_A(player)->lifetime_fx = 0x00bb8000u;
                        FB_FX_SET_CB_VOID(FB_STATUS_FX_A(player), g_FbStatusFxCallback, player, 0);
                    }
                } else
                    FbPlayer_ClearStatusFx(player);
            } else if (active_status != -1 && active_status != 1 && FbWorld_HasStatusFx(FB_STATUS_SLOT(player))) {
                FbPlayer_ClearStatusFx(player);
                {
                    u32 fx_id = FB_STATUS_FX_ID_VOL(active_status);

                    FB_STATUS_FX_A(player) = FbPlayer_SpawnStatusFx(player, fx_id, 0);
                }
                if (FB_STATUS_FX_A(player))
                    FB_FX_SET_CB_VOID(FB_STATUS_FX_A(player), g_FbStatusFxCallback, player, 0);
            }
            if (FbModel_GetNodeTransform(FB_STATUS_MODEL(player), 2, &node_xform, &node_mat)) {
                if (FB_STATUS_FX_A(player)) {
                    FB_SET_POS_VEC(&fx_pos_a, node_xform.w[9], node_xform.w[10], node_xform.w[11]);
                    FB_STATUS_FX_A(player)->pos = fx_pos_a;
                }
                if (FB_STATUS_FX_B(player)) {
                    FB_SET_POS_VEC(&fx_pos_b, node_xform.w[9], node_xform.w[10], node_xform.w[11]);
                    FB_STATUS_FX_B(player)->pos = fx_pos_b;
                }
            }
        }
        if (active_status == 1)
            FB_STATUS_SCALE_X(player) = 0;
        else if (active_status == 5)
            FB_STATUS_SCALE_X_S32(player) = FB_STATUS_SCALE_Y_S32(player) / 2;
        else
            FB_STATUS_SCALE_X(player) = FB_STATUS_SCALE_Y(player);
        if (FB_STATUS_MODEL(player))
            FbModel_SetScale(FB_STATUS_MODEL(player), 0, FB_STATUS_SCALE_X(player));
        if (active_status == 2)
            player->OnPoisonStatus();
        {
            u16 tint_angle = FB_STATUS_BASE_TINT(player);

            if (active_status != -1)
                tint_angle = g_FbStatusTintAngles[active_status];
            FbPlayer_SetTintAngle(player, tint_angle);
        }
    }

    if (prev_status != -1) {
        int flag_bit = FB_STATUS_BIT_VOL(prev_status);
        u32 cur_flags = FB_STATUS_FLAGS_VOL(player);

        FB_STATUS_FLAGS(player) = ~(1u << flag_bit) & cur_flags;
    }
    if (active_status != -1) {
        int flag_bit = FB_STATUS_BIT_VOL(active_status);
        u32 cur_flags = FB_STATUS_FLAGS_VOL(player);

        FB_STATUS_FLAGS(player) = cur_flags | (1u << flag_bit);
    }
    FB_STATUS_PREV_A_U8(player) = FB_U8(buff_a);
    FB_STATUS_PREV_B_U8(player) = FB_U8(buff_b);
}

#ifdef __cplusplus
}
#endif
