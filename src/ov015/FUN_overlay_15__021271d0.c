// flags: -O4,p
// Overlay 15 held-key highlight and repeat; reconstructed from USA ROM.
// check: 2.0/sp2p3 target=0x148 candidate=0x144 words=999 exact_bytes=999 bad_relocs=8
// near: ndiff=999/82 size=0x148 vers=2.0/sp2p3 next="match held-key loops, branch sharing and global-byte addressing"
extern unsigned char *DAT_overlay_15__0213e7e0;
extern const unsigned short DAT_overlay_15__0213a81c[], DAT_overlay_15__0213a13e[][2], DAT_overlay_15__0213a0ec[];
extern const unsigned short DAT_overlay_15__0213a114[][2], DAT_overlay_15__0213a0f4[], DAT_overlay_15__0213a11c[][2], DAT_overlay_15__0213a0f8[];
extern int FUN_overlay_15__02136a08(const unsigned short *);
extern void FUN_overlay_15__021363a4(const unsigned short *, const unsigned short *, unsigned short *);
extern void FUN_overlay_15__02127318(int);
extern void FUN_overlay_15__02132190(int);
void FUN_overlay_15__021271d0(void) {
    unsigned short rect[4];
    int i;
    if (!FUN_overlay_15__02136a08(DAT_overlay_15__0213a81c)) goto none;
    for (i = 0; i < 10; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__0213a13e[i], DAT_overlay_15__0213a0ec, rect);
        if (FUN_overlay_15__02136a08(rect)) {
            if ((signed char)DAT_overlay_15__0213e7e0[0x61] != i) goto none;
            FUN_overlay_15__02127318(i);
            goto reset;
        }
    }
    for (i = 0; i < 2; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__0213a114[i], DAT_overlay_15__0213a0f4, rect);
        if (FUN_overlay_15__02136a08(rect)) {
            if ((signed char)DAT_overlay_15__0213e7e0[0x61] != i + 10) goto none;
            FUN_overlay_15__02127318(i + 10);
            if (i != 0) goto reset;
            DAT_overlay_15__0213e7e0[0x65]++;
            if (DAT_overlay_15__0213e7e0[0x65] < 40) return;
            if (!DAT_overlay_15__0213e7e0[0x66]) {
                FUN_overlay_15__02132190(9);
                ((signed char *)DAT_overlay_15__0213e7e0)[0x61] = -1;
                return;
            }
            DAT_overlay_15__0213e7e0[0x60] = 16;
            DAT_overlay_15__0213e7e0[0x65] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__0213a11c[i], DAT_overlay_15__0213a0f8, rect);
        if (FUN_overlay_15__02136a08(rect)) {
            if ((signed char)DAT_overlay_15__0213e7e0[0x61] != i + 12) goto none;
            FUN_overlay_15__02127318(i + 12);
            goto reset;
        }
    }
none:
    FUN_overlay_15__02127318(-1);
reset:
    DAT_overlay_15__0213e7e0[0x65] = 0;
}
