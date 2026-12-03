// FUN_020b2e04 - readable. matched: src/arm9/FUN_020b2e04.c
/* Update a field emitter's radar icon using its world position, active state, and spawn metadata. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void FieldEmitter_UpdateRadarIcon(FieldEmitterObj *emitter)
{
    u32 world_pos[3];
    s32 is_inactive = UIV7_ENUM_NOT(emitter->is_active());

    FieldObj_GetWorldPos(world_pos, emitter);
    Radar_UpdateMarker(0, is_inactive, emitter->config->icon_type, world_pos, emitter->spawn_meta->radar_param);
    FieldObj_UpdateBase(emitter);
}

#ifdef __cplusplus
}
#endif
