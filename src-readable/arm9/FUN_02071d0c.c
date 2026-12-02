// FUN_02071d0c - readable. matched: src/arm9/FUN_02071d0c.c
// Zero all three 16-bit components of a compact 3D vector or Euler angle triplet.
#include <psz_core.h>

void vec16_zero(VecFx16 *dst)
{
    dst->x = 0;
    dst->y = 0;
    dst->z = 0;
}
