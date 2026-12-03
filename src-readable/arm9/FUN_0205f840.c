// FUN_0205f840 - readable. matched: src/arm9/FUN_0205f840.c
/* Copy texture data into mapped LCDC VRAM banks, splitting the transfer if it spans non-contiguous banks. */
#include "psz_arm_tail_v1.h"

void GX_LoadTex(char *src_tex, u32 vram_offset, u32 byte_len)
{
    At1GxTexLoadState *state = &g_GxTexLoadState;
    u32 secondary_base = state->base_addr_secondary;
    u32 dst_addr;

    if (!secondary_base)
        dst_addr = state->base_addr_primary + vram_offset;
    else if (vram_offset + byte_len < state->split_boundary)
        dst_addr = state->base_addr_primary + vram_offset;
    else if (vram_offset >= state->split_boundary)
        dst_addr = secondary_base + vram_offset - state->split_boundary;
    else {
        u32 first_len = state->split_boundary - vram_offset;
        u32 primary_base = state->base_addr_primary;
        if (g_GxTexDmaNo != -1 && first_len > 0x30)
            MI_DmaCopy32(g_GxTexDmaNo, src_tex, primary_base + vram_offset, first_len);
        else
            AT1_MI_COPY32_ADDR(src_tex, primary_base + vram_offset, first_len);
        if (g_GxTexDmaNo != -1)
            MI_DmaCopy32Async(g_GxTexDmaNo, src_tex + first_len, secondary_base, byte_len - first_len, 0, 0);
        else
            AT1_MI_COPY32_ADDR(src_tex + first_len, secondary_base, byte_len - first_len);
        return;
    }
    if (g_GxTexDmaNo != -1)
        MI_DmaCopy32Async(g_GxTexDmaNo, src_tex, dst_addr, byte_len, 0, 0);
    else
        AT1_MI_COPY32_ADDR(src_tex, dst_addr, byte_len);
}
