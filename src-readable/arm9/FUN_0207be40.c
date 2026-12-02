// FUN_0207be40 - readable. matched: src/arm9/FUN_0207be40.c
/* Pack texture format, dimensions, wrap/flip modes, and VRAM offset into the GX TEXIMAGE_PARAM FIFO. */
#include <psz_menu_sys.h>

void GxReg_SetTexImageParam(u32 tex_fmt, u32 tex_gen, u32 s_size, u32 t_size, u32 repeat_mode, u32 flip_mode, u32 color0_trans, u32 vram_offset)
{
    GxReg_WriteTexImageParam(tex_fmt, tex_gen, s_size, t_size, repeat_mode, flip_mode, color0_trans, vram_offset);
}
