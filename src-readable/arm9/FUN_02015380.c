// FUN_02015380 - readable. matched: src/arm9/FUN_02015380.c
/* Resolve the hardware extended-palette slot index for a BG layer based on its BGCNT slot bit. */
#include <psz_sdk_arm_v2.h>

u32 NNSi_G2dBGGetExtPlttSlot(u32 bg_id)
{
    u32 reg_ofs = g_NnsG2dBGExtPlttRegOfs[bg_id];

    if (reg_ofs && (NNS_V2_REG_MAIN_BGCNT_AT(reg_ofs) & NNS_G2D_BG_EXTPLTT_SLOT_BIT))
        bg_id += 2;
    return bg_id;
}
