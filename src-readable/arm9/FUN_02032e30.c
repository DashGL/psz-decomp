// FUN_02032e30 - readable. matched: src/arm9/FUN_02032e30.c
/* Return 1 when the inline AreaRoomRecord for room_idx has a valid parent room (>= 0). */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

int AreaManager_HasParentRoom(AreaManagerState *mgr, int room_idx)
{
    if (mgr->map_data) {
        AreaRoomRecord *room = AreaMapData_GetInlineRoom(mgr->map_data, room_idx);
        if (room) {
            int has_parent = AreaRoom_HasParentBool(room);
            if (has_parent)
                return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
