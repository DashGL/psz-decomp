// FUN_0207be7c - readable. matched: src/arm9/FUN_0207be7c.c
/* Pack lighting mask, polygon/cull modes, ID, alpha, and flags into the GX POLYGON_ATTR FIFO. */
#include <psz_menu_sys.h>

void GxReg_SetPolygonAttr(u32 light_mask, u32 poly_mode, u32 cull_mode, u32 poly_id, u32 alpha_val, u32 misc_flags)
{
    GxReg_WritePolygonAttr(light_mask, poly_mode, cull_mode, poly_id, alpha_val, misc_flags);
}
