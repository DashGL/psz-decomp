// FUN_02032f00 - readable. matched: src/arm9/FUN_02032f00.c
/* Compute remaining enemy kills needed in room_idx (quota minus tracked block kills). */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

u32 AreaManager_GetRemainingKills(AreaManagerState *mgr, int room_idx)
{
    int in_field = AreaMgr_IsFieldBool(mgr);

    if (in_field) {
        AreaRoomRecord *room = AreaManager_GetRoomRecord(mgr, room_idx);
        if (room) {
            u32 quota = room->enemy_quota;
            u32 killed = QuestManager_GetBlockKills(QuestManager_GetInstance(), room_idx);
            if (quota >= killed)
                return quota - killed;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
