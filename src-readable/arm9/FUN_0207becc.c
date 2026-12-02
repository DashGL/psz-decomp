// FUN_0207becc - readable. matched: src/arm9/FUN_0207becc.c
/* Convert fx32 S/T texture coordinates to 12.4 fixed-point and submit them to GX TEXCOORD. */
#include <psz_menu_sys.h>

void GxReg_SetTexCoord(u32 coord_s, u32 coord_t)
{
    GxReg_WriteTexCoord(coord_s, coord_t);
}
