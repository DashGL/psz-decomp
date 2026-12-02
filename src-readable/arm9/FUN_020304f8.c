// FUN_020304f8 - readable. matched: src/arm9/FUN_020304f8.c
/* Lazily resolve and cache the stage object's 3-byte area coordinate from the global area resolver. */
#include <psz_stage_col.h>

StageAreaCoord *StageObjBase_ResolveAreaCoord(StageObjBase *stage_obj)
{
    if (STAGE_ENUM_BOOL(stage_obj->area_coord.zone == 0)) {
        void *resolver = g_StageAreaResolver;
        void *owner_pos = stage_obj->owner_pos;
        if (resolver) {
            StageAreaCoord resolved;
            StageArea_LookupCoord(&resolved, resolver, owner_pos);
            stage_obj->area_coord.zone = resolved.zone;
            stage_obj->area_coord.sub_zone = resolved.sub_zone;
            stage_obj->area_coord.room_idx = resolved.room_idx;
        }
    }
    return &stage_obj->area_coord;
}
