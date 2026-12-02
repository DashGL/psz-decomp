// FUN_0209ce8c - readable. matched: src/arm9/FUN_0209ce8c.c
/* Copy a warp destination descriptor and apply route override table and entry-coordinate clamping when active. */
#include <psz_ui_v5.h>

void StageWarpGate_BuildDestination(WarpDestDesc *out_dest, const WarpDestDesc *src_dest, s32 override_mode)
{
    s32 table_idx;

    out_dest->warp_id = src_dest->warp_id;
    out_dest->area_a = src_dest->area_a;
    out_dest->area_b = src_dest->area_b;
    out_dest->room_a = src_dest->room_a;
    out_dest->room_b = src_dest->room_b;
    out_dest->spawn_a = src_dest->spawn_a;
    out_dest->spawn_b = src_dest->spawn_b;
    out_dest->route_id = src_dest->route_id;
    out_dest->entry_x = src_dest->entry_x;
    out_dest->entry_y = src_dest->entry_y;
    out_dest->flags_a = src_dest->flags_a;
    out_dest->flags_b = src_dest->flags_b;
    if (FieldRoute_UsesOverride(g_FieldRouteCfg)) {
        table_idx = 0;
        if (override_mode >= 0 && override_mode < WARP_DEST_MODE_COUNT)
            table_idx = override_mode;
        out_dest->route_id = g_RouteIdOverrideTable[table_idx];
        if (src_dest->entry_x < 0 || src_dest->entry_x >= WARP_DEST_ENTRY_LIMIT)
            out_dest->entry_x = 0;
        if (src_dest->entry_y < 0 || src_dest->entry_y >= WARP_DEST_ENTRY_LIMIT)
            out_dest->entry_y = 0;
    }
}
