// FUN_020965b0 - readable. matched: src/arm9/FUN_020965b0.c
/* Reset FieldChatMgr fields and initialize its embedded FieldChatEntry. */
#include <psz_world_fx.h>

FieldChatMgr *FieldChatMgr_Init(FieldChatMgr *mgr)
{
    mgr->active_flag = 0;
    mgr->max_rank = 0;
    mgr->chat_box = 0;
    mgr->seen_mask = 0;
    mgr->pending_mask = 0;
    FieldChatEntry_Init(&mgr->entry);
    return mgr;
}
