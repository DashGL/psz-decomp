// FUN_0207b3ac - readable. matched: src/arm9/FUN_0207b3ac.c
/* Tick a field hazard's base update and emit primary/secondary timed effects when active. */
#include <psz_gameplay_v5.h>

s32 FieldHazard_TickEffects(FieldHazardObj *hazard)
{
    FieldEffectSpawn primary_fx;
    FieldEffectSpawn secondary_fx;
    s32 base_status = FieldHazard_UpdateBase(hazard);

    if (!base_status && FieldHazard_IsActive(hazard)) {
        hazard->primary_timer++;
        if (hazard->primary_timer > hazard->primary_interval) {
            FieldEffect_InitSpawn(&primary_fx);
            primary_fx.pos = hazard->pos;
            primary_fx.yaw = hazard->yaw;
            primary_fx.effect_id = HAZARD_FX_PRIMARY;
            primary_fx.owner_slot = hazard->owner_slot;
            primary_fx.power = hazard->base_power;
            FieldEffect_Spawn(&primary_fx, hazard->fx_group, 1);
            hazard->primary_timer = 0;
        }
        hazard->secondary_timer++;
        if (hazard->secondary_timer > hazard->secondary_interval) {
            FieldEffect_InitSpawn(&secondary_fx);
            secondary_fx.pos = hazard->pos;
            secondary_fx.yaw = hazard->yaw;
            secondary_fx.effect_id = HAZARD_FX_SECONDARY;
            secondary_fx.owner_slot = hazard->owner_slot;
            secondary_fx.power = hazard->base_power / 2;
            FieldEffect_Spawn(&secondary_fx, hazard->fx_group, 0);
            hazard->secondary_timer = 0;
        }
    }
    return base_status;
}
