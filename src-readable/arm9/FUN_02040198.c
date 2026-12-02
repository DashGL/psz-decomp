// FUN_02040198 - readable. matched: src/arm9/FUN_02040198.c
/* Free the header buffer, both sub-buffers, and the main stage map data block. */
#include <psz_stage_v2.h>

void StageMapData_Release(StageMapHolder *holder)
{
    s32 sub_idx;
    if (holder->map_data) {
        psz_delete_array(holder->map_data->header_buf);
        for (sub_idx = 0; sub_idx < STAGE_MAP_SUB_COUNT; sub_idx++)
            psz_delete_array(holder->map_data->sub[sub_idx].buf);
        psz_delete_array(holder->map_data);
        holder->map_data = 0;
    }
}
