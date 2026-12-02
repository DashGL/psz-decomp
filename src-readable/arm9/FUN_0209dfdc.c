// FUN_0209dfdc - readable. matched: src/arm9/FUN_0209dfdc.c
/* Lazily allocate and open the fallback ZARC archive on the text table manager. */
#include <psz_ui_v3.h>

void TextTableMgr_EnsureArchive(TextTableMgr *mgr)
{
    if (!mgr->archive) {
        ZARCArchive *arc = psz_new(TEXT_TABLE_ARCHIVE_BYTES);

        if (arc)
            arc = ZARC_Open(arc, g_TextMgrArchivePath);
        mgr->archive = arc;
    }
}
