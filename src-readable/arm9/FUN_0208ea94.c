// FUN_0208ea94 - readable. matched: src/arm9/FUN_0208ea94.c
/* Activate a stage warp portal, checking self and linked switch flags before broadcasting a sync packet. */
#include <psz_ui_v7.h>

void WarpPortalObj_Activate(WarpPortalObj *portal)
{
    if (StageSync_CanActivate(StageSync_GetInstance())) {
        s32 base_key;
        u8 update_mask;
        u8 linked_sub;

        FieldObj_BuildKey(&base_key, portal);
        update_mask = 0;
        linked_sub = 0;
        if (UIV7_FLAG_ZERO(*portal->state_flags & 1))
            update_mask |= 1;
        {
            WarpPortalConfig *cfg = portal->config;
            if (cfg->has_linked_flag == 1) {
                s32 resolved_id = WarpPortal_ResolveLinkedId(cfg->link_id);
                u8 linked_key[4];
                FieldKey_Copy(linked_key, &base_key);
                linked_key[3] = UIV7_TO_U8(resolved_id);
                if (UIV7_FLAG_ZERO(*StageFlagStore_GetEntry(g_StageFlagStore, linked_key) & 1)) {
                    update_mask |= 2;
                    linked_sub = UIV7_TO_U8(resolved_id);
                }
            }
        }
        if (update_mask) {
            u8 sync_pkt[0x10];
            s32 local_slot = PartyNet_GetLocalSlot(&g_PartyNetSession);
            WarpSyncPacket_Build(sync_pkt, &base_key, 0, portal->config->group_id, update_mask, linked_sub, local_slot);
            NetTransport_Send(sync_pkt);
        }
    } else
        Sound_PlaySe(0, 5, 0, 0, -1);
}
