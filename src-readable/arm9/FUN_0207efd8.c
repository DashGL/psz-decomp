// FUN_0207efd8 - readable. matched: src/arm9/FUN_0207efd8.c
/* Return 1 if two 3D fixed-point vectors differ in any component, or 0 if equal. */
#include <psz_menu_sys.h>

int TechVec3_NotEqual(const VecFx32 *lhs_vec, const VecFx32 *rhs_vec)
{
    if (lhs_vec->x != rhs_vec->x || lhs_vec->y != rhs_vec->y || lhs_vec->z != rhs_vec->z)
        return 1;
    return 0;
}
