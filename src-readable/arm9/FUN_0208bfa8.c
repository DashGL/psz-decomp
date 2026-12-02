// FUN_0208bfa8 - readable. matched: src/arm9/FUN_0208bfa8.c
/* Advance the sub-HUD status icon blink timer and submit its sprite descriptor to the render queue. */
#include <psz_ui_v4.h>

void SubHudStatusIcon_UpdateAndDraw(SubHudStatusIcon *status_icon)
{
    SubHudIconDesc icon_desc;

    vec16_zero(&icon_desc.icon_vec);
    status_icon->blink_counter++;
    if (status_icon->blink_counter > SUB_HUD_BLINK_PERIOD) {
        status_icon->blink_counter = 0;
        status_icon->blink_phase = !status_icon->blink_phase;
    }
    if (status_icon->alert_kind == SUB_HUD_ALERT_CRITICAL && status_icon->blink_phase)
        icon_desc.icon_vec.x = SUB_HUD_ALERT_ICON_ID;
    else
        icon_desc.icon_vec.x = status_icon->base_icon_id;
    icon_desc.scale = SUB_HUD_ICON_SCALE;
    icon_desc.depth = SUB_HUD_ICON_DEPTH;
    SubHudSprite_Submit(&icon_desc, SubHudRender_GetQueue(SubHudRender_GetMgr()));
}
