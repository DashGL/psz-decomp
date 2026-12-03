// FUN_0208e79c - readable. matched: src/arm9/FUN_0208e79c.c
/* Construct a stage warp portal object, offset its trigger transform forward, and register its event callback. */
#include <psz_ui_v7.h>

WarpPortalObj *WarpPortalObj_Ctor(WarpPortalObj *portal, void *spawn_desc)
{
    VecFx32 offset_vec;
    VecFx32 final_pos;
    VecFx32 base_pos;

    FieldObj_InitBase(portal, spawn_desc, FIELD_OBJ_KIND_WARP_PORTAL);
    FieldInteract_Init(&portal->interact_vtable, FieldObj_GetObjectId(portal), WARP_PORTAL_SUB_KIND);
    portal->callback_vtable = &g_WarpPortalBaseCbVtable;
    portal->vtable = &g_WarpPortalMainVtable;
    portal->interact_vtable = &g_WarpPortalInteractVtable;
    portal->callback_vtable = &g_WarpPortalCbVtable;
    portal->config = *portal->cfg_ref;
    portal->state_flags = FieldObj_GetStateFlags(portal);
    portal->handle_a = -1;
    portal->handle_b = 0;

    {
        u16 portal_yaw = portal->yaw + WARP_PORTAL_YAW_OFFSET;
        s32 fwd_dist = WARP_PORTAL_FWD_DIST;
        Vec3_MakeFromPtrs(&offset_vec, &g_FxZeroConst, &g_FxZeroConst, &fwd_dist);
        Vec3_RotateYaw(&offset_vec, portal_yaw);
        FieldObj_GetWorldPos(&base_pos, portal);
        Vec3_AddRaw(&final_pos, &base_pos, &offset_vec);
        FieldObj_SetTransform(portal, &final_pos, 0);
    }
    portal->trigger_offset = 0;
    portal->trigger_radius = WARP_PORTAL_INTERACT_RADIUS;
    {
        UIV7_SUBOBJ_OPT_INIT(cb_subobj, portal, callback_vtable);
        StageEvent_RegisterPortal(portal->config->group_id, cb_subobj);
    }
    return portal;
}
