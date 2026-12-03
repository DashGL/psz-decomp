// FUN_020c1bd4 - readable. matched: src/arm9/FUN_020c1bd4.c
/* Compute 3D sound volume attenuation and stereo pan from listener position/heading and source position/radius. */
#include "psz_arm9_final_d.h"

extern "C" void FdAudio3D_CalcAttenAndPan(s16 *vol_pan_out, const VecFx32 *listener_pos, u32 heading, const VecFx32 *source_pos, int radius, u32 flags)
{
    vol_pan_out[0] = 0;
    vol_pan_out[1] = 0;
    VecFx32 delta;
    int dz = source_pos->z - listener_pos->z;
    int dy = source_pos->y - listener_pos->y;
    int dx = source_pos->x - listener_pos->x;
    delta.x = dx;
    FD_VOL_LOAD_S32(delta.y) = dy;
    delta.z = dz;
    delta.y = FdAudio3D_ZeroYDat;
    FdFx distance(VEC_Mag(&delta));
    if (delta.x || delta.y || delta.z)
        VEC_Normalize(&delta, &delta);
    FdFx far_limit, mid_limit;
    int near_dist = FdAudio3D_CfgDat.near_dist;
    FdFx near_limit;
    FD_VOL_LOAD_S32(near_limit.raw) = near_dist + radius;
    mid_limit = FdFx((near_dist << 1) + radius);
    int far_dist = FD_VOL_LOAD_S32(FdAudio3D_CfgDat.far_dist);
    far_limit = FdFx(far_dist + radius);
    if (distance > near_limit && distance < far_limit) {
        if (flags & 1) {
            FdFx gain(-393216);
            FdFx num = distance - near_limit;
            FdFx den = far_limit - near_limit;
            FdFx ratio = num / den;
            FdFx atten = gain * ratio;
            vol_pan_out[0] = FD_AS_S16(atten.raw >> 12);
        } else if (distance <= mid_limit) {
            FdFx gain(127 << 12);
            FdFx ratio = distance / near_limit;
            FdFx atten = gain / (ratio * ratio);
            vol_pan_out[0] -= FD_AS_S16((gain.raw - atten.raw) >> 12);
        } else {
            FdFx gain(-131072);
            FdFx num = distance - mid_limit;
            FdFx den = far_limit - mid_limit;
            FdFx ratio = num / den;
            FdFx atten = gain * ratio;
            vol_pan_out[0] = FD_AS_S16((atten.raw >> 12) - 96);
        }
    } else if (distance >= far_limit) {
        if (flags & 1)
            vol_pan_out[0] = -96;
        else
            vol_pan_out[0] = -128;
    }
    if (distance > FdFx(FdAudio3D_CfgDat.min_pan_dist)) {
        u16 angle = FdFx_AtanIdx(delta.z);
        if (delta.x < 0)
            angle = FD_AS_U16(0x10000 - angle);
        angle = FD_AS_U16(heading - angle);
        FdFx sine(-FdAudio3D_SinCosTableDat[FD_AS_INT(angle) >> 4].sin_val);
        vol_pan_out[1] = FD_AS_S16((FdAudio3D_PanScaleDat * sine).raw >> 12);
    }
}
