/* Native port implementations for ov024 (Gurhacia Valley enemies).
 *
 * Implements all 79 missing ov024 state-machine vtable functions:
 * - 57 empty (bx lr) vtable slots (slots 1/2/3 of 5-entry state vtables)
 * - 22 non-trivial state-machine update/exit vtable slots
 *
 * Existing banked src/ov024/ and src/arm9/ functions are declared extern
 * with exact wasm32-verified signatures and not redefined.
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef unsigned long long u64;
typedef signed long long   s64;

extern u8 g_ov024_mem[];
extern u8 g_arm9_mem[];

#define OV24_PTR(addr) (g_ov024_mem + ((u32)(addr) - 0x02197f80u))
#define ARM9_PTR(addr) (g_arm9_mem + ((u32)(addr) - 0x02000000u))
#define ARM9_U32(addr) (*(u32 *)ARM9_PTR(addr))

/* ARM9 external callees (signatures verified against port/build/obj/ and src/arm9/) */
extern void  FUN_02035408(void *, u32, u32, u32);
extern s32   FUN_02036c34(void *);
extern void  FUN_02036f08(void *, u32);
extern int   FUN_02036f7c(void *, void *);
extern void  FUN_02036fa8(void *, const s32 *);
extern int   FUN_020370b8(void *, void *, void *);
extern void  FUN_02037924(void *);
extern int   FUN_02040d2c(void *, u32);
extern int   FUN_02040d44(void *, int);
extern int   FUN_02041474(void *, int);
extern void  FUN_02043ea4(void *, int, int);
extern void  FUN_020445a8(void *, int, int);
extern s32   FUN_0205c7ac(const s32 *, const s32 *);
extern void  FUN_0205c8cc(const s32 *, s32 *);
extern s32   FUN_02072650(void *, int, int, int);
extern void  FUN_02072750(void *, int, const void *);
extern int   FUN_02075090(void *);
extern int   FUN_020865fc(void *);
extern void *FUN_02091cc0(void *, const s32 *, const s32 *);
extern void  FUN_02092654(s32 *, const s32 *);
extern void  FUN_020bbfbc(s32 *, int);

/* Existing banked src/ov024/ callees (signatures verified against port/build/obj/ and src/ov024/) */
extern void  FUN_overlay_24__02198fbc(void *, const s32 *, s32, u32);
extern void  FUN_overlay_24__021990a0(void *, const void *);
extern void  FUN_overlay_24__02199670(void *);
extern void  FUN_overlay_24__021997d4(void *, s32);
extern int   FUN_overlay_24__02199804(void *, void *);
extern void  FUN_overlay_24__0219a2e8(void *, const s32 *);
extern void  FUN_overlay_24__0219a328(void *, const void *);
extern void  FUN_overlay_24__0219ab90(void *, const void *);
extern void  FUN_overlay_24__0219abd0(void *, const void *);
extern int   FUN_overlay_24__0219abf4(void *);
extern void  FUN_overlay_24__0219b5ec(void *, const void *);
extern void  FUN_overlay_24__0219b62c(void *, const void *);
extern int   FUN_overlay_24__0219b650(void *);

/* Signed fx32 * fx32 with round-to-nearest (+0x800, >> 12), matching __ll_mul (0x0200a380). */
static s32 ov24_fx_mul(s32 a, s32 b) {
    u64 prod = (u64)((s64)a * (s64)b + 0x800LL);
    return (s32)(prod >> 12);
}

/* =========================================================================
 * 57 empty (bx lr) vtable slot functions
 * ========================================================================= */

