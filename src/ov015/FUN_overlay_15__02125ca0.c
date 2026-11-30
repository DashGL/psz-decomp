// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x13c, exact bytes and relocation targets.
// Overlay 15 first keyboard touch selection; reconstructed from USA ROM.
// check: 2.0/sp2p3 target=0x13c candidate=0x13c words=0 exact_bytes=0 bad_relocs=0
extern unsigned char *DAT_overlay_15__0213e7dc;
extern const unsigned short DAT_overlay_15__0213a81c[], DAT_overlay_15__02139e68[][2], DAT_overlay_15__02139e2c[];
extern const unsigned short DAT_overlay_15__02139e48[][2], DAT_overlay_15__02139e58[][2];
extern const unsigned short DAT_overlay_15__02139e40[][2], DAT_overlay_15__02139e28[];
extern const int DAT_overlay_15__0213ac10[];
extern int FUN_overlay_15__02136a68(const unsigned short *);
extern void FUN_overlay_15__021363a4(const unsigned short *, const unsigned short *, unsigned short *);
extern void FUN_overlay_15__02132190(int);
void FUN_overlay_15__02125ca0(void) {
    unsigned short rect[4];
    int i;
    if (!FUN_overlay_15__02136a68(DAT_overlay_15__0213a81c)) return;
    ((signed char *)DAT_overlay_15__0213e7dc)[0x11e]=-1;
    for (i = 0; i < 47; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__02139e68[i], DAT_overlay_15__02139e2c, rect);
        if (FUN_overlay_15__02136a68(rect)) {
            if (!DAT_overlay_15__0213e7dc[0x124]) { FUN_overlay_15__02132190(9); return; }
            FUN_overlay_15__02132190(0);
            DAT_overlay_15__0213e7dc[0x11e] = i;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__02139e48[i], DAT_overlay_15__02139e58[i], rect);
        if (FUN_overlay_15__02136a68(rect)) {
            if ((i == 3 && !DAT_overlay_15__0213e7dc[0x123]) || (i == 2 && !DAT_overlay_15__0213e7dc[0x124])) {
                FUN_overlay_15__02132190(9); return;
            }
            FUN_overlay_15__02132190(DAT_overlay_15__0213ac10[i]);
            DAT_overlay_15__0213e7dc[0x11e] = i + 47;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__02139e40[i], DAT_overlay_15__02139e28, rect);
        if (FUN_overlay_15__02136a68(rect)) {
            FUN_overlay_15__02132190(0);
            DAT_overlay_15__0213e7dc[0x11e] = i + 51;
            return;
        }
    }
}
