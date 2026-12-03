// FUN_020c29bc - readable. matched: src/arm9/FUN_020c29bc.c
/* Initialize a 2D resource manager and allocate its child descriptor with a 4KB aligned buffer. */
#include "psz_upper_v7.h"

UpperRes2dManager *Res2dMgr_InitChild(UpperRes2dManager *mgr)
{
    UpperRes2dChild *child_obj;
    mgr->max_slots = 3;
    mgr->active_id = -1;
    mgr->state_a = 0;
    mgr->state_b = 0;
    mgr->state_c = 0;
    mgr->state_d = 0;
    mgr->state_e = 0;
    mgr->state_f = 0;
    child_obj = psz_new(UPPER_RES2D_CHILD_SIZE);
    if (child_obj)
        child_obj = Res2dChild_Init(child_obj);
    mgr->child = child_obj;
    mgr->child->work_buf = Upper_AllocAligned(UPPER_RES2D_CHILD_BUF_SIZE, UPPER_RES2D_CHILD_BUF_ALIGN);
    NnsG2d_InitImageProxy(mgr->child->char_proxy);
    NnsG2d_InitPaletteProxy(mgr->child->pal_proxy);
    return mgr;
}
