// FUN_0204d280 - readable. matched: src/arm9/FUN_0204d280.c
/* Compute the 3D arc position of a thrown slicer projectile at its current flight step. */
#define FB_SELF_0204D280
#include "psz_arm9_final_b.h"

void SlicerProj_CalcArcPos(FbSlicerArcState *state, int *pos_out)
{
    FbMat43S32 joint_mtx;
    FbMat33S32 joint_rot;
    FbMat43S32 rot_mtx, travel_mtx, tilt_mtx, shift_mtx;
    int plane_a[2], plane_b[2];
    int heading, target_idx, lateral_off, half_dist, distance, arc_span;
    u16 phase;

    FB_VOL_S32(heading) = state->heading;
    target_idx = FB_VOL_S32(state->target_idx);
    if (state->target_flags[target_idx] >= 0 && state->mode) {
        plane_a[0] = -(state->pts[target_idx].x - state->x);
        plane_a[1] = state->pts[state->target_idx].z - state->z;
        distance = FbVec2_LengthFx(plane_a);
        heading = FbMath_Atan2Idx(-plane_a[0], plane_a[1]);
    } else if (!state->mode) {
        char *owner;

        plane_b[0] = 0;
        plane_b[1] = 0;
        owner = FbEntity_LookupById(state->owner_id);
        if (owner && FB_LP_PTR(owner, 0x8c)) {
            FbModel_GetNodeTransform(FB_LP_PTR(owner, 0x8c), 8, &joint_mtx, &joint_rot);
            plane_b[0] = -(joint_mtx.m[9] - state->x);
            plane_b[1] = joint_mtx.m[11] - state->z;
        }
        distance = FbVec2_LengthFx(plane_b);
        heading = FbMath_Atan2Idx(-plane_b[0], plane_b[1]);
    } else
        distance = 0xa000;

    if (state->steps < 0)
        state->steps = distance / 2048;
    arc_span = 0x4e38;
    if (!state->mode)
        arc_span = 0x4000;
    phase = 0;
    if (state->steps)
        phase = (arc_span / state->steps) * state->step;
    half_dist = (-distance) / 2;
    lateral_off = half_dist;
    if ((!state->flip && state->mode) || (state->flip && !state->mode)) {
        lateral_off = distance / 2;
        phase = 0x10000 - phase;
    }

    FbMtx43_Identity(&rot_mtx);
    FB_MAT43_ROT_AXIS(FbMtx43_RotY, rot_mtx, phase);
    FbMtx43_Identity(&travel_mtx);
    FbMtx43_Trans(&travel_mtx, &travel_mtx, lateral_off, 0, half_dist);
    FbMtx43_Concat(&travel_mtx, &rot_mtx, &travel_mtx);

    FbMtx43_Identity(&rot_mtx);
    FB_MAT43_ROT_AXIS(FbMtx43_RotY, rot_mtx, heading);
    if (state->arc_kind == 2) {
        int roll_ang = 0x4000;

        if ((!state->flip && state->mode) || (state->flip && !state->mode))
            roll_ang = 0xc000;
        FbMtx43_Identity(&tilt_mtx);
        FB_MAT43_ROT_AXIS(FbMtx43_RotZ, tilt_mtx, roll_ang);
        FbMtx43_Concat(&tilt_mtx, &rot_mtx, &rot_mtx);
    }
    FbMtx43_Identity(&shift_mtx);
    FbMtx43_Trans(&shift_mtx, &shift_mtx, travel_mtx.m[9] - lateral_off, travel_mtx.m[10], travel_mtx.m[11] - half_dist);
    FbMtx43_Concat(&shift_mtx, &rot_mtx, &travel_mtx);
    pos_out[0] = state->x + travel_mtx.m[9];
    pos_out[1] = state->y + travel_mtx.m[10];
    pos_out[2] = state->z + travel_mtx.m[11];
}
