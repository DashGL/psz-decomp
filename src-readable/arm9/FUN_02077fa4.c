// FUN_02077fa4 - readable. matched: src/arm9/FUN_02077fa4.c
/* Load the quest overlay module on demand if its cached handle is currently invalid. */
#include <psz_gameplay_v4.h>

void QuestOverlay_EnsureLoaded(QuestOverlayHandle *ov_ref)
{
    if (ov_ref->handle == QUEST_OVERLAY_HANDLE_NONE)
        ov_ref->handle = Gp4_OverlayLoadNamed(Gp4_GetOverlaySys(), g_QuestOverlayPathA,
                                              g_QuestOverlayPathB, QUEST_OVERLAY_LOAD_MODE);
}