void FUN_overlay_24__02198454(void *self) { (void)self; }
void FUN_overlay_24__021985fc(void *self) { (void)self; }
void FUN_overlay_24__02198670(void *self) { (void)self; }
void FUN_overlay_24__021986ac(void *self) { (void)self; }
void FUN_overlay_24__021986b0(void *self) { (void)self; }
void FUN_overlay_24__0219873c(void *self) { (void)self; }
void FUN_overlay_24__02198740(void *self) { (void)self; }
void FUN_overlay_24__02198940(void *self) { (void)self; }
void FUN_overlay_24__021989b4(void *self) { (void)self; }
void FUN_overlay_24__02198b3c(void *self) { (void)self; }
void FUN_overlay_24__02198b40(void *self) { (void)self; }
void FUN_overlay_24__02198d6c(void *self) { (void)self; }
void FUN_overlay_24__02198d70(void *self) { (void)self; }
void FUN_overlay_24__02199a04(void *self) { (void)self; }
void FUN_overlay_24__02199c08(void *self) { (void)self; }
void FUN_overlay_24__02199c0c(void *self) { (void)self; }
void FUN_overlay_24__02199c84(void *self) { (void)self; }
void FUN_overlay_24__02199c88(void *self) { (void)self; }
void FUN_overlay_24__02199cc4(void *self) { (void)self; }
void FUN_overlay_24__02199cc8(void *self) { (void)self; }
void FUN_overlay_24__02199d50(void *self) { (void)self; }
void FUN_overlay_24__02199d54(void *self) { (void)self; }
void FUN_overlay_24__02199e44(void *self) { (void)self; }
void FUN_overlay_24__0219a08c(void *self) { (void)self; }
void FUN_overlay_24__0219a0b0(void *self) { (void)self; }
void FUN_overlay_24__0219a0b4(void *self) { (void)self; }
void FUN_overlay_24__0219a0b8(void *self) { (void)self; }
void FUN_overlay_24__0219a258(void *self) { (void)self; }
void FUN_overlay_24__0219a25c(void *self) { (void)self; }
void FUN_overlay_24__0219a8f0(void *self) { (void)self; }
void FUN_overlay_24__0219a9fc(void *self) { (void)self; }
void FUN_overlay_24__0219aa38(void *self) { (void)self; }
void FUN_overlay_24__0219aa3c(void *self) { (void)self; }
void FUN_overlay_24__0219aac8(void *self) { (void)self; }
void FUN_overlay_24__0219aacc(void *self) { (void)self; }
void FUN_overlay_24__0219ab08(void *self) { (void)self; }
void FUN_overlay_24__0219ab0c(void *self) { (void)self; }
void FUN_overlay_24__0219af7c(void *self) { (void)self; }
void FUN_overlay_24__0219b054(void *self) { (void)self; }
void FUN_overlay_24__0219b090(void *self) { (void)self; }
void FUN_overlay_24__0219b094(void *self) { (void)self; }
void FUN_overlay_24__0219b1d8(void *self) { (void)self; }
void FUN_overlay_24__0219b1dc(void *self) { (void)self; }
void FUN_overlay_24__0219b3a8(void *self) { (void)self; }
void FUN_overlay_24__0219b3ac(void *self) { (void)self; }
void FUN_overlay_24__0219b564(void *self) { (void)self; }
void FUN_overlay_24__0219b568(void *self) { (void)self; }
void FUN_overlay_24__0219bc14(void *self) { (void)self; }
void FUN_overlay_24__0219bd34(void *self) { (void)self; }
void FUN_overlay_24__0219bd38(void *self) { (void)self; }
void FUN_overlay_24__0219be14(void *self) { (void)self; }
void FUN_overlay_24__0219be50(void *self) { (void)self; }
void FUN_overlay_24__0219be54(void *self) { (void)self; }
void FUN_overlay_24__0219bee0(void *self) { (void)self; }
void FUN_overlay_24__0219bee4(void *self) { (void)self; }
void FUN_overlay_24__0219bf3c(void *self) { (void)self; }
void FUN_overlay_24__0219bf40(void *self) { (void)self; }

/* =========================================================================
 * 22 non-trivial state-machine vtable functions
 * ========================================================================= */

/* 0x02198444 (vt@0x0219c26c[2], state exit) */
void FUN_overlay_24__02198444(u8 *self) {
    FUN_020445a8(*(void **)(self + 0x04), 0, 1);
}

/* 0x021985f4 (vt@0x0219c28c[2], state exit) */
void FUN_overlay_24__021985f4(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x54) = 3u;
}

/* 0x02198668 (vt@0x0219c2a8[2], state exit) */
void FUN_overlay_24__02198668(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x54) = 0u;
}

/* 0x02198938 (vt@0x0219c310[2], state exit) */
void FUN_overlay_24__02198938(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x54) = 5u;
}

/* 0x021989ac (vt@0x0219c32c[2], state exit) */
void FUN_overlay_24__021989ac(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x54) = 1u;
}

/* 0x021999b8 (vt@0x0219c480[1], state update) */
void FUN_overlay_24__021999b8(u8 *self) {
    void *owner = *(void **)(self + 0x04);
    if (FUN_02040d2c(owner, 0u) != 0) {
        void *ctx = *(void **)(self + 0x08);
        FUN_02037924(ctx);
        FUN_overlay_24__021997d4(ctx, 0x0000f000);
        return;
    }
    if ((*(s32 *)(self + 0x0c))-- > 0) {
        FUN_overlay_24__021990a0(owner, self + 0x10);
    }
}

