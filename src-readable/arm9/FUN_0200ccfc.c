// FUN_0200ccfc - readable. matched: src/arm9/FUN_0200ccfc.c
/* Configure main/sub 2D BG layers, priorities, 3D engine registers, VBlank IRQ handler, and clear VRAM. */
#include "psz_arm9_final_a.h"

void FaDisplay_Configure2D3D(void)
{
    FA_REG_POWCNT1 = FA_REG_POWCNT1 | FA_POWCNT1_MAIN_TOP_BIT;
    FaGx_SetMasterBright();
    FaGxs_SetMasterBright(1);
    FaGx_SetGraphicsMode(1, 0, 1);
    FaGx_SetBankForLCDC(0);
    FA_REG_DISPCNT_MAIN = (FA_REG_DISPCNT_MAIN & 0xffcfffefu) | 0x10u;
    FA_REG_DISPCNT_SUB = (FA_REG_DISPCNT_SUB & 0xffcfffefu) | 0x200010u;
    FA_REG_DISPCNT_SUB = FA_REG_DISPCNT_SUB & 0xff7fffffu;
    FA_REG_DISPCNT_MAIN = (FA_REG_DISPCNT_MAIN & 0xffffe0ffu) | 0x1300u;
    FA_REG_DISPCNT_SUB = (FA_REG_DISPCNT_SUB & 0xffffe0ffu) | 0x1b00u;
    FA_REG_DISPCNT_MAIN = FA_REG_DISPCNT_MAIN & 0xf8ffffffu;
    FA_REG_DISPCNT_MAIN = FA_REG_DISPCNT_MAIN & 0xc7ffffffu;
    FA_REG_BG1CNT_MAIN = (FA_REG_BG1CNT_MAIN & 0x43u) | 0x84u;
    FA_REG_BG0CNT_SUB = (FA_REG_BG0CNT_SUB & 0x43u) | 0x80u;
    FA_REG_BG1CNT_SUB = (FA_REG_BG1CNT_SUB & 0x43u) | 0x208u;
    FA_REG_BG3CNT_SUB = (FA_REG_BG3CNT_SUB & 0x43u) | 0x1094u;
    FaG2_SetMainBg0Priority(1);
    FaG2_SetMainBg1Priority(0);
    FaG2_SetMainBg3Priority(3);
    FaG2S_SetSubBg0Priority(2);
    FaG2S_SetSubBg1Priority(1);
    FaG2S_SetSubBg2Priority(0);
    FaG2S_SetSubBg3Priority(3);
    FA_REG_DISP3DCNT = (FA_REG_DISP3DCNT & 0xffffcffdu) | 2u;
    FaDisplay_Set3DFogEnable(1);
    FA_REG_BLDCNT_MAIN = 0;
    FA_REG_GX_SWAP_BUFFERS = 2;
    FA_REG_DISP3DCNT = FA_REG_DISP3DCNT & 0xcffbu;
    FA_REG_DISP3DCNT = (FA_REG_DISP3DCNT & 0xffffcfffu) | 8u;
    FA_REG_GX_VIEWPORT = 0xbfff0000u;
    FaDisplay_Set3DFogEnable(1);
    FaOs_SetIrqFunction(1, FaApp_VBlankIrqHandler);
    FaOs_EnableIrqMask(1);
    FA_REG_IME;
    FA_REG_IME = 1;
    FaGx_VBlankIntr(1);
    FaDisplay_ClearVramOamPal();
}
