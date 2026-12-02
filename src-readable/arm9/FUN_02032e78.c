// FUN_02032e78 - readable. matched: src/arm9/FUN_02032e78.c
/* Return 1 when the AreaRoomRecord for block_idx carries the rare-room flag bit. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

int AreaState_IsRareRoom(AreaManagerState *area_mgr, int block_idx)
{
    AreaRoomRecord *room = AreaManager_GetRoomRecord(area_mgr, block_idx);

    if (room) {
        int is_rare = AreaRoom_IsRareBool(room);
        if (is_rare)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
