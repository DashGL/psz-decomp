// FUN_0207f430 - readable. matched: src/arm9/FUN_0207f430.c
/* Return 1 if lhs is valid and matches rhs on is_field and sub_zone. */
#include <psz_status.h>

int AreaCoord_EqualsBlock(AreaCoord *lhs, AreaCoord *rhs)
{
    if (!AreaCoord_IsValid(lhs))
        return 0;
    if (rhs->is_field != lhs->is_field || rhs->sub_zone != lhs->sub_zone)
        return 0;
    return 1;
}