/* 0x021999f4 (vt@0x0219c480[2], state exit) */
void FUN_overlay_24__021999f4(u8 *self) {
    FUN_020445a8(*(void **)(self + 0x04), 0, 1);
}

/* 0x02199e7c (vt@0x0219c538[1], state update) */
void FUN_overlay_24__02199e7c(u8 *self) {
    u8 *owner = *(u8 **)(self + 0x04);
    u8 *ctx = *(u8 **)(self + 0x08);
    s32 target_pos[3];
    s32 origin[3];
    u8 query[0x20];
    s32 dir_vec[3];
    u32 fx_pos[3];
    u16 yaw;
    s32 speed;
    s32 move_speed;
    u32 turn_rate;
    const s16 *sincos;
    u32 sc_idx;
    s32 fx_scale;

    if (FUN_overlay_24__02199804(ctx, target_pos) == 0) {
        FUN_02037924(ctx);
        return;
    }

    origin[0] = *(s32 *)(owner + 0x38);
    origin[1] = *(s32 *)(owner + 0x3c);
    origin[2] = *(s32 *)(owner + 0x40);
    yaw = *(u16 *)(owner + 0x44);
    speed = FUN_02036c34(owner);

    if (*(s32 *)(self + 0x0c) > (0x5a << 10)) {
        FUN_overlay_24__02199670(query);
        *(s32 *)(query + 0x0c) = origin[0];
        *(s32 *)(query + 0x10) = origin[1];
        *(s32 *)(query + 0x14) = origin[2];
        *(u16 *)(query + 0x18) = yaw;
        *(u16 *)(query + 0x1a) = (u16)(1u << 12);
        *(u32 *)(query + 0x08) = 0x19u << 12;
        *(u32 *)(query + 0x1c) |= 4u;
        *(u32 *)(query + 0x1c) |= 2u;
        *(u32 *)(query + 0x00) = *(u32 *)(ctx + 0x38);
        if (FUN_020865fc(query) != 0) {
            FUN_02037924(ctx);
            *(u32 *)(ctx + 0x4c) = 0u;
        }

        FUN_overlay_24__02199670(query);
        *(s32 *)(query + 0x0c) = origin[0];
        *(s32 *)(query + 0x10) = origin[1];
        *(s32 *)(query + 0x14) = origin[2];
        *(u16 *)(query + 0x18) = (u16)(yaw + 0x8000u);
        *(u16 *)(query + 0x1a) = 0x4000u;
        *(u32 *)(query + 0x1c) |= 4u;
        *(u32 *)(query + 0x00) = *(u32 *)(ctx + 0x38);
        if (FUN_020865fc(query) != 0) {
            FUN_02037924(ctx);
            FUN_overlay_24__021997d4(ctx, 0x0000f000);
        }

        if (*(s32 *)(self + 0x0c) > (0x2d << 14)) {
            FUN_02037924(ctx);
            FUN_overlay_24__021997d4(ctx, 0x0000f000);
        }
    }

    move_speed = ov24_fx_mul(speed, 0x400);
    turn_rate = (u16)ov24_fx_mul(speed, 0x111);
    FUN_overlay_24__02198fbc(owner, target_pos, move_speed, turn_rate);

    if (*(u32 *)(self + 0x10) == ARM9_U32(0x020ed0a0u)) {
        *(s32 *)(self + 0x10) = FUN_02072650(owner, 5, 0, 0);
    }

    sincos = (const s16 *)ARM9_PTR(0x020ed83cu);
    sc_idx = ((u32)yaw >> 4) * 2u;
    dir_vec[0] = (s32)sincos[sc_idx];
    dir_vec[1] = 0;
    dir_vec[2] = (s32)sincos[sc_idx + 1u];
    fx_scale = 0x2000;
    FUN_02092654(dir_vec, &fx_scale);

    FUN_02035408(
        fx_pos,
        (u32)(origin[0] + dir_vec[0]),
        (u32)(origin[1] + dir_vec[1]),
        (u32)(origin[2] + dir_vec[2])
    );
    FUN_02072750(owner, *(s32 *)(self + 0x10), fx_pos);
    *(s32 *)(self + 0x0c) += speed;
}

