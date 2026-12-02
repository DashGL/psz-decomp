// FUN_0207be00 - readable. matched: src/arm9/FUN_0207be00.c
/* Write diffuse color, ambient color, and vertex-color flag to the GX DIF_AMB FIFO register. */
#include <psz_menu_sys.h>

void GxReg_SetDiffuseAmbient(u32 diffuse_rgb, u32 ambient_rgb, int set_vtx_color)
{
    GxReg_WriteDifAmb(diffuse_rgb, ambient_rgb, set_vtx_color);
}
