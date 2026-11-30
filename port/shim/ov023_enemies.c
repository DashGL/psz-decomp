/* Native macOS port implementations for ov023 (Special / Eternal Tower enemies:
 * Rappy/Al Rappy/Booma Origin, Usanny Nest / rare spawns, Heaven's Mother / Blade/Shot/Force Mother).
 * Implements the Ghidra-missed ov023 enemy factory (0x02197f80) + ctor (0x02197fb0),
 * 4 non-tail odd-Thumb callbacks (0x02199d6c, 0x0219a4d4, 0x0219b9b0, 0x0219b9ec),
 * and all 62 Ghidra-missed ov023 vtable/PMF slots (47 empty bx-lr + 15 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov023_mem[];
#define OV23_PTR(addr)  (g_ov023_mem + ((u32)(addr) - 0x02197f80u))
#define OV23_S32(addr)  (*(s32 *)OV23_PTR(addr))

/* ARM9 external globals */
extern s16   DAT_020ed83c[];
extern s32   DAT_020fc988;

/* ARM9 external callees */
extern void *FUN_020352dc(void *, u32, u32);
extern void  FUN_02035408(s32 *, s32, s32, s32);
extern u32   FUN_02035b60(u32);
extern void  FUN_02036348(void *, const u32 *, const u32 *);
extern void  FUN_02036368(s32 *);
extern void  FUN_02036384(void *, s32 *);
extern void  FUN_0203647c(s32 *, const s32 *, const s32 *);
extern s32   FUN_02036c34(void *);
extern void *FUN_02036c88(const void *, u32);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040ce8(void *, u32, u32);
extern void  FUN_02040d0c(void *, u32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern s32   FUN_0204260c(void *, u32, s32 *, s32 *);
extern void  FUN_020445a8(void *, s32, s32);
extern u16   FUN_0205cc08(s32);
extern s32   FUN_02074e9c(void *, s32, s32, s32);
extern void *FUN_02075040(void *, s32);
extern void *FUN_02083d30(void *, s32 *, s32 *);
extern void  FUN_02092654(s32 *, s32 *);
extern void *FUN_020ba894(u32);
extern void  FUN_020bc5cc(u32 *, u32 *, void *);
extern s32  *FUN_020bc5e8(s32 *, const s32 *);
extern void  FUN_020bc610(u32 *, u32 *, u32 *);

/* Banked src/ov023/ callees */
extern void  FUN_overlay_23__02198af4(void *);
extern u32   FUN_overlay_23__02198e38(void *, const s32 *, s32);
extern s32   FUN_overlay_23__0219a364(void *, void *);
extern void  FUN_overlay_23__0219b604(void *);
extern void *FUN_overlay_23__0219be08(u32 *, u32);
extern void  FUN_overlay_23__0219c168(void *);

static inline void copy_vec3(void *dst, const void *src) {
    s32 *d = (s32 *)dst;
    const s32 *s = (const s32 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * (s64)b + 0x800) >> 12);
}

/* Forward declarations for internal ov023 shims */
void *FUN_overlay_23__02197fb0(u8 *self, u32 a, u32 b);
void  FUN_overlay_23__0219b9ec(u8 *self, const u8 *src);

/* =========================================================================
 * Enemy factory (DAT_020f24c0[52..54]) + constructor
 * ========================================================================= */

void *FUN_overlay_23__02197f80(u32 a, u32 b) {
    void *p = FUN_020ba894(220u);
    if (p) {
        return FUN_overlay_23__02197fb0((u8 *)p, a, b);
    }
    return p;
}

void *FUN_overlay_23__02197fb0(u8 *self, u32 a, u32 b) {
    FUN_020352dc(self, a, b);
    *(void **)self = OV23_PTR(0x0219d588u);
    *(u32 *)(self + 212) = 0;
    *(u32 *)(self + 216) = 0;
    return self;
}

/* =========================================================================
 * Non-tail odd-Thumb callbacks & packet helpers (02199d6c, 0219b9b0, 0219b9ec)
 * ========================================================================= */

void FUN_overlay_23__02199d6c(u8 *actor, u32 unused) {
    (void)unused;
    *(u32 *)(actor + 224) = 0;
    *(s32 *)(actor + 228) = -1;
}

