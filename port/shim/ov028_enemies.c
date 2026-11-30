/* Native macOS port implementations for ov028 (Oblivion City Paru enemies).
 * Implements the Ghidra-missed ov028 enemy factory (0x0219808c), constructor
 * (0x02197f80), and all 61 Ghidra-missed ov028 vtable slots (49 empty bx-lr +
 * 12 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;

extern u8 g_ov028_mem[];
#define OV28_PTR(addr)  (g_ov028_mem + ((u32)(addr) - 0x02197f80u))

/* ARM9 external globals & callees */
extern s32   DAT_020fc958[3];
extern void *FUN_020352dc(void *, u32, u32);
extern void  FUN_02037924(void *);
extern s32   FUN_02040d44(void *, s32);
extern void  FUN_02043ea4(void *, s32, s32);
extern void  FUN_02044570(void *, s32, s32);
extern void  FUN_020445a8(void *, s32, s32);
extern void *FUN_020ba894(u32);

/* Banked src/ov028/ callees */
extern void  FUN_overlay_28__0219a208(void *, const s32 *);

static inline void copy_vec3(void *dst, const void *src) {
    s32 *d = (s32 *)dst;
    const s32 *s = (const s32 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

/* =========================================================================
 * Enemy factory (DAT_020f24c0) + constructor (02197f80)
 * ========================================================================= */

void *FUN_overlay_28__02197f80(u8 *self, u32 owner, u32 kind) {
    FUN_020352dc(self, owner, kind);
    *(void **)self = OV28_PTR(0x0219bea4u);
    copy_vec3(self + 212, DAT_020fc958);
    *(s32 *)(self + 224) = -1;
    *(s32 *)(self + 228) = -1;
    copy_vec3(self + 232, DAT_020fc958);
    copy_vec3(self + 244, DAT_020fc958);
    copy_vec3(self + 256, DAT_020fc958);
    copy_vec3(self + 268, DAT_020fc958);
    *(s32 *)(self + 280) = 0;
    *(s32 *)(self + 284) = 0;
    *(s32 *)(self + 288) = 0;
    *(s32 *)(self + 292) = 0;
    return self;
}

void *FUN_overlay_28__0219808c(u32 owner, u32 kind) {
    void *p = FUN_020ba894(296u);
    if (p) {
        return FUN_overlay_28__02197f80((u8 *)p, owner, kind);
    }
    return p;
}

/* =========================================================================
 * 12 non-trivial ov028 state-machine vtable methods
 * ========================================================================= */

void FUN_overlay_28__02198c70(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_28__02198efc(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_28__02198f80(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_28__02199004(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_28__02199048(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = 0;
}

void FUN_overlay_28__02199a30(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_28__02199d14(u8 *self) {
    FUN_02043ea4(*(void **)(self + 4), 1, 0);
}

void FUN_overlay_28__0219a72c(u8 *self) {
    FUN_02044570(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_28__0219a80c(u8 *self) {
    void *owner = *(void **)(self + 4);
    FUN_overlay_28__0219a208(owner, (const s32 *)(self + 12));
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_28__0219a830(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 72) = -1;
}

void FUN_overlay_28__0219b5ec(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_28__0219b94c(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(s32 *)(ctx + 80) = -1;
    *(s32 *)(ctx + 92) = 0;
}

/* =========================================================================
 * 49 empty (bx lr) ov028 vtable methods
 * ========================================================================= */
void FUN_overlay_28__02198c80(void *self) { (void)self; }
void FUN_overlay_28__02198dd8(void *self) { (void)self; }
void FUN_overlay_28__02198ddc(void *self) { (void)self; }
void FUN_overlay_28__02198e18(void *self) { (void)self; }
void FUN_overlay_28__02198e1c(void *self) { (void)self; }
void FUN_overlay_28__02198ebc(void *self) { (void)self; }
void FUN_overlay_28__02198ec0(void *self) { (void)self; }
void FUN_overlay_28__02198f04(void *self) { (void)self; }
void FUN_overlay_28__02198f88(void *self) { (void)self; }
void FUN_overlay_28__0219900c(void *self) { (void)self; }
void FUN_overlay_28__02199050(void *self) { (void)self; }
void FUN_overlay_28__0219908c(void *self) { (void)self; }
void FUN_overlay_28__02199090(void *self) { (void)self; }
void FUN_overlay_28__02199a40(void *self) { (void)self; }
void FUN_overlay_28__02199ca4(void *self) { (void)self; }
void FUN_overlay_28__02199ca8(void *self) { (void)self; }
void FUN_overlay_28__02199d24(void *self) { (void)self; }
void FUN_overlay_28__02199e38(void *self) { (void)self; }
void FUN_overlay_28__02199e3c(void *self) { (void)self; }
void FUN_overlay_28__02199e78(void *self) { (void)self; }
void FUN_overlay_28__02199e7c(void *self) { (void)self; }
void FUN_overlay_28__02199f08(void *self) { (void)self; }
void FUN_overlay_28__02199f0c(void *self) { (void)self; }
void FUN_overlay_28__02199f68(void *self) { (void)self; }
void FUN_overlay_28__02199f6c(void *self) { (void)self; }
void FUN_overlay_28__0219a108(void *self) { (void)self; }
void FUN_overlay_28__0219a10c(void *self) { (void)self; }
void FUN_overlay_28__0219a73c(void *self) { (void)self; }
void FUN_overlay_28__0219a83c(void *self) { (void)self; }
void FUN_overlay_28__0219a878(void *self) { (void)self; }
void FUN_overlay_28__0219a87c(void *self) { (void)self; }
void FUN_overlay_28__0219a910(void *self) { (void)self; }
void FUN_overlay_28__0219a914(void *self) { (void)self; }
void FUN_overlay_28__0219a9bc(void *self) { (void)self; }
void FUN_overlay_28__0219a9c0(void *self) { (void)self; }
void FUN_overlay_28__0219aa9c(void *self) { (void)self; }
void FUN_overlay_28__0219aaa0(void *self) { (void)self; }
void FUN_overlay_28__0219b5fc(void *self) { (void)self; }
void FUN_overlay_28__0219b788(void *self) { (void)self; }
void FUN_overlay_28__0219b78c(void *self) { (void)self; }
void FUN_overlay_28__0219b7c8(void *self) { (void)self; }
void FUN_overlay_28__0219b7cc(void *self) { (void)self; }
void FUN_overlay_28__0219b834(void *self) { (void)self; }
void FUN_overlay_28__0219b838(void *self) { (void)self; }
void FUN_overlay_28__0219b95c(void *self) { (void)self; }
void FUN_overlay_28__0219b9c8(void *self) { (void)self; }
void FUN_overlay_28__0219b9cc(void *self) { (void)self; }
void FUN_overlay_28__0219bb3c(void *self) { (void)self; }
void FUN_overlay_28__0219bb40(void *self) { (void)self; }
