// FUN_020a3edc - readable. matched: src/arm9/FUN_020a3edc.c
/* Update a rotating stage trap's arc sweep angle, arm world position, beam effect, and cooldown flag. */
#include "psz_game_v10.h"

#pragma opt_propagation off

void StageTrap_UpdateSweepArc(G10StageTrapObj *trap)
{
    G10TrapCfg *cfg;
    int arc_deg, sweep_dir, next_sum;
    u16 cur_angle, start_angle, end_angle;
    VecFx32 arm_pos;

    if (trap->state == G10_TRAP_STATE_ACTIVE) {
        cfg = trap->cfg;
        arc_deg = cfg->arc_deg;
        if (arc_deg) {
            if (trap->pause_timer <= 0) {
                u16 base_angle = trap->angle;
                sweep_dir = trap->sweep_dir;
                next_sum = base_angle + trap->step_speed * sweep_dir;
                cur_angle = G10_AS_U16(next_sum);
                if (arc_deg == G10_TRAP_FULL_CIRCLE_DEG) {
                    if (next_sum >= 65536 || next_sum <= 0)
                        trap->pause_timer = cfg->pause_frames;
                } else {
                    start_angle = trap->start_angle;
                    end_angle = G10_AS_U16(start_angle + (arc_deg << 16) / G10_TRAP_FULL_CIRCLE_DEG);
                    if (cur_angle > end_angle || cur_angle < start_angle) {
                        if ((cur_angle > end_angle && cur_angle < start_angle) || end_angle >= start_angle) {
                            if (arc_deg != G10_TRAP_FULL_CIRCLE_DEG) {
                                if (sweep_dir == 1)
                                    cur_angle = end_angle;
                                else
                                    cur_angle = start_angle;
                                trap->pause_timer = cfg->pause_frames;
                                trap->sweep_dir *= -1;
                            }
                        }
                    }
                }
                {
                    int sin_idx = (G10_AS_U16(cur_angle + G10_TRAP_HALF_TURN) >> 4) << 1;
                    int dz = G10_FX_MUL_ROUND(G10_SinCosTableDat[sin_idx], G10_TRAP_ARM_RADIUS);
                    int dx = G10_FX_MUL_ROUND(G10_SinCosTableDat[sin_idx + 1], -G10_TRAP_ARM_RADIUS);
                    int pz = trap->pivot_z + dz;
                    int py = trap->pivot_y;
                    int px = trap->pivot_x + dx;
                    arm_pos.x = px;
                    arm_pos.y = py;
                    arm_pos.z = pz;
                }
                G10_StageObjSetAngle(trap, cur_angle);
                G10_StageObjSetPos(trap, &arm_pos);
                G10_StageObjSyncTransform(trap, &arm_pos, cur_angle);
                G10_StageModelSyncTransform(trap->body_76, &arm_pos, cur_angle);
            } else
                trap->pause_timer--;
        }
        if (!G10_StageIsPaused())
            G10_StageTrapUpdateBeam(trap->body_76);
    } else if (trap->state == G10_TRAP_STATE_COOLDOWN) {
        if (!G10_StageIsPaused()) {
            if (trap->end_timer <= G10_TRAP_COOLDOWN_LIMIT)
                trap->end_timer++;
            else
                trap->trap_flags |= 1;
        } else
            trap->trap_flags |= 1;
    }
    G10_StageObjPostTick(trap);
}
