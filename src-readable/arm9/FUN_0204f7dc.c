// FUN_0204f7dc - readable. matched: src/arm9/FUN_0204f7dc.c
/* Dispatch a stage zone trigger at (pos_x, 0, pos_z) when its area coordinate is valid. */
#include <psz_stage_ext.h>

void StageZone_DispatchTrigger(StageZoneTriggerReq *trig_req)
{
    s32 has_coord = 0;
    u32 world_pos[3];
    if (StageExt_AreaCoordIsValid(trig_req->area_coord))
        has_coord = 1;
    if (has_coord) {
        s32 trig_kind = trig_req->kind;
        u32 pos_x = trig_req->pos_x;
        u32 pos_z = trig_req->pos_z;
        world_pos[0] = pos_x;
        world_pos[1] = 0;
        world_pos[2] = pos_z;
        StageExt_ZoneMgrDispatchTrig(trig_kind, trig_req->trig_arg, world_pos, trig_req->area_coord);
    }
}
