// FUN_020affe0 - readable. matched: src/arm9/FUN_020affe0.c
/* Construct a stage ambient SFX emitter and select its sound group from the spawn descriptor. */
#include <psz_ui_v3.h>

StageAmbientSfxObj *StageAmbientSfx_Ctor(StageAmbientSfxObj *emitter, void *spawn_desc)
{
    s32 sfx_kind;

    StageObjBase_Ctor(emitter, spawn_desc, STAGE_AMBIENT_OBJ_TYPE);
    emitter->vtable = g_StageAmbientSfxVtable;
    emitter->ambient_data = *emitter->spawn_data_ptr;
    emitter->sfx_group = 0;
    emitter->sfx_id = 0;
    sfx_kind = emitter->ambient_data->sfx_kind;
    if (sfx_kind == STAGE_AMBIENT_KIND_A) {
        emitter->sfx_group = STAGE_AMBIENT_SFX_GROUP_A;
        emitter->sfx_id = 0;
    } else if (sfx_kind == STAGE_AMBIENT_KIND_B) {
        emitter->sfx_group = STAGE_AMBIENT_SFX_GROUP_B;
        emitter->sfx_id = 0;
    }
    return emitter;
}