void FUN_overlay_23__0219b9b0(u8 *self, s32 a1, s32 a2) {
    if (a2 < 0 || a2 >= 3) {
        return;
    }
    *(s32 *)(self + 108) = a1;
    *(s32 *)(self + 112) = a2;
    if (a2 != *(s32 *)(self + 104) && a2 == 2) {
        u8 *sub = self + 140;
        *(s32 *)(sub + 28) = 0;
        *(s32 *)(sub + 32) = 0;
        *(s32 *)(sub + 36) = 0;
        *(s32 *)(sub + 40) = 0;
        *(s32 *)(sub + 44) = 0;
        sub[48] = 0;
        sub[49] = 0;
        sub[50] = 0;
        sub[51] = 0;
    }
}

void FUN_overlay_23__0219b9ec(u8 *self, const u8 *src) {
    u8 *sub = self + 140;
    *(s32 *)(sub + 28) = *(const s32 *)(src + 0);
    *(s32 *)(sub + 32) = *(const s32 *)(src + 4);
    *(s32 *)(sub + 36) = *(const s32 *)(src + 8);
    *(s32 *)(sub + 40) = *(const s32 *)(src + 12);
    *(s32 *)(sub + 44) = *(const s32 *)(src + 16);
    sub[48] = src[20];
    sub[49] = src[21];
    sub[50] = (u8)(src[22] | 1u);
    sub[51] = src[23];
}

/* =========================================================================
 * 15 non-trivial ov023 state-machine vtable / PMF methods
 * ========================================================================= */

void FUN_overlay_23__02198a18(u8 *self) {
    *(s32 *)(self + 20) = DAT_020fc988;
    FUN_overlay_23__02198af4(self);
}

