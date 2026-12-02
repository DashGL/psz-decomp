// FUN_020b8dec - readable. matched: src/arm9/FUN_020b8dec.c
/* Zero all three integer components of a 3D vector. */
#include <psz_engine_v2.h>

void Vec3Int_Zero(Vec3Int *vec)
{
    vec->x = 0;
    vec->y = 0;
    vec->z = 0;
}