/* 0x0219a110 (vt@0x0219c578[1], state update) */
void FUN_overlay_24__0219a110(u8 *self) {
    u8 *owner = *(u8 **)(self + 0x04);
    u8 *ctx = *(u8 **)(self + 0x08);
    s32 to_tgt[3];
    s32 fwd[3];
    s32 side[3];
    s32 step[3];
    s32 side_dot;
    u32 delta;
    u32 new_yaw;
    s32 tgt_dot;
    s32 step_dot;
    s32 scale;

    if (FUN_020370b8(owner, *(void **)(ctx + 0x48), to_tgt) == 0) {
        FUN_02037924(ctx);
        return;
    }

    if (to_tgt[0] != 0 || to_tgt[1] != 0 || to_tgt[2] != 0) {
        FUN_0205c8cc(to_tgt, to_tgt);
    }

    FUN_02036f7c(owner, fwd);
    side[0] = fwd[0];
    side[1] = fwd[1];
    side[2] = fwd[2];
    FUN_020bbfbc(side, 0x4000);

    side_dot = FUN_0205c7ac(side, to_tgt);
    delta = (u32)(*(u16 *)(self + 0x10));
    if (side_dot <= 0) {
        delta = 0x10000u - delta;
    }
    new_yaw = (u16)((u32)(*(u16 *)(owner + 0x44)) + delta);

    step[0] = 0;
    step[1] = 0;
    step[2] = 0x1000;
    FUN_020bbfbc(step, (int)new_yaw);

    tgt_dot = FUN_0205c7ac(fwd, to_tgt);
    step_dot = FUN_0205c7ac(fwd, step);
    if (step_dot > 0 && tgt_dot > step_dot) {
        step[0] = to_tgt[0];
        step[1] = to_tgt[1];
        step[2] = to_tgt[2];
    }

    FUN_02036fa8(owner, step);

    scale = *(s32 *)(self + 0x0c);
    step[0] = ov24_fx_mul(step[0], scale);
    step[1] = ov24_fx_mul(step[1], scale);
    step[2] = ov24_fx_mul(step[2], scale);
    FUN_overlay_24__0219a2e8(owner, step);

    if (FUN_02040d44(owner, 0) != 0) {
        FUN_02037924(ctx);
    }
}

/* 0x0219a8e0 (vt@0x0219c628[2], state exit) */
void FUN_overlay_24__0219a8e0(u8 *self) {
    FUN_020445a8(*(void **)(self + 0x04), 0, 1);
}

/* 0x0219a9cc (vt@0x0219c648[1], state update) */
void FUN_overlay_24__0219a9cc(u8 *self) {
    void *owner = *(void **)(self + 0x04);
    FUN_overlay_24__0219a328(owner, self + 0x0c);
    if (FUN_02040d44(owner, 0) != 0) {
        FUN_02037924(*(void **)(self + 0x08));
    }
}

/* 0x0219a9f0 (vt@0x0219c648[2], state exit) */
void FUN_overlay_24__0219a9f0(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x48) = ~0u;
}

/* 0x0219af6c (vt@0x0219c73c[2], state exit) */
void FUN_overlay_24__0219af6c(u8 *self) {
    FUN_020445a8(*(void **)(self + 0x04), 0, 1);
}

/* 0x0219b010 (vt@0x0219c760[1], state update) */
void FUN_overlay_24__0219b010(u8 *self) {
    void *owner = *(void **)(self + 0x04);
    FUN_overlay_24__0219abd0(owner, self + 0x18);
    if (FUN_overlay_24__0219abf4(owner) == 1) {
        FUN_overlay_24__0219ab90(owner, self + 0x0c);
    }
    if (FUN_02040d44(owner, 0) != 0) {
        FUN_02037924(*(void **)(self + 0x08));
    }
}

/* 0x0219b048 (vt@0x0219c760[2], state exit) */
void FUN_overlay_24__0219b048(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x44) = ~0u;
}

/* 0x0219b17c (vt@0x0219c79c[1], state update) */
void FUN_overlay_24__0219b17c(u8 *self) {
    u32 phase = *(u32 *)(self + 0x0c);
    u8 *owner = *(u8 **)(self + 0x04);
    if (phase == 0u) {
        FUN_overlay_24__0219ab90(owner, self + 0x10);
        if (FUN_02040d2c(owner, 0u) != 0) {
            FUN_02043ea4(owner, 0, 0);
            FUN_02036f08(owner, 1u);
            *(u32 *)(self + 0x0c) = 1u;
        }
    } else if (phase == 1u) {
        if (FUN_02075090(owner) != 0) {
            *(u32 *)(owner + 0x94) |= 0x00010000u;
        }
    }
}

