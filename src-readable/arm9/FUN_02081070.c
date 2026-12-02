// FUN_02081070 - readable. matched: src/arm9/FUN_02081070.c
/* Copy the 3D position vector out of a stage portal object. */
#include <psz_gameplay_v2.h>

void StagePortal_GetPos(VecFx32 *out_pos, const StagePortalObj *portal)
{
    *out_pos = portal->pos;
}
