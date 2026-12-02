// FUN_020831a0 - readable. matched: src/arm9/FUN_020831a0.c
/* Select a floor layout descriptor for special modes (4, 11), 10%-stepped progress, or fallback. */
#include <psz_gameplay_v5.h>

void RoomMap_SelectFloorLayout(void *room_map, s32 layout_mode, s32 progress_pct)
{
    s32 desc_mode4[5];
    s32 desc_mode11[5];
    s32 desc_step[5];

    if (layout_mode == 4) {
        RoomDesc_Init(desc_mode4, 8, 4, 5, 0, 0);
        RoomMap_CommitDescriptor(room_map, desc_mode4, -1);
    } else if (layout_mode == 11) {
        RoomDesc_Init(desc_mode11, 8, 11, 4, 0, 1);
        RoomMap_CommitDescriptor(room_map, desc_mode11, -1);
    } else if (progress_pct % 10 == 0) {
        if (progress_pct > 100)
            progress_pct = 100;
        else if (progress_pct < 0)
            progress_pct = 0;
        RoomDesc_Init(desc_step, 8, 1, 0, 1, progress_pct / 10 - 1);
        RoomMap_CommitDescriptor(room_map, desc_step, -1);
    } else
        RoomMap_ApplyFallbackMode(room_map, layout_mode);
}
