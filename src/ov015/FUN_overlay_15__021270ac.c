// FUN_overlay_15__021270ac @ 0x021270ac (0x124, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch52.json; original draft retained for referenced provenance.
// Overlay 15 touch-release keyboard dispatch; reconstructed from USA ROM.
// check: 2.0/sp2p3 target=0x124 candidate=0x124 words=0 exact_bytes=0 bad_relocs=0
extern unsigned char *DAT_overlay_15__0213e7e0;
extern const unsigned short DAT_overlay_15__0213a81c[], DAT_overlay_15__0213a13e[][2], DAT_overlay_15__0213a0ec[];
extern const unsigned short DAT_overlay_15__0213a114[][2], DAT_overlay_15__0213a0f4[], DAT_overlay_15__0213a11c[][2], DAT_overlay_15__0213a0f8[];
extern const unsigned char DAT_overlay_15__0213a1d8[], DAT_overlay_15__0213a0e8[], DAT_overlay_15__0213a0e4[];
extern int FUN_overlay_15__02136b28(const unsigned short *);
extern void FUN_overlay_15__021363a4(const unsigned short *, const unsigned short *, unsigned short *);
extern void FUN_overlay_15__02127674(void);
void FUN_overlay_15__021270ac(void) {
    unsigned short rect[4];
    int i;
    DAT_overlay_15__0213e7e0[0x60] = 0;
    if (!FUN_overlay_15__02136b28(DAT_overlay_15__0213a81c)) return;
    for (i = 0; i < 10; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__0213a13e[i], DAT_overlay_15__0213a0ec, rect);
        if (FUN_overlay_15__02136b28(rect)) {
            if ((signed char)DAT_overlay_15__0213e7e0[0x61] != i) return;
            DAT_overlay_15__0213e7e0[0x60] = DAT_overlay_15__0213a1d8[i];
            DAT_overlay_15__0213e7e0[0x63] = i;
            FUN_overlay_15__02127674();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__0213a114[i], DAT_overlay_15__0213a0f4, rect);
        if (FUN_overlay_15__02136b28(rect)) {
            if ((signed char)DAT_overlay_15__0213e7e0[0x61] != i + 10) return;
            DAT_overlay_15__0213e7e0[0x60] = DAT_overlay_15__0213a0e8[i];
            DAT_overlay_15__0213e7e0[0x63] = i + 10;
            FUN_overlay_15__02127674();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        FUN_overlay_15__021363a4(DAT_overlay_15__0213a11c[i], DAT_overlay_15__0213a0f8, rect);
        if (FUN_overlay_15__02136b28(rect)) {
            if ((signed char)DAT_overlay_15__0213e7e0[0x61] != i + 12) return;
            DAT_overlay_15__0213e7e0[0x60] = DAT_overlay_15__0213a0e4[i];
            DAT_overlay_15__0213e7e0[0x63] = i + 12;
            FUN_overlay_15__02127674();
            return;
        }
    }
}
