// FUN_020880f4 - readable. matched: src/arm9/FUN_020880f4.c
/* Pack diffuse/ambient RGB555 colors and vertex-color flag into GX DIF_AMB FIFO register. */
#include <psz_net_ext.h>

void GxFifo_SetDiffuseAmbient(u32 diffuse_rgb, u32 ambient_rgb, s32 set_vtx_color)
{
    GX_FIFO_WRITE_DIF_AMB(diffuse_rgb, ambient_rgb, set_vtx_color);
}
