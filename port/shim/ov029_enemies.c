/* Native macOS port implementations for ov029 (Arca Plant enemies).
 * Implements the Ghidra-missed ov029 enemy factory (0x0219884c) and all 49
 * Ghidra-missed ov029 vtable slots (37 empty bx-lr + 12 non-trivial).
 * Total: 50 functions.
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef unsigned long long u64;
typedef signed long long   s64;

extern u8 g_ov029_mem[];
#define OV29_PTR(addr)  (g_ov029_mem + ((u32)(addr) - 0x02197f80u))
#define OV29_S32(addr)  (*(s32 *)OV29_PTR(addr))

/* ARM9 external globals & callees */
extern const s16 DAT_020ed83c[];
extern s32       DAT_020fc988;
extern u64       DAT_0211c844[3];

extern void  FUN_02035408(void *, u32, u32, u32);
extern s32   FUN_02036c34(void *);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern void  FUN_020445a8(void *, s32, s32);
extern void  FUN_02092654(s32 *, const s32 *);
extern void *FUN_020ba894(u32);
extern void  FUN_020bc5cc(u32 *, const u32 *, const void *);
extern void  FUN_020bc628(u32 *, const u32 *);

/* Banked src/ov029/ callees */
extern void *FUN_overlay_29__02198758(void *, u32, u32);
extern void  FUN_overlay_29__021989d4(void *, const s32 *, const s32 *);
extern u16   FUN_overlay_29__02198cf8(void *, const s32 *, u32, u32);
extern s32   FUN_overlay_29__02199170(void *, s32 *);
extern s32   FUN_overlay_29__02199bb8(void *);
extern void  FUN_overlay_29__02199db0(void *);
extern void  FUN_overlay_29__02199e50(void *);

/* Signed fx32 * fx32 with round-to-nearest (+0x800, >> 12), matching __ll_mul. */
static inline s32 ov29_fx_mul(s32 a, s32 b) {
    u64 prod = (u64)((s64)a * (s64)b + 0x800LL);
    return (s32)(prod >> 12);
}

/* =========================================================================
 * Enemy factory entry (DAT_020f24c0[37..39])
 * ========================================================================= */

void *FUN_overlay_29__0219884c(u32 owner, u32 kind) {
    void *p = FUN_020ba894(240u);
    if (p) {
        return FUN_overlay_29__02198758(p, owner, kind);
    }
    return p;
}

/* =========================================================================
 * 12 non-trivial ov029 state-machine vtable methods
 * ========================================================================= */

void FUN_overlay_29__02197f80(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u64 n;

    if (*(s32 *)(owner + 236) == 0) {
        *(s32 *)(owner + 236) = 1;
        FUN_02040c0c(owner, 0, 2, 0x1000, 0u);
    }
    n = DAT_0211c844[1] * DAT_0211c844[0] + DAT_0211c844[2];
    DAT_0211c844[0] = n;
    *(u32 *)(self + 12) = ((u32)(((n >> 32) * 51ull) >> 32) + 70u) << 12;
}

void FUN_overlay_29__021982fc(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx   = *(u8 **)(self + 8);
    s32 target[3];
    s32 step[3];
    u32 sc_idx;

    if (FUN_overlay_29__02199170(ctx, target) == 1) {
        u32 ang_off = 3u << 14;
        if (DAT_020fc988 < *(s32 *)(self + 12)) {
            s32 vel[3];
            s32 lead[3];
            s32 pos[3];
            s32 diff[3];
            s32 dt;
            s32 factor;
            u32 dist_sq;
            u32 thresh_sq;

            vel[0] = *(s32 *)(owner + 220);
            vel[1] = *(s32 *)(owner + 224);
            vel[2] = *(s32 *)(owner + 228);
            dt = FUN_02036c34(owner);
            FUN_02092654(vel, &dt);

            factor = OV29_S32(0x0219bbdcu);
            FUN_02035408(
                lead,
                (u32)ov29_fx_mul(vel[0], factor),
                (u32)ov29_fx_mul(vel[1], factor),
                (u32)ov29_fx_mul(vel[2], factor)
            );

            target[0] -= lead[0];
            target[1] -= lead[1];
            target[2] -= lead[2];

            pos[0] = *(s32 *)(owner + 56);
            pos[1] = *(s32 *)(owner + 60);
            pos[2] = *(s32 *)(owner + 64);
            FUN_02035408(
                diff,
                (u32)(target[0] - pos[0]),
                (u32)(target[1] - pos[1]),
                (u32)(target[2] - pos[2])
            );

            dist_sq = (u32)(ov29_fx_mul(diff[2], diff[2]) +
                            ov29_fx_mul(diff[0], diff[0]) +
                            ov29_fx_mul(diff[1], diff[1]));
            FUN_020bc5cc(
                &thresh_sq,
                (const u32 *)OV29_PTR(0x0219bbd8u),
                (const void *)OV29_PTR(0x0219bbd8u)
            );
            if ((s32)dist_sq > (s32)thresh_sq) {
                u32 dist;
                s32 diff_d;
                s32 span;

                FUN_020bc628(&dist, &dist_sq);
                diff_d = (s32)dist - OV29_S32(0x0219bbd8u);
                span = OV29_S32(0x0219bbd4u) - OV29_S32(0x0219bbd8u);
                if (diff_d > span) {
                    diff_d = span;
                }
                if (span != 0) {
                    s32 num = (s32)((u32)diff_d << 14);
                    s32 quot = (num == (-2147483647 - 1) && span == -1)
                                   ? (-2147483647 - 1)
                                   : (num / span);
                    ang_off = (u32)(u16)(ang_off + (u32)quot);
                }
            }
        }
        FUN_overlay_29__02198cf8(owner, target, 6u << 8, ang_off);
    }

    sc_idx = ((u32)*(u16 *)(owner + 68) >> 4) * 2u;
    step[0] = (s32)DAT_020ed83c[sc_idx];
    step[1] = 0;
    step[2] = (s32)DAT_020ed83c[sc_idx + 1u];
    FUN_02092654(step, (const s32 *)OV29_PTR(0x0219bbe0u));
    *(s32 *)(owner + 220) += step[0];
    *(s32 *)(owner + 224) += step[1];
    *(s32 *)(owner + 228) += step[2];

    if (DAT_020fc988 >= *(s32 *)(self + 12)) {
        if (*(s32 *)(owner + 236) == 1) {
            FUN_02040c0c(owner, 0, 5, 0x1000, 0u);
            *(s32 *)(owner + 236) = 0;
        } else if (FUN_02040d2c(owner, 0u)) {
            *(s32 *)(ctx + 76) = 0;
            FUN_02037924(ctx);
        }
    } else {
        FUN_overlay_29__021989d4(
            owner,
            (const s32 *)OV29_PTR(0x0219bbd0u),
            (const s32 *)OV29_PTR(0x0219bbccu)
        );
    }

    *(s32 *)(self + 12) -= FUN_02036c34(owner);
}

