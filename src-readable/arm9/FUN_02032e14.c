// FUN_02032e14 - readable. matched: src/arm9/FUN_02032e14.c
/* Return 1 if room 1 in the active map layout has room_kind == 5 (special/boss). */
#include <psz_scene.h>

int AreaManager_IsSpecialRoom1(AreaManagerState *mgr)
{
    AreaRoomRecord *room = AreaManager_GetRoomRecord(mgr, 1);

    if (room && room->room_kind == AREA_ROOM_KIND_SPECIAL)
        return 1;
    return 0;
}
