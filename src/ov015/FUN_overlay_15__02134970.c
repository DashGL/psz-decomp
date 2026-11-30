// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0xa0, exact bytes and relocation targets.
extern void FUN_020641b0(void);
extern unsigned char *DAT_overlay_15__0213e8e8;

int FUN_overlay_15__02134970(void) {
    unsigned char st = DAT_overlay_15__0213e8e8[0xa90];

    if (st == 1 || st == 0x14 || st == 0x17 || st == 0x1a || st == 0x1d) {
        DAT_overlay_15__0213e8e8[0xa90] = 0x22;
        DAT_overlay_15__0213e8e8[0xaac] = 0;
        return 1;
    }
    if (st == 4 || st == 5 || st == 6 || st == 0xd) {
        if (st == 4 && *(unsigned int *)(DAT_overlay_15__0213e8e8 + 0xa98) < 6) {
            return 0;
        }
        FUN_020641b0();
        DAT_overlay_15__0213e8e8[0xa90] = 0x10;
        DAT_overlay_15__0213e8e8[0xaac] = 2;
        return 1;
    }
    if ((unsigned char)(st + 0xf7) <= 1) {
        DAT_overlay_15__0213e8e8[0xa90] = 0x20;
        return 1;
    }
    if (st == 0xc) {
        DAT_overlay_15__0213e8e8[0xa90] = 0x22;
        return 1;
    }
    return 0;
}
