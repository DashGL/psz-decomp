// FUN_0208c098 - readable. matched: src/arm9/FUN_0208c098.c
/* Construct a 92-byte StagePortal object with its base, sub-object, state pointer, and child. */
#include <psz_net.h>

extern u8 g_StagePortalVtable0[];
extern u8 g_StagePortalVtable1[];

StagePortal *StagePortal_Ctor(StagePortal *portal, void *init_rec, s32 portal_idx)
{
    StageObjBase_Ctor(portal, init_rec, STAGE_PORTAL_OBJ_TYPE);
    StageSubObj_Ctor(&portal->sub_vtable, StageObjBase_GetOwner(portal), 1);
    portal->vtable = g_StagePortalVtable0;
    portal->sub_vtable = g_StagePortalVtable1;
    portal->portal_idx = portal_idx;
    portal->flags = 0;
    portal->desc_ptr = portal->init_rec->desc_ptr;
    portal->state_ptr = StageObj_ResolveStatePtr(portal);
    StageObjChild_Init(portal->child_obj, portal->desc_ptr, 1, 1);
    portal->anim_a = 0;
    portal->anim_b = 5;
    return portal;
}
