// FUN_0208eebc - readable. matched: src/arm9/FUN_0208eebc.c
/* Emit the switch activation effect at the StageSwitch's initial position when selector is 1. */
#include <psz_net.h>

void StageSwitch_EmitEffect(StageSwitch *sw, s32 selector)
{
    if (selector == 1 && !StageFx_IsSuppressed()) {
        StageObjInitRec *rec = sw->init_rec;
        u32 pos_z = rec->pos_z;
        u32 pos_y = rec->pos_y;
        u32 pos_x = rec->pos_x;
        u32 fx_pos[3];

        fx_pos[0] = pos_x;
        fx_pos[1] = pos_y;
        fx_pos[2] = pos_z;
        StageFx_EmitPos(0, 8, fx_pos);
    }
}
