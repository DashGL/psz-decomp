// FUN_020730a8 - readable. matched: src/arm9/FUN_020730a8.c
/* Delete the three active NetSession sub-view objects and reset the inner UI panel counter. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

void NetSession_ReleaseSubViews(void)
{
    GP2_DELETE_SUBVIEW(g_NetSessionViews.view_a);
    GP2_DELETE_SUBVIEW(g_NetSessionViews.view_b);
    GP2_DELETE_SUBVIEW(g_NetSessionViews.view_c);
    Gp2_UiPanelResetInner(&g_NetSessionInner);
}

#ifdef __cplusplus
}
#endif
