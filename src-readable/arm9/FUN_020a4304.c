// FUN_020a4304 - readable. matched: src/arm9/FUN_020a4304.c
/* Project a world position to screen coordinates and submit a map marker sprite packet. */
#include <psz_ui_v3.h>

s32 HudMapMarker_SubmitScreenPos(void *world_pos)
{
    s32 screen_x = 0;
    s32 screen_y = 0;
    HudMapMarkerPacket marker_pkt;

    if (!WorldPos_ProjectToScreen(world_pos, &screen_x, &screen_y)) {
        s32 map_handle;

        vec16_zero(&marker_pkt.header);
        marker_pkt.header.x = HUD_MAP_MARKER_CMD_ID;
        marker_pkt.screen_x = screen_x << FX32_SHIFT;
        marker_pkt.screen_y = screen_y << FX32_SHIFT;
        map_handle = QuestSpriteCache_GetMapHandle(QuestSpriteCache_GetInstance());
        if (map_handle != HUD_MAP_MARKER_HANDLE_NONE) {
            MapSprite_SubmitPacket(&marker_pkt, map_handle);
            return 1;
        }
    }
    return 0;
}
