// FUN_0209d9f4 - readable. matched: src/arm9/FUN_0209d9f4.c
/* Handle stage bomb events: fuse SE/FX (0), reset collider bounds (1), and explosion FX/SE teardown (2). */
#include <psz_ui_v7.h>

void StageBombObj_HandleEvent(StageBombObj *bomb, s32 event_id)
{
    StageFxSpawnDesc fuse_fx;
    StageFxSpawnDesc blast_fx;

    if (event_id == 0) {
        VecFx32 se_pos = bomb->position;
        VecFx32 fx_pos;
        s32 trig_idx;

        Sound_PlaySe3D(STAGE_GATE_SE_GROUP, STAGE_BOMB_SE_FUSE, &se_pos);
        SpawnFxDesc_Init(UIV7_AS_PTR(NpcSpawnEffectDesc, &fuse_fx));
        fuse_fx.fx_kind = STAGE_BOMB_FX_FUSE;
        trig_idx = (bomb->yaw >> 4) * 2;
        fx_pos = bomb->position;
        fx_pos.x += UIV7_FX32_MUL_ROUND(g_SinCosFxTable[trig_idx], STAGE_BOMB_OFFSET_FX);
        fx_pos.y += STAGE_BOMB_OFFSET_FX;
        fx_pos.z += UIV7_FX32_MUL_ROUND(g_SinCosFxTable[trig_idx + 1], STAGE_BOMB_OFFSET_FX);
        fuse_fx.position = fx_pos;
        fuse_fx.yaw = bomb->yaw;
        SpawnFx_Create(UIV7_AS_PTR(NpcSpawnEffectDesc, &fuse_fx), 0, 0);
    } else if (event_id == 1) {
        VecFx32 zero_vec;
        zero_vec.x = 0;
        zero_vec.y = 0;
        zero_vec.z = 0;
        FieldCollider_SetBounds(bomb->collider_ctx, &zero_vec, 1);
    } else if (event_id == 2) {
        VecFx32 blast_pos;
        VecFx32 end_se_pos;

        bomb->fuse_flags = 0;
        bomb->timer = 0;
        SpawnFxDesc_Init(UIV7_AS_PTR(NpcSpawnEffectDesc, &blast_fx));
        blast_fx.fx_kind = STAGE_BOMB_FX_EXPLODE;
        blast_pos = bomb->position;
        blast_pos.y += STAGE_BOMB_OFFSET_FX;
        blast_fx.position = blast_pos;
        SpawnFx_Create(UIV7_AS_PTR(NpcSpawnEffectDesc, &blast_fx), 0, 0);
        end_se_pos = bomb->position;
        Sound_PlaySe3D(STAGE_GATE_SE_GROUP, STAGE_BOMB_SE_EXPLODE, &end_se_pos);
        FieldCollider_Deactivate(bomb->collider_ctx);
    }
}
