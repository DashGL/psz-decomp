// FUN_0208f068 - readable. matched: src/arm9/FUN_0208f068.c
/* Return the global MsgMgr singleton instance pointer. */
#include <psz_msg_ui.h>

MsgMgr *MsgMgr_GetInstance(void)
{
    return g_MsgMgr;
}
