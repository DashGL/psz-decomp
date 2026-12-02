// FUN_020ac3cc - readable. matched: src/arm9/FUN_020ac3cc.c
/* Query entry 0 of actor sub-panel slot 3 when the panel exists and is active. */
#include <psz_shop_ui.h>

void *ActorPanel_QueryActiveSlot3(void *owner)
{
    ActorSubPanel *panel = ActorPanel_GetSlot(owner, ACTOR_PANEL_SLOT_TARGET);

    if (panel && panel->active)
        return ActorSubPanel_QueryEntry(panel, ACTOR_PANEL_QUERY_INDEX);
    return 0;
}
