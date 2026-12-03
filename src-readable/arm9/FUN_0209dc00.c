// FUN_0209dc00 - readable. matched: src/arm9/FUN_0209dc00.c
/* Update an animated stage pillar's vertical collider offset during phase 2 and sync timer in phase 3. */
#include <psz_ui_v7.h>

void StagePillarObj_Update(StageBombObj *pillar)
{
    if (pillar->phase == 2) {
        if (FieldObj_GetAnimCtrl(pillar)) {
            s32 cur_frame = AnimCtrl_GetCurFrame(FieldObj_GetAnimCtrl(pillar), 4);
            s32 end_frame = AnimCtrl_GetEndFrame(FieldObj_GetAnimCtrl(pillar), 4) - 0x1000;

            if (AnimCtrl_GetCurFrame(FieldObj_GetAnimCtrl(pillar), 4) >> 12) {
                s32 ratio_fx = FX_Div(cur_frame, end_frame);
                VecFx32 lift_vec;

                lift_vec.x = 0;
                lift_vec.y = UIV7_FX32_MUL_ROUND(ratio_fx, STAGE_PILLAR_LIFT_FX);
                lift_vec.z = 0;
                FieldCollider_SetBounds(pillar->collider_ctx, &lift_vec, 1);
                if (!StageScene_IsAltMode())
                    FieldCollider_SyncTransform(pillar->collider_ctx);
            } else
                pillar->fuse_flags |= 4;
        }
    } else if (pillar->phase == 3) {
        pillar->timer += 1;
        if (pillar->timer > STAGE_PILLAR_SYNC_FRAMES) {
            s32 is_ready = 1;
            if (!(*pillar->state_flags & 1))
                is_ready = 0;
            if (is_ready && !(pillar->fuse_flags & 8)) {
                s32 obj_key;
                s32 sync_pkt[3];

                FieldObj_BuildKey(&obj_key, pillar);
                StagePillarPacket_Build(sync_pkt, &obj_key, 1);
                NetTransport_Send(sync_pkt);
                pillar->fuse_flags |= 8;
            }
        }
    }
    FieldObj_UpdateBase(pillar);
}
