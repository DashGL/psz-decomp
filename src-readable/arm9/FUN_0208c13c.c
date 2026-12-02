// FUN_0208c13c - readable. matched: src/arm9/FUN_0208c13c.c
/* Update a StagePortal's menu controller notification, model ID offset, and base close state. */
#include <psz_net.h>

#ifdef __cplusplus
extern "C" {
#endif

extern StagePortalTable g_StagePortalTable;

void StagePortal_Update(StagePortal *portal)
{
    s32 world_pos[3];
    s32 slot_idx = portal->portal_idx;
    StagePortalPair id_pair = g_StagePortalTable.pairs;
    s32 portal_id = 0;
    bool has_portal;

    if (slot_idx >= 0 && slot_idx < STAGE_PORTAL_COUNT) {
        portal_id = id_pair.ids[slot_idx];
        has_portal = true;
    } else
        has_portal = false;
    if (has_portal) {
        if (NET_FLAG_ENUM(*portal->state_ptr, STAGE_FLAG_ACTIVE))
            PortalMenu_NotifyActive(PortalMenu_GetController(), portal_id);
        else {
            StageObjBase_GetPos(world_pos, portal);
            PortalMenu_NotifyClose(PortalMenu_GetController(), world_pos[0], world_pos[2], portal_id, 0);
        }
    }
    if (portal->sub_state <= 1)
        StageObjBase_SetModelId(portal, portal->model_id + STAGE_PORTAL_MODEL_OFFSET);
    QuestPortal_BaseClose(portal);
}

#ifdef __cplusplus
}
#endif
