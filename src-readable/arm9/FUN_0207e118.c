// FUN_0207e118 - readable. matched: src/arm9/FUN_0207e118.c
//
// Initializes a Barta/Gibarta ice-shard projectile with randomized scale and
// yaw/pitch spread from tier tables, lifetime fade step, and collision hitbox.

#include "psz_arm9_final_c.h"

void BartaProj_Setup(FcTechProjObj *proj, FcEffectBaseDesc *desc, int level)
{
    VecFx32 hit_op, scale_vec;
    FcProjSpec6 spec_copy;
    int col_args[2];
    FcProjSpec6 spec_raw;
    int scale, range, life, val;
    u16 yaw, pitch;

    FC_ProjBaseInit(proj, desc, level, 1, 5);
    proj->active_flag = 1;
    scale = 4096;
    proj->spin_rate = 0;
    range = 0;
    yaw = 0;
    pitch = 0;
    if (proj->tier_index >= 0 && proj->tier_index < 3) {
        scale = (FC_BartaScaleTable[proj->tier_index] << 12) / 10;
        range = (FC_BartaRangeTable[proj->tier_index] << 12) / 10;
        proj->spin_rate = FC_BartaSpinTable[proj->tier_index];
        yaw = FC_BartaYawTable[proj->tier_index];
        pitch = FC_BartaPitchTable[proj->tier_index];
    }
    FC_ProjGetTechSpec(&spec_raw, 1, proj->tech_level, 1);
    spec_copy = spec_raw;
    life = proj->tick_scale;
    val = life * spec_copy.bytes[2] / proj->speed_div;
    proj->total_ticks = val * life;
    FC_TechFadeStep(proj) = 31 / val;
    val = scale + FC_RngNextMod(FC_RngStateUnk, range);
    scale_vec.x = val;
    scale_vec.y = val;
    scale_vec.z = val;
    proj->scale_vec = scale_vec;
    proj->rot_x = FC_AS_U16(-yaw + FC_RngNextMod(FC_RngStateUnk, 2 * yaw)) + 16384;
    FC_EffectUpdateAngles(proj);
    proj->saved_rot_x = proj->rot_x;
    {
        u16 delta_yaw = FC_AS_U16(-pitch + FC_RngNextMod(FC_RngStateUnk, 2 * pitch));
        proj->rot_y = delta_yaw + proj->rot_y;
    }
    FC_EffectUpdateAngles(proj);
    proj->saved_rot_y = proj->rot_y;
    FC_TechSpinTimer(proj) = 0;
    proj->effect_flags |= 1;
    proj->render_layer = 2;
    if (FC_ActorIdIsLocalPlayer(proj->caster_id) || FC_ActorIdIsNpcAlly(proj->caster_id) ||
        FC_ActorIdIsEnemy(proj->caster_id)) {
        hit_op = FC_BartaHitOpDefault;
        if (FC_ActorIdIsEnemy(proj->caster_id)) {
            hit_op.x = 2;
            hit_op.y = 1;
            proj->damage_param = desc->power_param;
        } else
            proj->damage_param = 22;
        FC_MemZero(col_args, 8);
        col_args[1] = proj->caster_id;
        FC_ProjBuildColShape(proj);
        proj->col_handle = FC_ColMgrRegister(FC_ColMgrGetInstance(), proj->col_desc, 1, &hit_op, col_args);
        FC_ColMgrSetGroup(FC_ColMgrGetInstance(), proj->col_handle, 0);
    }
}
