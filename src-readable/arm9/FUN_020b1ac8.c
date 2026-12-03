// FUN_020b1ac8 - readable. matched: src/arm9/FUN_020b1ac8.c
/* Update an ascending Photon Blast's vertical lift, attached VFX position, timed SFX cues, and completion buff. */
#include "psz_game_v10.h"

void PhotonBlast_UpdateAscent(G10PhotonBlast *pb)
{
    u8 sub_flag;

    if (!pb->sub_flag) {
        if (pb->frame_timer > 166)
            pb->pos.y += 0x200;
        if (pb->vfx_0) {
            VecFx32 cur_pos;
            vec3_copy(&cur_pos, &pb->pos);
            pb->vfx_0->pos = cur_pos;
        }
        {
            u16 frame = pb->frame_timer;
            if (frame == 7)
                G10_PB_PLAY_SFX(pb, 0x3e, 1);
            else if (frame == 0x3c)
                G10_PB_PLAY_SFX(pb, 0x3e, 1);
            else if (frame >= 0x50 && frame % 15 == 0)
                G10_PB_PLAY_SFX(pb, 0x3e, 1);
        }
    } else {
        u16 frame = pb->frame_timer;
        if (frame == 7)
            G10_PB_PLAY_SFX(pb, 0x3d, 1);
        else if (frame == 0x44)
            G10_PB_PLAY_SFX(pb, 0x3d, 1);
        else if (frame == 0x62)
            G10_PB_PLAY_SFX(pb, 0x3d, 2);
        else if (frame == 0x8b)
            G10_PB_PLAY_SFX(pb, 0x3d, 0);
    }
    sub_flag = pb->sub_flag;
    if (sub_flag == 1 && pb->frame_timer == 0x8b)
        G10_PbSpawnAscentVfx(pb, 0x49, &pb->pos);
    else if (!sub_flag && pb->frame_timer > 0xba) {
        G10_PbApplyBuffFinish(pb);
        pb->pb_state = 4;
    } else if (sub_flag == 1 && pb->frame_timer > 0xb5) {
        G10_PbApplyBuffFinish(pb);
        pb->pb_state = 4;
    }
    pb->frame_timer++;
}
