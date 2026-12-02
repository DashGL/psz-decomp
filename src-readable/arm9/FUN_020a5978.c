// FUN_020a5978 - readable. matched: src/arm9/FUN_020a5978.c
/* Mark the HUD dialog subsystem ready and lazily allocate its 772-byte stamp message buffer. */
#include <psz_ui_v3.h>

void HudDialogMgr_EnsureBuffer(void)
{
    g_HudDialogReady.initialized = 1;
    g_HudDialogBuf.active = 0;
    if (!g_HudDialogBuf.msg_buf) {
        void *msg_buf = psz_new(HUD_DIALOG_BUF_BYTES);

        if (msg_buf)
            msg_buf = HudStampEntry_Init(msg_buf);
        g_HudDialogBuf.msg_buf = msg_buf;
    }
}
