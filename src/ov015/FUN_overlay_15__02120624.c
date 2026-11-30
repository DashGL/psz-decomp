// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x58, exact bytes and relocation targets.
extern volatile int DAT_021070a4;
extern unsigned char DAT_overlay_15__0213a84c[];
unsigned int FUN_overlay_15__02120774(int);
int FUN_020284ac(void *);
void FUN_02066c68(int);

extern unsigned int DAT_overlay_15__0213a844[];

int FUN_overlay_15__02120624(int a, int b, int c) {
    DAT_overlay_15__0213a844[6] = FUN_overlay_15__02120774(a);
    DAT_overlay_15__0213a844[7] = FUN_overlay_15__02120774(b);
    DAT_overlay_15__0213a844[8] = FUN_overlay_15__02120774(c);
    if (FUN_020284ac((void *)((unsigned int)DAT_overlay_15__0213a84c)) < 0) {
        return -1;
    }
    while (DAT_021070a4 == 0) {
        FUN_02066c68(100);
    }
    return 0;
}
