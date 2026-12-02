// FUN_020b003c - readable. matched: src/arm9/FUN_020b003c.c
/* Play the stage ambient sound effect at the object or world origin before running base update. */
#include <psz_ui_v3.h>

void StageAmbientSfx_Update(StageAmbientSfxObj *emitter)
{
    s32 play_mode = emitter->ambient_data->play_mode;

    if (play_mode == STAGE_AMBIENT_MODE_POS) {
        VecFx32 sfx_pos = emitter->position;

        StageAudio_PlayPositionedSfx(emitter->sfx_group, emitter->sfx_id, &sfx_pos);
    } else if (play_mode == STAGE_AMBIENT_MODE_ORIGIN)
        StageAudio_PlayPositionedSfx(emitter->sfx_group, emitter->sfx_id, &g_ZeroVecFx32);
    StageObjBase_Update(emitter);
}
