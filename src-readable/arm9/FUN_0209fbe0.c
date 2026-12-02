// FUN_0209fbe0 - readable. matched: src/arm9/FUN_0209fbe0.c
/* Update WorldFxPortalObj and sync portal activation with its owner node's flag bit. */
#include <psz_world_fx.h>

void WorldFxPortal_Update(WorldFxPortalObj *portal)
{
    StageObjBase_Update(portal);
    if (WORLDFX_SUB_IN_RANGE_U32(portal->phase, 1, 1) && !WorldEvent_IsBlocked()) {
        WorldFxPortalNode *portal_node = portal->owner_node;

        if (portal_node) {
            if (WORLDFX_FLAG_ENUM(portal_node->node_flags, WORLDFX_PORTAL_NODE_ACTIVE_BIT))
                WorldFxPortal_Activate(portal);
            else
                WorldFxPortal_Deactivate(portal);
        }
    }
}
