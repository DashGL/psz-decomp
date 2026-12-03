// FUN_020c0664 - readable. matched: src/arm9/FUN_020c0664.c
/* Populate a friend message header with session ID, name blocks, and global params. */
#include "psz_upper_v2.h"

void UpperFriend_InitMsgHeader(UpperFriendMsgHeader *hdr, u32 target_id, u32 param_id, const void *name_src, const void *extra_src)
{
    UpperFriend_ResetHeader(hdr);
    hdr->kind = UPPER_FRIEND_PKT_KIND_DEFAULT;
    hdr->target_id = target_id;
    hdr->param_id = param_id;
    hdr->session_id = UpperFriend_GetSessionId();
    UpperFriend_CopyNameBlock(hdr->name_block, name_src);
    UpperFriend_CopyExtraBlock(hdr->extra_block, extra_src);
    UpperFriend_RefreshSession();
    UpperFriend_SetSessionParams(hdr, g_UpperFriendSession.param_a, g_UpperFriendSession.param_b, g_UpperFriendSession.param_c);
}
