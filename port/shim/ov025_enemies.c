/* Native macOS port implementations for ov025 (Ozette Wetlands enemies:
 * Porel/Pomarr, Froutang/Froutang-variant, Hypao/Vespao).
 * Implements the Ghidra-missed ov025 enemy factory (0x0219992c) and all 43
 * Ghidra-missed ov025 vtable slots (34 empty bx-lr + 9 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;

/* ARM9 external callees & globals */
extern s32   DAT_020fc988;
extern s32   FUN_02036c34(void *);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern void  FUN_020445a8(void *, s32, s32);
extern void *FUN_020ba894(u32);

/* Banked src/ov025/ callees */
extern u16   FUN_overlay_25__02198520(void *, const s32 *, u32, u32);
extern s32   FUN_overlay_25__0219893c(void *, s32 *);
extern void  FUN_overlay_25__02198e7c(void *);
extern void *FUN_overlay_25__02199828(void *, u32, u32);

/* =========================================================================
 * Enemy factory entry (DAT_020f24c0[9..10])
 * ========================================================================= */

void *FUN_overlay_25__0219992c(u32 a, u32 b) {
    void *p = FUN_020ba894(288u);
    if (p) {
        return FUN_overlay_25__02199828(p, a, b);
    }
    return p;
}

/* =========================================================================
 * 9 non-trivial ov025 state-machine vtable methods
 * ========================================================================= */

void FUN_overlay_25__02197f80(u8 *self) {
    FUN_02040c0c(*(void **)(self + 4), 0, 5, 0x1000, 0u);
}

void FUN_overlay_25__02198274(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx   = *(u8 **)(self + 8);
    s32 vec[3];

    if (FUN_overlay_25__0219893c(ctx, vec) == 1) {
        FUN_overlay_25__02198520(owner, vec, 6u << 6, 0u);
    }
    if (DAT_020fc988 >= *(s32 *)(self + 12)) {
        *(s32 *)(ctx + 72) = 2;
        FUN_02037924(ctx);
    }
    *(s32 *)(self + 12) -= FUN_02036c34(owner);
}

void FUN_overlay_25__0219931c(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_25__02199690(u8 *self) {
    void *owner = *(void **)(self + 4);
    u8 *ctx = *(u8 **)(self + 8);
    *(s32 *)(ctx + 88) = 0;
    FUN_overlay_25__02198e7c(owner);
}

void FUN_overlay_25__0219a450(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_25__0219a820(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_25__0219a8a4(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_25__0219a8e8(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_25__0219a96c(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

/* =========================================================================
 * 34 empty (bx lr) ov025 vtable methods
 * ========================================================================= */
void FUN_overlay_25__02197fac(void *self) { (void)self; }
void FUN_overlay_25__02197fb0(void *self) { (void)self; }
void FUN_overlay_25__0219803c(void *self) { (void)self; }
void FUN_overlay_25__02198040(void *self) { (void)self; }
void FUN_overlay_25__02198210(void *self) { (void)self; }
void FUN_overlay_25__02198214(void *self) { (void)self; }
void FUN_overlay_25__021982cc(void *self) { (void)self; }
void FUN_overlay_25__021982d0(void *self) { (void)self; }
void FUN_overlay_25__02198a2c(void *self) { (void)self; }
void FUN_overlay_25__02198ad4(void *self) { (void)self; }
void FUN_overlay_25__02198ad8(void *self) { (void)self; }
void FUN_overlay_25__02198b4c(void *self) { (void)self; }
void FUN_overlay_25__02198b50(void *self) { (void)self; }
void FUN_overlay_25__0219932c(void *self) { (void)self; }
void FUN_overlay_25__02199538(void *self) { (void)self; }
void FUN_overlay_25__0219953c(void *self) { (void)self; }
void FUN_overlay_25__02199578(void *self) { (void)self; }
void FUN_overlay_25__0219957c(void *self) { (void)self; }
void FUN_overlay_25__02199608(void *self) { (void)self; }
void FUN_overlay_25__0219960c(void *self) { (void)self; }
void FUN_overlay_25__021996a4(void *self) { (void)self; }
void FUN_overlay_25__02199814(void *self) { (void)self; }
void FUN_overlay_25__02199818(void *self) { (void)self; }
void FUN_overlay_25__0219a460(void *self) { (void)self; }
void FUN_overlay_25__0219a6fc(void *self) { (void)self; }
void FUN_overlay_25__0219a700(void *self) { (void)self; }
void FUN_overlay_25__0219a73c(void *self) { (void)self; }
void FUN_overlay_25__0219a740(void *self) { (void)self; }
void FUN_overlay_25__0219a7e0(void *self) { (void)self; }
void FUN_overlay_25__0219a7e4(void *self) { (void)self; }
void FUN_overlay_25__0219a828(void *self) { (void)self; }
void FUN_overlay_25__0219a8ac(void *self) { (void)self; }
void FUN_overlay_25__0219a8f0(void *self) { (void)self; }
void FUN_overlay_25__0219a974(void *self) { (void)self; }
