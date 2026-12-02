// FUN_02032ea0 - readable. matched: src/arm9/FUN_02032ea0.c
/* Return 1 when both room_idx and its parent room are marked cleared in EnemyPoolMgr. */
#include <psz_scene.h>

extern void *g_EnemyPoolMgr;

int AreaManager_IsRoomAndParentClear(AreaManagerState *mgr, int room_idx)
{
    if (EnemyPool_IsBlockCleared(g_EnemyPoolMgr, room_idx, 0)) {
        AreaMapData *map_data = mgr->map_data;
        if (map_data) {
            AreaRoomRecord *room = AreaMapData_GetInlineRoom(map_data, room_idx);
            if (room && EnemyPool_IsBlockCleared(g_EnemyPoolMgr, room->parent_room_idx, 0))
                return 1;
        }
    }
    return 0;
}
