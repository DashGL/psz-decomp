// FUN_02079f28 - readable. matched: src/arm9/FUN_02079f28.c
/* Notify the active network session of a quest portal enter or exit event when flagged. */
#include <psz_gameplay_v2.h>

void QuestPortal_NotifyNetState(QuestPortalNetObj *portal, s32 portal_id, s32 is_enter)
{
    if (portal->net_flags & QUEST_PORTAL_FLAG_NET) {
        void *net_ctx = Gp2_PortalNetGetSession();
        if (net_ctx) {
            s32 kind_val = portal->desc->portal_kind;
            if (kind_val == QUEST_PORTAL_KIND_DIRECT || kind_val == QUEST_PORTAL_KIND_AREA)
                Gp2_PortalNetSetMode(net_ctx, 1);
            else
                Gp2_PortalNetSetMode(net_ctx, 0);
            if (is_enter)
                Gp2_PortalNetNotifyEnter(net_ctx, portal_id);
            else
                Gp2_PortalNetNotifyExit(net_ctx, portal_id);
        }
    }
}
