// FUN_02088638 - readable. matched: src/arm9/FUN_02088638.c
/* Upload the actor HUD marker texture buffer to VRAM when the marker is active and ready. */
#include <psz_ui_v4.h>

void ActorHudMarker_UploadTex(ActorHudMarker *marker)
{
    void *tex_ptr = marker->tex_buf;

    if (tex_ptr && marker->draw_active && marker->icon_flags)
        GxTex_UploadRegion(0, (marker->icon_flags & HUD_MARKER_TEX_MASK) << HUD_MARKER_TEX_SHIFT, tex_ptr, HUD_MARKER_TEX_BYTES);
}
