// FUN_02037e48 - readable. matched: src/arm9/FUN_02037e48.c
/* Construct ResMgr and allocate its model, animation, and texture slot arrays. */
#include <psz_resmgr.h>

extern u8 g_ResMgrVtable[];
extern u8 g_ResModelSlotCtorThumb[];
extern u8 g_ResModelSlotDtorThumb[];
extern u8 g_ResAnimSlotCtorThumb[];
extern u8 g_ResAnimSlotDtorThumb[];
extern u8 g_ResTexSlotCtorThumb[];
extern u8 g_ResTexSlotDtorThumb[];

ResMgr *ResMgr_Ctor(ResMgr *mgr, u32 model_cap, u32 anim_cap, u32 tex_cap)
{
    mgr->vtable = g_ResMgrVtable;
    mgr->_unk16 = RESMGR_HANDLE_NONE;
    mgr->bind_head = 0;
    mgr->model_cap = model_cap;
    mgr->anim_cap = anim_cap;
    mgr->tex_cap = tex_cap;
    mgr->model_slots = crt_new_array(model_cap, sizeof(ResModelSlot), RESMGR_ARRAY_COOKIE_BYTES,
                                     g_ResModelSlotCtorThumb, g_ResModelSlotDtorThumb);
    mgr->anim_slots = crt_new_array(anim_cap, sizeof(ResAnimSlot), RESMGR_ARRAY_COOKIE_BYTES,
                                    g_ResAnimSlotCtorThumb, g_ResAnimSlotDtorThumb);
    mgr->tex_slots = crt_new_array(tex_cap, sizeof(ResTexSlot), RESMGR_ARRAY_COOKIE_BYTES,
                                   g_ResTexSlotCtorThumb, g_ResTexSlotDtorThumb);
    return mgr;
}
