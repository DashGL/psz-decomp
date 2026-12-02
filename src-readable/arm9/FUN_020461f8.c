// FUN_020461f8 - readable. matched: src/arm9/FUN_020461f8.c
// Looks up the 3D attachment/follow offset VecFx32 for Mag ID (0..32), or returns zero.

#include <psz_effect.h>

#define MAG_OFFSET_COUNT 33

extern const VecFx32 g_MagAttachOffsets[MAG_OFFSET_COUNT];

void MagParamDB_GetAttachOffset(VecFx32 *out, int mag_id) {
    if (mag_id >= 0 && mag_id < MAG_OFFSET_COUNT) {
        VecFx32 offset;
        vec3_set(&offset, g_MagAttachOffsets[mag_id].x, g_MagAttachOffsets[mag_id].y, g_MagAttachOffsets[mag_id].z);
        *out = offset;
    } else {
        VecFx32 zero;
        zero.x = 0;
        zero.y = 0;
        zero.z = 0;
        *out = zero;
    }
}
