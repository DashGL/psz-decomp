// FUN_02095e44 - readable. matched: src/arm9/FUN_02095e44.c
/* Release the preview model and destroy the global PreviewModelMgr singleton. */
#include <psz_msg_ui.h>

void PreviewModelMgr_Destroy(void)
{
    PreviewModelMgr *preview_mgr = g_PreviewModelMgr;

    if (preview_mgr) {
        if (preview_mgr) {
            PreviewModelMgr_Release(preview_mgr);
            g_PreviewModelMgr = 0;
            psz_delete(preview_mgr);
        }
        g_PreviewModelMgr = 0;
    }
}