/* 0x0219b358 (vt@0x0219c7c4[1], state update) */
void FUN_overlay_24__0219b358(u8 *self) {
    void *owner = *(void **)(self + 0x04);
    u32 count;
    if (FUN_02041474(owner, 0) != 0) {
        *(u32 *)(self + 0x0c) += 1u;
    }
    count = *(u32 *)(self + 0x0c);
    if (count < *(u32 *)(self + 0x10)) {
        FUN_overlay_24__0219ab90(owner, self + 0x18);
        FUN_overlay_24__0219abd0(owner, self + 0x24);
    } else if (count < *(u32 *)(self + 0x14)) {
        FUN_overlay_24__0219abd0(owner, self + 0x24);
    } else {
        FUN_02037924(*(void **)(self + 0x08));
    }
}

/* 0x0219b4d4 (vt@0x0219c7ec[1], state update) */
void FUN_overlay_24__0219b4d4(u8 *self) {
    u8 *owner = *(u8 **)(self + 0x04);
    u8 *ctx = *(u8 **)(self + 0x08);
    s32 dir[3];
    s32 scaled1[3];
    s32 scaled2[3];
    u32 idx;
    u16 angle;

    if (FUN_020370b8(owner, *(void **)(ctx + 0x4c), dir) == 0) {
        FUN_02037924(ctx);
        return;
    }

    idx = *(u32 *)(self + 0x0c);
    angle = ((const u16 *)OV24_PTR(0x0219bf6cu))[idx];

    if (dir[0] != 0 || dir[1] != 0 || dir[2] != 0) {
        FUN_0205c8cc(dir, dir);
    }
    FUN_020bbfbc(dir, (int)angle);

    FUN_02091cc0(scaled1, dir, (const s32 *)OV24_PTR(0x0219c7dcu));
    FUN_overlay_24__0219b62c(owner, scaled1);

    FUN_02091cc0(scaled2, dir, (const s32 *)OV24_PTR(0x0219c7e0u));
    FUN_overlay_24__0219b5ec(owner, scaled2);

    if (FUN_02040d44(owner, 0) != 0) {
        FUN_02037924(ctx);
    }
}

/* 0x0219bbd4 (vt@0x0219c894[1], state update) */
void FUN_overlay_24__0219bbd4(u8 *self) {
    void *owner = *(void **)(self + 0x04);
    if (FUN_overlay_24__0219b650(owner) == 1) {
        FUN_overlay_24__0219b5ec(owner, self + 0x0c);
    }
    if (FUN_02040d44(owner, 0) != 0) {
        FUN_02037924(*(void **)(self + 0x08));
    }
}

/* 0x0219bc04 (vt@0x0219c894[2], state exit) */
void FUN_overlay_24__0219bc04(u8 *self) {
    FUN_020445a8(*(void **)(self + 0x04), 0, 1);
}

/* 0x0219bd04 (vt@0x0219c8b8[1], state update) */
void FUN_overlay_24__0219bd04(u8 *self) {
    void *owner = *(void **)(self + 0x04);
    FUN_overlay_24__0219b5ec(owner, self + 0x0c);
    FUN_overlay_24__0219b62c(owner, self + 0x18);
    if (FUN_02040d44(owner, 0) != 0) {
        FUN_02037924(*(void **)(self + 0x08));
    }
}

/* 0x0219be08 (vt@0x0219c8dc[2], state exit) */
void FUN_overlay_24__0219be08(u8 *self) {
    u8 *ctx = *(u8 **)(self + 0x08);
    *(u32 *)(ctx + 0x4c) = ~0u;
}

/* 0x021998bc: Lion/Ghowl target player assignment & aggro timer reset (called via FUN_overlay_24__021991b4) */
extern int  FUN_02078188(int);
extern int  FUN_02078198(int);
extern void FUN_0208e67c(void *);

void FUN_overlay_24__021998bc(u8 *self, int target_id) {
    if (FUN_02078188(target_id) || FUN_02078198(target_id)) {
        *(s32 *)(self + 56) = target_id;
    }
    *(u32 *)(self + 52) = *(u32 *)OV24_PTR(0x0219c444u);
    *(u32 *)(self + 72) = 0u;
    FUN_0208e67c(self + 32);
}