void FUN_overlay_29__021985fc(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 76) = 0;
}

void FUN_overlay_29__021991bc(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_29__02199c14(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_29__02199d80(u8 *self) {
    void *ctx   = *(void **)(self + 8);
    void *owner = *(void **)(self + 4);

    if (FUN_overlay_29__02199bb8(ctx) == 1) {
        FUN_overlay_29__02199e50(self);
    } else {
        FUN_overlay_29__02199db0(self);
    }
    *(s32 *)(self + 12) += FUN_02036c34(owner);
}

void FUN_overlay_29__0219a124(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 100) = 0;
}

void FUN_overlay_29__0219b484(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_29__0219b57c(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 84) = -1;
}

void FUN_overlay_29__0219b5c4(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 84) = -1;
}

void FUN_overlay_29__0219b61c(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 84) = -1;
}

void FUN_overlay_29__0219b830(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 84) = -1;
}

/* =========================================================================
 * 37 empty (bx lr) ov029 vtable methods
 * ========================================================================= */
void FUN_overlay_29__021981b8(void *self) { (void)self; }
void FUN_overlay_29__021981bc(void *self) { (void)self; }
void FUN_overlay_29__02198204(void *self) { (void)self; }
void FUN_overlay_29__02198208(void *self) { (void)self; }
void FUN_overlay_29__02198290(void *self) { (void)self; }
void FUN_overlay_29__02198294(void *self) { (void)self; }
void FUN_overlay_29__021985b0(void *self) { (void)self; }
void FUN_overlay_29__021985b4(void *self) { (void)self; }
void FUN_overlay_29__02198604(void *self) { (void)self; }
void FUN_overlay_29__02198718(void *self) { (void)self; }
void FUN_overlay_29__02198748(void *self) { (void)self; }
void FUN_overlay_29__021991cc(void *self) { (void)self; }
void FUN_overlay_29__021992ec(void *self) { (void)self; }
void FUN_overlay_29__02199c24(void *self) { (void)self; }
void FUN_overlay_29__02199d04(void *self) { (void)self; }
void FUN_overlay_29__02199d08(void *self) { (void)self; }
void FUN_overlay_29__02199dac(void *self) { (void)self; }
void FUN_overlay_29__0219a0e8(void *self) { (void)self; }
void FUN_overlay_29__0219a12c(void *self) { (void)self; }
void FUN_overlay_29__0219a1a0(void *self) { (void)self; }
void FUN_overlay_29__0219a1a4(void *self) { (void)self; }
void FUN_overlay_29__0219a2dc(void *self) { (void)self; }
void FUN_overlay_29__0219a2e0(void *self) { (void)self; }
void FUN_overlay_29__0219a4ac(void *self) { (void)self; }
void FUN_overlay_29__0219a4b0(void *self) { (void)self; }
void FUN_overlay_29__0219b494(void *self) { (void)self; }
void FUN_overlay_29__0219b4d0(void *self) { (void)self; }
void FUN_overlay_29__0219b4d4(void *self) { (void)self; }
void FUN_overlay_29__0219b53c(void *self) { (void)self; }
void FUN_overlay_29__0219b540(void *self) { (void)self; }
void FUN_overlay_29__0219b588(void *self) { (void)self; }
void FUN_overlay_29__0219b5d0(void *self) { (void)self; }
void FUN_overlay_29__0219b7f4(void *self) { (void)self; }
void FUN_overlay_29__0219b83c(void *self) { (void)self; }
void FUN_overlay_29__0219b860(void *self) { (void)self; }
void FUN_overlay_29__0219b864(void *self) { (void)self; }
void FUN_overlay_29__0219b868(void *self) { (void)self; }
