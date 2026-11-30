// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x80, exact bytes and relocation targets.
int FUN_0205ffd0(int, int);
int FUN_020683d4(void);
void FUN_020683e8(int);
void FUN_020641ec(int);

extern unsigned short *DAT_overlay_15__0213e8dc;

void FUN_overlay_15__02133728(int aid) {
    if (FUN_0205ffd0(aid, 0) == 0) {
        unsigned short mask = ~(1 << aid);
        int irq = FUN_020683d4();
        DAT_overlay_15__0213e8dc[1] &= mask;
        DAT_overlay_15__0213e8dc[2] &= mask;
        DAT_overlay_15__0213e8dc[3] &= mask;
        DAT_overlay_15__0213e8dc[4] &= mask;
        DAT_overlay_15__0213e8dc[5] &= mask;
        DAT_overlay_15__0213e8dc[6] &= mask;
        FUN_020683e8(irq);
        FUN_020641ec(aid);
    } else {
        int irq = FUN_020683d4();
        DAT_overlay_15__0213e8dc[2] &= ~(1 << aid);
        DAT_overlay_15__0213e8dc[1] &= ~(1 << aid);
        FUN_020683e8(irq);
    }
}