void FUN_overlay_23__021993bc(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_23__021995d8(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u16 ang;
    s32 idx, dt, step, sx, sz;
    s32 delta[3], new_pos[3];

    FUN_overlay_23__02198e38(owner, (const s32 *)(self + 16), 3 << 12);
    ang = *(u16 *)(owner + 68);
    idx = ((s32)(u32)ang >> 4) << 1;
    dt = FUN_02036c34(owner);
    step = fx_mul(dt, 205);
    sx = fx_mul((s32)DAT_020ed83c[idx], step);
    sz = fx_mul((s32)DAT_020ed83c[idx + 1], step);
    FUN_02035408(delta, sx, 0, sz);
    FUN_0203647c(new_pos, (const s32 *)(owner + 56), delta);
    FUN_02036384(owner, new_pos);

    if (*(s32 *)(self + 12) > (15 << 14)) {
        FUN_02037924(*(void **)(self + 8));
    }
    *(s32 *)(self + 12) += FUN_02036c34(owner);
}

void FUN_overlay_23__02199e68(u8 *self, u8 *msg) {
    FUN_overlay_23__0219b9ec(*(u8 **)(self + 16), msg + 12);
}

void FUN_overlay_23__0219a370(u8 *self) {
    FUN_02040c0c(*(void **)(self + 4), 0, 0, 0x1000, 0u);
}

void FUN_overlay_23__0219a384(u8 *self) {
    void *owner = *(void **)(self + 4);
    if (FUN_02040d2c(owner, 0u)) {
        FUN_02040c0c(owner, 0, 1, 0x1000, 0u);
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_23__0219aa18(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    void *ctx = *(void **)(self + 8);
    s32 dt = FUN_02036c34(owner);
    s32 elapsed = *(s32 *)(self + 20) + dt;
    s32 target_pos[3];
    s32 dist_step;
    s32 rem;
    u16 move_ang;
    s32 idx, dx, dz;
    s32 new_pos[3];

    *(s32 *)(self + 20) = elapsed;
    if (elapsed >= *(s32 *)(self + 16)) {
        FUN_02037924(ctx);
        return;
    }

    if (FUN_overlay_23__0219a364(ctx, target_pos)) {
        u16 cur_yaw = *(u16 *)(owner + 68);
        s32 diff[3];
        s32 dist_sq;
        u16 tgt_yaw, adiff, turn_rate;
        s32 turn_pos = 0;
        s32 rem_thresh;

        FUN_02036348(diff, (const u32 *)target_pos, (const u32 *)(owner + 56));
        diff[1] = 0;
        dist_sq = fx_mul(diff[2], diff[2]) + fx_mul(diff[0], diff[0]);
        FUN_02036368(diff);
        tgt_yaw = FUN_0205cc08(diff[2]);
        if (diff[0] < 0) {
            tgt_yaw = (u16)(0x10000u - (u32)tgt_yaw);
        }
        adiff = (u16)(cur_yaw - tgt_yaw);
        if (adiff >= 0x8000u) {
            adiff = (u16)(0x10000u - (u32)adiff);
            turn_pos = 1;
        }

        turn_rate = *(u16 *)(self + 28);
        if (turn_rate != 0u) {
            u16 step_ang = (u16)fx_mul((s32)(u32)turn_rate, dt);
            if (adiff < step_ang) {
                cur_yaw = tgt_yaw;
            } else if (turn_pos) {
                cur_yaw = (u16)(cur_yaw + step_ang);
            } else {
                cur_yaw = (u16)(cur_yaw - step_ang);
            }
            *(u16 *)(owner + 68) = cur_yaw;
        }

        if (*(u32 *)(self + 32) & 1u) {
            u16 step2 = (u16)fx_mul(dt, 0x38e);
            u16 heading = tgt_yaw;
            if (adiff >= step2) {
                if (turn_pos) {
                    heading = (u16)(cur_yaw + step2);
                } else {
                    heading = (u16)(cur_yaw - step2);
                }
            }
            *(u16 *)(self + 12) = heading;
        }

        rem_thresh = OV23_S32(0x0219d968u);
        if ((*(s32 *)(self + 16) - *(s32 *)(self + 20)) > rem_thresh
            && (*(u32 *)(self + 32) & 1u)
            && dist_sq < OV23_S32(0x0219d960u)) {
            *(s32 *)(self + 20) = *(s32 *)(self + 16) - rem_thresh;
        }
    }

    FUN_020bc5cc((u32 *)&dist_step, (u32 *)(self + 24), &dt);
    rem = *(s32 *)(self + 16) - *(s32 *)(self + 20);
    if (rem < OV23_S32(0x0219d968u)) {
        u32 ratio;
        FUN_020bc610(&ratio, (u32 *)&rem, (u32 *)OV23_PTR(0x0219d968u));
        FUN_020bc5e8(&dist_step, (const s32 *)&ratio);
    }

    move_ang = *(u16 *)(self + 12);
    idx = ((s32)(u32)move_ang >> 4) << 1;
    dx = fx_mul((s32)DAT_020ed83c[idx], dist_step);
    dz = fx_mul((s32)DAT_020ed83c[idx + 1], dist_step);
    FUN_02035408(new_pos, *(s32 *)(owner + 56) + dx, *(s32 *)(owner + 60), *(s32 *)(owner + 64) + dz);
    FUN_02036384(owner, new_pos);
}

void FUN_overlay_23__0219b1d4(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    void *ctx = *(void **)(self + 8);

    if (*(s32 *)(self + 12) != 2) {
        s32 dt = FUN_02036c34(owner);
        s32 elapsed = *(s32 *)(self + 56) + dt;
        *(s32 *)(self + 56) = elapsed;

        if (elapsed <= *(s32 *)(self + 52)) {
            u32 t;
            u16 ang;
            s32 s, inv_s;
            s32 v_end[3], v_start[3], pos[3];
            u16 a0, a1, diff, new_yaw;
            s32 pos_dir = 1;
            s32 step;

            FUN_020bc610(&t, (u32 *)(self + 56), (u32 *)(self + 52));
            ang = (u16)fx_mul((s32)t, 0x4000);
            s = (s32)DAT_020ed83c[((s32)(u32)ang >> 4) << 1];
            inv_s = 0x1000 - s;
            FUN_02083d30(v_end, &s, (s32 *)(self + 36));
            FUN_02083d30(v_start, &inv_s, (s32 *)(self + 20));
            FUN_0203647c(pos, v_end, v_start);

            a0 = *(u16 *)(self + 32);
            a1 = *(u16 *)(self + 48);
            diff = (u16)(a1 - a0);
            if (diff >= 0x8000u) {
                diff = (u16)(0x10000u - (u32)diff);
                pos_dir = 0;
            }
            step = fx_mul(s, (s32)(u32)diff);
            new_yaw = pos_dir ? (u16)(a0 + step) : (u16)(a0 - step);
            copy_vec3(owner + 56, pos);
            *(u16 *)(owner + 68) = new_yaw;
        } else if (*(s32 *)(self + 12) == 0) {
            s32 tgt_pos[3];
            copy_vec3(self + 20, self + 36);
            *(u16 *)(self + 32) = *(u16 *)(self + 48);

            if (FUN_overlay_23__0219a364(ctx, tgt_pos)) {
                s32 diff[3];
                u16 ang, yaw2, opp;
                u32 rnd;
                s32 idx;
                s32 off[3], dst[3];

                FUN_02036348(diff, (const u32 *)tgt_pos, (const u32 *)(owner + 56));
                diff[1] = 0;
                FUN_02036368(diff);
                ang = FUN_0205cc08(diff[2]);
                if (diff[0] < 0) {
                    ang = (u16)(0x10000u - (u32)ang);
                }
                rnd = FUN_02035b60(0x8000u);
                yaw2 = (u16)(ang + rnd - 0x4000u);
                *(u16 *)(self + 48) = yaw2;
                opp = (u16)(yaw2 + 0x8000u);
                idx = ((s32)(u32)opp >> 4) << 1;
                off[0] = (s32)DAT_020ed83c[idx];
                off[1] = 0;
                off[2] = (s32)DAT_020ed83c[idx + 1];
                FUN_02092654(off, (s32 *)OV23_PTR(0x0219d9c4u));
                FUN_0203647c(dst, tgt_pos, off);
                copy_vec3(self + 36, dst);
                *(s32 *)(self + 52) = OV23_S32(0x0219d9c8u);
                *(s32 *)(self + 56) = DAT_020fc988;
            } else {
                copy_vec3(self + 36, self + 20);
                *(u16 *)(self + 48) = *(u16 *)(self + 32);
                *(s32 *)(self + 52) = OV23_S32(0x0219d9c8u);
                *(s32 *)(self + 56) = DAT_020fc988;
            }
            *(s32 *)(self + 12) = 1;
        } else {
            *(s32 *)(self + 12) = 2;
        }
    }

    if (FUN_02040d2c(owner, 0u)) {
        FUN_02037924(ctx);
    }
}

void FUN_overlay_23__0219b43c(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    void *ctx = *(void **)(self + 8);
    s32 dt = FUN_02036c34(owner);
    u16 yaw = *(u16 *)(owner + 68);
    s32 st;
    u8 *eff;

    if (FUN_02040d2c(owner, 0u)) {
        FUN_02037924(ctx);
    }

    st = *(s32 *)(self + 12);
    if (st == 0) {
        if (FUN_02040ce8(owner, 0u, 5u)) {
            *(s32 *)(self + 12) = 1;
        } else {
            FUN_overlay_23__0219b604(self);
        }
    } else if (st == 1) {
        s32 elapsed = *(s32 *)(self + 20) + dt;
        *(s32 *)(self + 20) = elapsed;
        if (elapsed < OV23_S32(0x0219d9f4u)) {
            u32 frac, inv_frac, spd, step;
            s32 idx, dx, dz;
            s32 pos[3];

            FUN_020bc610(&frac, (u32 *)(self + 20), (u32 *)OV23_PTR(0x0219d9f4u));
            inv_frac = 0x1000u - frac;
            FUN_020bc5cc(&spd, (u32 *)OV23_PTR(0x0219d9f8u), &inv_frac);
            idx = ((s32)(u32)yaw >> 4) << 1;
            FUN_020bc5cc(&step, &spd, &dt);
            dx = fx_mul((s32)DAT_020ed83c[idx], (s32)step);
            dz = fx_mul((s32)DAT_020ed83c[idx + 1], (s32)step);
            FUN_02035408(pos, *(s32 *)(owner + 56) + dx, *(s32 *)(owner + 60), *(s32 *)(owner + 64) + dz);
            FUN_02036384(owner, pos);
        } else {
            *(s32 *)(self + 12) = 2;
        }
    }

    if (FUN_02040ce8(owner, 0u, 5u)) {
        FUN_02040d0c(owner, 0u, 5u);
        *(s32 *)(self + 24) = FUN_02074e9c(owner, 2, 0, 0);
    }

    eff = (u8 *)FUN_02075040(owner, *(s32 *)(self + 24));
    if (eff) {
        void *mdl = FUN_02036c88(owner, 0u);
        if (mdl) {
            s32 m43[12], m33[9];
            if (FUN_0204260c(mdl, 10u, m43, m33)) {
                s32 pos[3];
                s32 i;
                FUN_02035408(pos, m43[9], m43[10], m43[11]);
                copy_vec3(eff + 92, pos);
                for (i = 0; i < 9; i++) {
                    *(s32 *)(eff + 112 + i * 4) = m33[i];
                }
            }
        }
    }
}

void FUN_overlay_23__0219bdac(u8 *self) {
    *(s32 *)(self + 236) = -1;
    *(s32 *)(self + 240) = -1;
    *(s32 *)(self + 236) = 7;
}

s32 FUN_overlay_23__0219bdcc(u8 *self) {
    return (*(s32 *)(self + 236) != -1) ? 1 : 0;
}

void FUN_overlay_23__0219bde0(u8 *self) {
    *(s32 *)(self + 128) = 0;
    *(s32 *)(self + 132) = DAT_020fc988;
    *(s32 *)(self + 136) = DAT_020fc988;
    FUN_overlay_23__0219be08((u32 *)(self + 236), 4u);
}

s32 FUN_overlay_23__0219c0e0(u8 *self) {
    return (*(s32 *)(self + 236) != 4) ? 1 : 0;
}

void FUN_overlay_23__0219c0fc(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *sub = self + 140;

    *(s32 *)(sub + 0) = -1;
    *(s32 *)(sub + 52) = 0;
    *(s32 *)(sub + 56) = DAT_020fc988;
    *(s32 *)(sub + 60) = OV23_S32(0x0219db08u);
    *(s32 *)(sub + 64) = 0;
    *(s32 *)(sub + 68) = fx_mul((s32)(*(s16 *)(owner + 24)), OV23_S32(0x0219dae4u));
    FUN_overlay_23__0219c168(sub + 4);
    copy_vec3(sub + 72, owner + 56);
    *(u16 *)(sub + 84) = (u16)FUN_02035b60(0x10000u);
}

s32 FUN_overlay_23__0219c474(u8 *self) {
    return (*(s32 *)(self + 236) != 2) ? 1 : 0;
}

/* =========================================================================
 * 48 empty (bx lr) ov023 vtable / callback slots (47 tail + 0219a4d4)
 * ========================================================================= */
void FUN_overlay_23__02198744(void *p) { (void)p; }
void FUN_overlay_23__021989c4(void *p) { (void)p; }
void FUN_overlay_23__021989c8(void *p) { (void)p; }
void FUN_overlay_23__02198a04(void *p) { (void)p; }
void FUN_overlay_23__02198a08(void *p) { (void)p; }
void FUN_overlay_23__02198dec(void *p) { (void)p; }
void FUN_overlay_23__02198df0(void *p) { (void)p; }
void FUN_overlay_23__021993cc(void *p) { (void)p; }
void FUN_overlay_23__02199568(void *p) { (void)p; }
void FUN_overlay_23__021996b0(void *p) { (void)p; }
void FUN_overlay_23__021996b4(void *p) { (void)p; }
void FUN_overlay_23__021996f0(void *p) { (void)p; }
void FUN_overlay_23__021996f4(void *p) { (void)p; }
void FUN_overlay_23__02199780(void *p) { (void)p; }
void FUN_overlay_23__02199784(void *p) { (void)p; }
void FUN_overlay_23__02199994(void *p) { (void)p; }
void FUN_overlay_23__02199998(void *p) { (void)p; }
void FUN_overlay_23__021999e8(void *p) { (void)p; }
void FUN_overlay_23__021999ec(void *p) { (void)p; }
void FUN_overlay_23__0219a3ac(void *p) { (void)p; }
void FUN_overlay_23__0219a3b0(void *p) { (void)p; }
void FUN_overlay_23__0219a42c(void *p) { (void)p; }
void FUN_overlay_23__0219a430(void *p) { (void)p; }
void FUN_overlay_23__0219a4d4(void *p) { (void)p; }
void FUN_overlay_23__0219acb4(void *p) { (void)p; }
void FUN_overlay_23__0219acb8(void *p) { (void)p; }
void FUN_overlay_23__0219ae6c(void *p) { (void)p; }
void FUN_overlay_23__0219af68(void *p) { (void)p; }
void FUN_overlay_23__0219b0bc(void *p) { (void)p; }
void FUN_overlay_23__0219b3ec(void *p) { (void)p; }
void FUN_overlay_23__0219b3f0(void *p) { (void)p; }
void FUN_overlay_23__0219b754(void *p) { (void)p; }
void FUN_overlay_23__0219b99c(void *p) { (void)p; }
void FUN_overlay_23__0219b9a0(void *p) { (void)p; }
void FUN_overlay_23__0219bdc4(void *p) { (void)p; }
void FUN_overlay_23__0219bdc8(void *p) { (void)p; }
void FUN_overlay_23__0219c0dc(void *p) { (void)p; }
void FUN_overlay_23__0219c470(void *p) { (void)p; }
void FUN_overlay_23__0219c6d0(void *p) { (void)p; }
void FUN_overlay_23__0219cc3c(void *p) { (void)p; }
void FUN_overlay_23__0219cd00(void *p) { (void)p; }
void FUN_overlay_23__0219cd04(void *p) { (void)p; }
void FUN_overlay_23__0219cd28(void *p) { (void)p; }
void FUN_overlay_23__0219cd2c(void *p) { (void)p; }
void FUN_overlay_23__0219cd30(void *p) { (void)p; }
void FUN_overlay_23__0219ce28(void *p) { (void)p; }
void FUN_overlay_23__0219ce64(void *p) { (void)p; }
void FUN_overlay_23__0219ce68(void *p) { (void)p; }
