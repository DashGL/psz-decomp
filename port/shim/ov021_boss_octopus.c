/* Native macOS port implementations for ov021 (Ozette Wetlands boss: Octo Diablo).
 * Implements the Ghidra-missed enemy factory (0x021983c8), Octo Diablo ctor (0x02197fc4),
 * tentacle init (0x0219ae88), 5 tentacle-state ctors, 3 helper routines, and all 61
 * Ghidra-missed ov021 vtable slots (25 empty bx-lr + 36 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov021_mem[];
#define OV21_PTR(addr)  (g_ov021_mem + ((u32)(addr) - 0x02197f80u))
#define OV21_S32(addr)  (*(s32 *)OV21_PTR(addr))

/* ARM9 external globals */
extern s32   DAT_020ed09c;
extern s16   DAT_020ed83c[];
extern s32   DAT_020fc958[3];
extern s32   DAT_020fc988;
extern void *DAT_02108c84;
extern void *DAT_02108cf4;
extern void *DAT_02108d04;
extern void *DAT_0210e24c;
extern void *DAT_0211a5d4;

/* ARM9 external callees */
extern void *FUN_0200c2dc(u32, u32, u32, void (*)(void *), void (*)(void *));
extern void *FUN_020352a4(void *, u32);
extern void *FUN_020352dc(void *, u32, s32);
extern void  FUN_02035880(void *, s32, s32, s32, s32);
extern void  FUN_020358e8(void *, u32, s32, void *);
extern void  FUN_02035900(void *, s32, s32);
extern void  FUN_0203647c(s32 *, const s32 *, const s32 *);
extern void  FUN_02037558(void *);
extern void  FUN_02037568(void *);
extern s32   FUN_02037578(void);
extern void  FUN_02037924(void *);
extern void  FUN_02037ff0(void *, const s32 *);
extern void *FUN_02039200(void *);
extern s32   FUN_0203ae60(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern void  FUN_02043ea4(void *, s32, s32);
extern void  FUN_02044570(void *, s32, s32);
extern void *FUN_0204b4d4(void *);
extern void  FUN_02051128(void *);
extern void  FUN_0205c8cc(const s32 *, s32 *);
extern u16   FUN_0205c9e4(s32, s32);
extern s32   FUN_02072650(void *, s32, s32, s32);
extern void  FUN_02072724(void *, s32);
extern void  FUN_02072750(void *, s32, const s32 *);
extern void  FUN_0207278c(void *, s32, u32);
extern void *FUN_02075040(void *, s32);
extern void  FUN_02075068(void *, s32);
extern s32   FUN_02075090(void *);
extern u32   FUN_0208546c(void);
extern void *FUN_02090c20(void);
extern void  FUN_02090f74(s16 *, void *, const s32 *, s32);
extern void *FUN_02091cc0(s32 *, const s32 *, const s32 *);
extern void  FUN_02094860(void *);
extern void  FUN_02094878(void *);
extern void  FUN_02095ee8(void *, u32);
extern void *FUN_02096488(void);
extern void  FUN_02096b08(void *, void *);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern void *FUN_020be450(void);
extern void  FUN_020bed1c(void *, u32);
extern void  FUN_020c193c(u32, u32, s32, u32, s32);
extern void  FUN_020c1d7c(s32, s32, s32, u32, s32);

/* Banked src/ov021/ callees */
extern void *FUN_overlay_21__02197f80(void *);
extern s32   FUN_overlay_21__0219911c(void *, u32);
extern void  FUN_overlay_21__021992a8(void *, s32, s32);
extern void *FUN_overlay_21__02199f24(void *, const void *);
extern s32   FUN_overlay_21__0219a7c4(void *, s32 *);
extern void  FUN_overlay_21__0219a7d0(void *);
extern void  FUN_overlay_21__0219ab04(void *);
extern void  FUN_overlay_21__0219abe0(void *);
extern void  FUN_overlay_21__0219afc4(void *, s32);
extern s32   FUN_overlay_21__0219b424(void *);
extern u16   FUN_overlay_21__0219b65c(void *);
extern void *FUN_overlay_21__0219b6c4(void *, void *, void *);
extern void  FUN_overlay_21__0219b6e4(void);
extern void *FUN_overlay_21__0219b6e8(void *, void *, void *);
extern void *FUN_overlay_21__0219b728(void *, void *, void *);
extern void *FUN_overlay_21__0219b7f4(void *, void *, void *);
extern void *FUN_overlay_21__0219ba24(void *, void *, void *);
extern void *FUN_overlay_21__0219bf94(void *, void *, void *);
extern void *FUN_overlay_21__0219c900(void *, void *, void *);
extern void *FUN_overlay_21__0219d3a0(void *, void *, void *);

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

static inline void call_player_v46(void) {
    void *obj = DAT_02108d04;
    void **vt = *(void ***)obj;
    ((void (*)(void *))vt[46])(obj);
}

/* Forward declarations for internal ov021 shims */
void *FUN_overlay_21__02197fc4(u8 *self, u32 owner);
void  FUN_overlay_21__0219ae88(u8 *self, void *boss, u32 idx, u32 ang);
void *FUN_overlay_21__0219c2fc(u8 *self, void *boss, void *tentacle);
void *FUN_overlay_21__0219c598(u8 *self, void *boss, void *tentacle);
void *FUN_overlay_21__0219cf1c(u8 *self, void *boss, void *tentacle);
void *FUN_overlay_21__0219d298(u8 *self, void *boss, void *tentacle);
void *FUN_overlay_21__0219d46c(u8 *self, void *boss, void *tentacle);

/* =========================================================================
 * Enemy factory (DAT_020f24c0[62]) + Boss ctor + Tentacle init
 * ========================================================================= */

void *FUN_overlay_21__021983c8(u32 owner, u32 unused) {
    (void)unused;
    void *p = FUN_020ba894(644u);
    if (p) {
        return FUN_overlay_21__02197fc4((u8 *)p, owner);
    }
    return p;
}

void *FUN_overlay_21__02197fc4(u8 *self, u32 owner) {
    s32 i;
    FUN_020352dc(self, owner, 62);
    *(void **)self = OV21_PTR(0x021a1280u);
    *(u32 *)(self + 212) = 0;
    *(u32 *)(self + 216) = 0;
    *(u32 *)(self + 220) = 0;
    *(u32 *)(self + 224) = 0;
    *(u32 *)(self + 228) = 0;
    *(u32 *)(self + 232) = 0;
    *(u32 *)(self + 236) = 0;
    copy_vec3(self + 240, DAT_020fc958);
    copy_vec3(self + 252, DAT_020fc958);
    *(u16 *)(self + 264) = 0;
    *(u16 *)(self + 266) = 0;
    *(s32 *)(self + 268) = DAT_020fc988;
    *(u32 *)(self + 272) = 0;
    *(u32 *)(self + 276) = 0;
    *(u16 *)(self + 320) = 0;
    copy_vec3(self + 324, DAT_020fc958);
    copy_vec3(self + 336, DAT_020fc958);
    copy_vec3(self + 348, DAT_020fc958);
    *(u16 *)(self + 360) = 0;
    *(s32 *)(self + 364) = DAT_020fc988;
    *(s32 *)(self + 368) = DAT_020fc988;

    for (i = 0; i < 5; i++) {
        FUN_overlay_21__02197f80(self + 372 + i * 52);
    }

    *(s32 *)(self + 632) = -1;
    *(s32 *)(self + 636) = -1;
    *(u32 *)(self + 640) = 0;
    copy_vec3(self + 252, DAT_020fc958);
    *(s32 *)(self + 180) = 20;

    if (*(void **)(self + 236) == (void *)0) {
        u8 *tentacles = (u8 *)FUN_0200c2dc(4u, 188u, 8u, FUN_overlay_21__0219ab04, FUN_overlay_21__0219abe0);
        const u16 *ang_tbl = (const u16 *)OV21_PTR(0x0219ffecu);
        s32 hp_val = *(s32 *)OV21_PTR(0x021a11c8u);
        *(void **)(self + 236) = tentacles;
        for (i = 0; i < 4; i++) {
            u8 *t = *(u8 **)(self + 236) + i * 188;
            FUN_overlay_21__0219ae88(t, self, (u32)i, (u32)ang_tbl[i]);
            *(s32 *)(*(u8 **)(self + 236) + i * 188 + 68) = hp_val;
        }
    }

    if (DAT_02108c84) {
        u8 *g = (u8 *)DAT_02108c84;
        *(s32 *)(g + 100) = 7;
        void *sub = *(void **)(g + 92);
        if (sub) {
            void **vt = *(void ***)sub;
            ((void (*)(void *, s32))vt[21])(sub, 1);
        }
    }

    if (DAT_0211a5d4) {
        FUN_02095ee8(DAT_0211a5d4, (u32)(*(u16 *)(self + 320)));
    }

    for (i = 0; i < 10; i++) {
        *(s32 *)(self + 280 + i * 4) = DAT_020ed09c;
    }

    return self;
}

void FUN_overlay_21__0219ae88(u8 *self, void *boss, u32 idx, u32 ang) {
    void *p;
    *(void **)(self + 4) = boss;
    *(u32 *)(self + 8) = idx;
    FUN_overlay_21__0219afc4(self, 0);
    *(u16 *)(self + 76) = (u16)ang;
    *(u16 *)(self + 78) = (u16)ang;

    p = FUN_020ba894(12u);
    if (p) p = FUN_overlay_21__0219b6e8(p, *(void **)(self + 4), self);
    *(void **)(self + 140) = p;

    p = FUN_020ba894(12u);
    if (p) p = FUN_overlay_21__0219b728(p, *(void **)(self + 4), self);
    *(void **)(self + 144) = p;

    p = FUN_020ba894(28u);
    if (p) p = FUN_overlay_21__0219b7f4(p, *(void **)(self + 4), self);
    *(void **)(self + 148) = p;

    p = FUN_020ba894(72u);
    if (p) p = FUN_overlay_21__0219ba24(p, *(void **)(self + 4), self);
    *(void **)(self + 152) = p;

    p = FUN_020ba894(56u);
    if (p) p = FUN_overlay_21__0219bf94(p, *(void **)(self + 4), self);
    *(void **)(self + 156) = p;

    p = FUN_020ba894(60u);
    if (p) p = FUN_overlay_21__0219c2fc((u8 *)p, *(void **)(self + 4), self);
    *(void **)(self + 160) = p;

    p = FUN_020ba894(56u);
    if (p) p = FUN_overlay_21__0219c598((u8 *)p, *(void **)(self + 4), self);
    *(void **)(self + 164) = p;

    p = FUN_020ba894(60u);
    if (p) p = FUN_overlay_21__0219cf1c((u8 *)p, *(void **)(self + 4), self);
    *(void **)(self + 168) = p;

    p = FUN_020ba894(40u);
    if (p) p = FUN_overlay_21__0219c900(p, *(void **)(self + 4), self);
    *(void **)(self + 172) = p;

    p = FUN_020ba894(24u);
    if (p) p = FUN_overlay_21__0219d298((u8 *)p, *(void **)(self + 4), self);
    *(void **)(self + 176) = p;

    p = FUN_020ba894(24u);
    if (p) p = FUN_overlay_21__0219d3a0(p, *(void **)(self + 4), self);
    *(void **)(self + 180) = p;

    p = FUN_020ba894(16u);
    if (p) p = FUN_overlay_21__0219d46c((u8 *)p, *(void **)(self + 4), self);
    *(void **)(self + 184) = p;
}

/* =========================================================================
 * Tentacle-state constructors (5 missed ctors called by 0219ae88)
 * ========================================================================= */

void *FUN_overlay_21__0219c2fc(u8 *self, void *boss, void *tentacle) {
    FUN_overlay_21__0219b6c4(self, boss, tentacle);
    *(void **)self = OV21_PTR(0x021a14b4u);
    *(s32 *)(self + 12) = -1;
    *(s32 *)(self + 16) = -1;
    *(s32 *)(self + 20) = -1;
    *(s32 *)(self + 24) = -1;
    copy_vec3(self + 28, DAT_020fc958);
    copy_vec3(self + 40, DAT_020fc958);
    *(u16 *)(self + 52) = 0;
    *(s32 *)(self + 56) = 0;
    return self;
}

void *FUN_overlay_21__0219c598(u8 *self, void *boss, void *tentacle) {
    FUN_overlay_21__0219b6c4(self, boss, tentacle);
    *(void **)self = OV21_PTR(0x021a14ecu);
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 16) = -1;
    *(s32 *)(self + 20) = -1;
    *(s32 *)(self + 24) = -1;
    copy_vec3(self + 28, DAT_020fc958);
    copy_vec3(self + 40, DAT_020fc958);
    *(s32 *)(self + 52) = 0;
    return self;
}

void *FUN_overlay_21__0219cf1c(u8 *self, void *boss, void *tentacle) {
    FUN_overlay_21__0219b6c4(self, boss, tentacle);
    *(void **)self = OV21_PTR(0x021a155cu);
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 16) = -1;
    *(s32 *)(self + 20) = -1;
    *(s32 *)(self + 24) = -1;
    *(s32 *)(self + 28) = -1;
    copy_vec3(self + 32, DAT_020fc958);
    copy_vec3(self + 44, DAT_020fc958);
    *(s32 *)(self + 56) = 0;
    return self;
}

void *FUN_overlay_21__0219d298(u8 *self, void *boss, void *tentacle) {
    FUN_overlay_21__0219b6c4(self, boss, tentacle);
    *(void **)self = OV21_PTR(0x021a15a0u);
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 16) = -1;
    *(s32 *)(self + 20) = 0;
    return self;
}

void *FUN_overlay_21__0219d46c(u8 *self, void *boss, void *tentacle) {
    FUN_overlay_21__0219b6c4(self, boss, tentacle);
    *(void **)self = OV21_PTR(0x021a1608u);
    *(s32 *)(self + 12) = -1;
    return self;
}

/* =========================================================================
 * Sync/Packet handlers (02199650..0219967c + helpers 02199f0c/02199f44/02199f70)
 * ========================================================================= */

void FUN_overlay_21__02199f0c(u8 *ctx, const u8 *rec) {
    FUN_overlay_21__02199f24(ctx + 260, rec);
    *(s32 *)(ctx + 140) = *(const s32 *)(rec + 4);
}

void FUN_overlay_21__02199f44(u8 *ctx, const u8 *rec) {
    ctx[268] = rec[0];
    ctx[269] = rec[1];
    ctx[270] = rec[2];
    ctx[271] = rec[3];
    *(s32 *)(ctx + 272) = *(const s32 *)(rec + 4);
}

void FUN_overlay_21__02199f70(u8 *ctx, s32 idx) {
    if (idx >= 0 && idx <= 3) {
        *(s32 *)(ctx + 228 + idx * 4) = 1;
    }
}

void FUN_overlay_21__02199650(u8 *self, u8 *msg) {
    FUN_overlay_21__02199f0c(*(u8 **)(self + 16), msg + 12);
}

void FUN_overlay_21__0219965c(u8 *self, u8 *msg) {
    s32 v = *(s32 *)(msg + 16);
    if (v != -1 && v == (s32)(*(s8 *)(msg + 1))) {
        FUN_overlay_21__02199f44(*(u8 **)(self + 16), msg + 12);
    }
}

void FUN_overlay_21__0219967c(u8 *self, u8 *msg) {
    FUN_overlay_21__02199f70(*(u8 **)(self + 16), *(s32 *)(msg + 12));
}

/* =========================================================================
 * 33 remaining non-trivial ov021 vtable methods
 * ========================================================================= */

void FUN_overlay_21__0219ba1c(u8 *self) {
    *(s32 *)(self + 20) = 0;
}

void FUN_overlay_21__0219bb10(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    u8 *tent = *(u8 **)(self + 8);
    s32 diff;

    *(s32 *)(self + 16) = *(s32 *)(tent + 40);
    copy_vec3(self + 44, DAT_020fc958);
    *(u16 *)(tent + 82) = 0;
    *(s32 *)(tent + 92) = 0;
    FUN_02040c0c(boss, *(s32 *)(self + 16), 25, 0x1000, 10u);
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 20) = 0;
    diff = FUN_02037578();
    if (diff == 0) {
        *(s32 *)(self + 24) = 0;
    } else if (diff == 1) {
        *(s32 *)(self + 24) = 1;
    } else if (diff == 2) {
        *(s32 *)(self + 24) = 2;
    } else {
        *(s32 *)(self + 24) = 0;
    }
    *(s32 *)(self + 28) = 0;
}

void FUN_overlay_21__0219c04c(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    u8 *boss = *(u8 **)(self + 4);
    u8 *tent = *(u8 **)(self + 8);

    if (st == 1) {
        u32 t = *(u32 *)(self + 52);
        if (t == 10u) {
            u16 ang = FUN_overlay_21__0219b65c(tent);
            s32 idx = ((s32)ang >> 4) << 1;
            s32 spd = OV21_S32(0x021a1454u);
            s32 vel[3];
            copy_vec3(self + 28, tent + 96);
            vel[0] = fx_mul((s32)DAT_020ed83c[idx], spd);
            vel[1] = 0;
            vel[2] = fx_mul((s32)DAT_020ed83c[idx + 1], spd);
            copy_vec3(self + 40, vel);
            if (*(s32 *)(self + 24) != -1) {
                FUN_02072724(boss, *(s32 *)(self + 24));
                *(s32 *)(self + 24) = -1;
            }
            *(s32 *)(self + 24) = FUN_02072650(boss, 0, 0, 0);
            FUN_02072750(boss, *(s32 *)(self + 24), (const s32 *)(self + 28));
        } else if (t > 10u && t < 17u) {
            *(s32 *)(self + 28) += *(s32 *)(self + 40);
            *(s32 *)(self + 32) += *(s32 *)(self + 44);
            *(s32 *)(self + 36) += *(s32 *)(self + 48);
            FUN_02072750(boss, *(s32 *)(self + 24), (const s32 *)(self + 28));
        } else if (t == 17u) {
            FUN_02072724(boss, *(s32 *)(self + 24));
            *(s32 *)(self + 24) = -1;
        }
        if (*(u32 *)(self + 52) == 10u) {
            s32 pos[3];
            s16 scr[2];
            copy_vec3(pos, tent + 108);
            FUN_02090f74(scr, FUN_02090c20(), pos, 0);
            FUN_020c193c(26u, 7u, (s32)scr[0], (u32)(s32)scr[1], 4);
        }
    } else if (st == 2) {
        FUN_overlay_21__0219b424(tent);
    }

    if (FUN_02040d2c(boss, *(u32 *)(self + 16))) {
        switch (*(u32 *)(self + 12)) {
        case 0:
            FUN_02040c0c(boss, *(s32 *)(self + 16), 30, 0x1000, 0u);
            FUN_02044570(boss, *(s32 *)(tent + 44), 0);
            FUN_02044570(boss, *(s32 *)(tent + 48), 0);
            *(s32 *)(self + 12) = 2;
            break;
        case 1:
            FUN_02040c0c(boss, *(s32 *)(self + 16), 33, 0x1000, 0u);
            FUN_02044570(boss, *(s32 *)(tent + 44), 1);
            FUN_02044570(boss, *(s32 *)(tent + 48), 1);
            *(s32 *)(self + 12) = 3;
            break;
        case 3:
            FUN_02040c0c(boss, *(s32 *)(self + 16), 26, 0x1000, 0u);
            *(s32 *)(self + 12) = 4;
            break;
        case 5:
            *(s32 *)(tent + 24) = 2;
            break;
        default:
            break;
        }
        *(s32 *)(self + 52) = 0;
        return;
    }

    st = *(s32 *)(self + 12);
    if (st == 2) {
        if (*(u32 *)(self + 52) > 60u) {
            FUN_02040c0c(boss, *(s32 *)(self + 16), 29, 0x1000, 10u);
            *(s32 *)(self + 12) = 1;
            *(s32 *)(self + 52) = 0;
            return;
        }
    } else if (st == 4) {
        if (*(u32 *)(self + 52) > 30u) {
            s32 pos[3];
            s16 scr[2];
            FUN_02040c0c(boss, *(s32 *)(self + 16), 27, 0x1000, 10u);
            *(s32 *)(self + 12) = 5;
            copy_vec3(pos, tent + 108);
            FUN_02090f74(scr, FUN_02090c20(), pos, 0);
            FUN_020c193c(26u, 6u, (s32)scr[0], (u32)(s32)scr[1], 4);
            *(s32 *)(self + 52) = 0;
            return;
        }
    }
    *(s32 *)(self + 52) += 1;
}

void *FUN_overlay_21__0219c344(void *self) {
    FUN_overlay_21__0219b6e4();
    return self;
}

void FUN_overlay_21__0219c3b8(u8 *self) {
    s32 timer = *(s32 *)(self + 56);
    u8 *boss  = *(u8 **)(self + 4);
    u8 *tent  = *(u8 **)(self + 8);

    if (timer == 25) {
        u16 ang = FUN_overlay_21__0219b65c(tent);
        s32 idx = ((s32)ang >> 4) << 1;
        s32 dir[3], base_pos[3], scaled[3], center[3], off[3], pos[3];
        s16 scr[2];

        dir[0] = (s32)DAT_020ed83c[idx];
        dir[1] = 0;
        dir[2] = (s32)DAT_020ed83c[idx + 1];
        copy_vec3(base_pos, tent + 96);
        FUN_02091cc0(scaled, dir, (const s32 *)OV21_PTR(0x021a1490u));
        FUN_0203647c(center, base_pos, scaled);
        copy_vec3(self + 40, center);

        *(u16 *)(self + 52) = ang;
        if (*(s32 *)(self + 16) == 0) {
            *(u16 *)(self + 52) = (u16)(*(u16 *)(self + 52) - 0x471cu);
        } else {
            *(u16 *)(self + 52) = (u16)(*(u16 *)(self + 52) + 0x471cu);
        }
        idx = ((s32)(*(u16 *)(self + 52)) >> 4) << 1;
        dir[0] = (s32)DAT_020ed83c[idx];
        dir[1] = 0;
        dir[2] = (s32)DAT_020ed83c[idx + 1];
        FUN_02091cc0(off, dir, (const s32 *)OV21_PTR(0x021a1494u));
        FUN_0203647c(pos, (const s32 *)(self + 40), off);
        copy_vec3(self + 28, pos);

        *(s32 *)(self + 24) = FUN_02072650(boss, 2, 0, 0);
        FUN_02072750(boss, *(s32 *)(self + 24), (const s32 *)(self + 28));
        FUN_0207278c(boss, *(s32 *)(self + 24), (u32)(*(u16 *)(self + 52)));
        FUN_02090f74(scr, FUN_02090c20(), (const s32 *)(self + 28), 0);
        FUN_020c193c(26u, 10u, (s32)scr[0], (u32)(s32)scr[1], 4);
    } else if (timer > 25 && timer < 32) {
        if (*(s32 *)(self + 24) != -1) {
            s32 idx;
            s32 dir[3], off[3], pos[3];
            if (*(s32 *)(self + 16) == 0) {
                *(u16 *)(self + 52) = (u16)(*(u16 *)(self + 52) + 0x1000u);
            } else {
                *(u16 *)(self + 52) = (u16)(*(u16 *)(self + 52) - 0x1000u);
            }
            idx = ((s32)(*(u16 *)(self + 52)) >> 4) << 1;
            dir[0] = (s32)DAT_020ed83c[idx];
            dir[1] = 0;
            dir[2] = (s32)DAT_020ed83c[idx + 1];
            FUN_02091cc0(off, dir, (const s32 *)OV21_PTR(0x021a1494u));
            FUN_0203647c(pos, (const s32 *)(self + 40), off);
            copy_vec3(self + 28, pos);
            FUN_02072750(boss, *(s32 *)(self + 24), (const s32 *)(self + 28));
            FUN_0207278c(boss, *(s32 *)(self + 24), (u32)(*(u16 *)(self + 52)));
        }
    } else if (timer == 32) {
        if (*(s32 *)(self + 24) != -1) {
            FUN_02072724(boss, *(s32 *)(self + 24));
            *(s32 *)(self + 24) = -1;
        }
    }

    if (FUN_02040d2c(boss, *(u32 *)(self + 12))) {
        *(s32 *)(tent + 24) = 2;
    }
    *(s32 *)(self + 56) += 1;
}

void *FUN_overlay_21__0219c5dc(void *self) {
    FUN_overlay_21__0219b6e4();
    return self;
}

void FUN_overlay_21__0219c5fc(u8 *self) {
    u8 *tent = *(u8 **)(self + 8);
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 16) = *(s32 *)(tent + 40);
    *(s32 *)(self + 20) = *(s32 *)(tent + 8);
    *(s32 *)(self + 52) = 0;
}

void *FUN_overlay_21__0219c928(u8 *self) {
    *(void **)self = OV21_PTR(0x021a1524u);
    if (*(s32 *)(self + 28) != -1) {
        FUN_020bed1c(FUN_020be450(), *(u32 *)(self + 28));
        *(s32 *)(self + 28) = -1;
    }
    FUN_overlay_21__0219b6e4();
    return self;
}

void *FUN_overlay_21__0219c958(u8 *self) {
    *(void **)self = OV21_PTR(0x021a1524u);
    if (*(s32 *)(self + 28) != -1) {
        FUN_020bed1c(FUN_020be450(), *(u32 *)(self + 28));
        *(s32 *)(self + 28) = -1;
    }
    FUN_overlay_21__0219b6e4();
    FUN_020ba8ac(self);
    return self;
}

void FUN_overlay_21__0219c990(u8 *self) {
    u8 *tent = *(u8 **)(self + 8);
    *(s32 *)(self + 16) = *(s32 *)(tent + 40);
    *(s32 *)(self + 20) = *(s32 *)(tent + 8);
    *(s32 *)(self + 24) = 0;
    *(s32 *)(self + 32) = -1;
    FUN_02040c0c(*(void **)(self + 4), *(s32 *)(self + 16), 44, 0x1000, 10u);
    *(s32 *)(self + 12) = 0;
}

void FUN_overlay_21__0219ced8(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    *(s32 *)(boss + 272) = 0;
    if (*(s32 *)(self + 28) != -1) {
        FUN_020bed1c(FUN_020be450(), *(u32 *)(self + 28));
        *(s32 *)(self + 28) = -1;
    }
    if (*(u32 *)(self + 32) == FUN_0208546c()) {
        call_player_v46();
    }
}

void *FUN_overlay_21__0219cf60(void *self) {
    FUN_overlay_21__0219b6e4();
    return self;
}

void *FUN_overlay_21__0219d2b8(void *self) {
    FUN_overlay_21__0219b6e4();
    return self;
}

void FUN_overlay_21__0219d45c(u8 *self) {
    FUN_02043ea4(*(void **)(self + 4), *(s32 *)(self + 12), 0);
}

void *FUN_overlay_21__0219d488(void *self) {
    FUN_overlay_21__0219b6e4();
    return self;
}

void FUN_overlay_21__0219d614(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    s32 t = *(s32 *)(self + 16);

    if (t == 25) {
        FUN_02040c0c(boss, 2, 22, 0x1000, 0u);
        FUN_02043ea4(boss, 2, 1);
        FUN_overlay_21__021992a8(boss, OV21_S32(0x021a1620u), 1);
        *(s32 *)(self + 12) = 1;
    }
    if (*(s32 *)(self + 16) == 85) {
        FUN_02040c0c(boss, 2, 24, 0x1000, 0u);
        *(s32 *)(self + 12) = 3;
    }
    if (*(s32 *)(self + 16) == 90) {
        FUN_02040c0c(boss, 1, 22, 0x1000, 0u);
        FUN_02043ea4(boss, 1, 1);
        FUN_overlay_21__021992a8(boss, OV21_S32(0x021a1620u), 0);
        *(s32 *)(self + 12) = 4;
    }
    if (*(s32 *)(self + 16) == 150) {
        FUN_02040c0c(boss, 1, 24, 0x1000, 0u);
        *(s32 *)(self + 12) = 6;
    }
    if (*(s32 *)(self + 16) == 180) {
        FUN_02043ea4(boss, 0, 1);
        FUN_02040c0c(boss, 0, 0, 0x1000, 0u);
        *(u16 *)(boss + 264) = 0;
        *(u16 *)(boss + 68) = *(u16 *)(boss + 264);
        FUN_02037558(boss);
    }
    if (*(s32 *)(self + 16) == 220) {
        FUN_02035880(boss, 0, 4, 0, 0x1000);
        FUN_020358e8(boss, 0u, 4, (void *)0);
    }
    if (*(s32 *)(self + 16) == 230) {
        FUN_02035900(boss, 0, 4);
    }

    if (FUN_02040d2c(*(void **)(self + 4), 2u)) {
        s32 st = *(s32 *)(self + 12);
        if (st == 1) {
            FUN_02040c0c(boss, 2, 23, 0x1000, 0u);
            *(s32 *)(self + 12) = 2;
        } else if (st == 3) {
            FUN_02043ea4(boss, 2, 0);
        }
    }

    if (FUN_02040d2c(*(void **)(self + 4), 1u)) {
        s32 st = *(s32 *)(self + 12);
        if (st == 4) {
            FUN_02040c0c(boss, 1, 23, 0x1000, 0u);
            *(s32 *)(self + 12) = 5;
        } else if (st == 6) {
            FUN_02043ea4(boss, 1, 0);
        }
    }

    if (*(s32 *)(self + 16) == 240) {
        FUN_02037924(*(void **)(self + 8));
    }
    *(s32 *)(self + 16) += 1;
}

void FUN_overlay_21__0219d7a0(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    u8 *tentacles;
    s32 i;

    FUN_02040c0c(boss, 0, 1, 0x1000, 0u);
    FUN_02044570(boss, 0, 1);
    FUN_02044570(boss, 1, 1);
    *(s32 *)(*(u8 **)(self + 8) + 128) = 1;
    FUN_02051128(DAT_0210e24c);
    FUN_02096b08(FUN_02096488(), *(void **)(boss + 12));

    tentacles = *(u8 **)(boss + 236);
    for (i = 0; i < 4; i++) {
        *(s32 *)(tentacles + i * 188 + 24) = 1;
    }

    FUN_02043ea4(boss, 0, 1);
    *(u16 *)(boss + 264) = 0;
    *(u16 *)(boss + 68) = *(u16 *)(boss + 264);
    FUN_02037558(boss);
    FUN_02035900(boss, 0, 4);
}

void FUN_overlay_21__0219d8fc(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    if (*(s32 *)(self + 12) == 30) {
        FUN_02040c0c(boss, 5, 43, 0x1000, 0u);
        FUN_02043ea4(boss, 5, 1);
    }
    if (*(s32 *)(self + 12) == 30) {
        FUN_02043ea4(boss, 0, 1);
        FUN_02040c0c(boss, 0, 0, 0x1000, 0u);
        *(u16 *)(boss + 264) = 0;
        *(u16 *)(boss + 68) = 0;
        *(u16 *)(boss + 266) = 0;
        FUN_02037558(boss);
    }
    if (FUN_02040d2c(*(void **)(self + 4), 6u)) {
        FUN_02040c0c(boss, 6, 44, 0x1000, 0u);
    }
    if (FUN_02040d2c(*(void **)(self + 4), 5u)) {
        FUN_02040c0c(boss, 5, 44, 0x1000, 0u);
    }
    if (*(s32 *)(self + 12) == 90) {
        FUN_02037924(*(void **)(self + 8));
    }
    *(s32 *)(self + 12) += 1;
}

void FUN_overlay_21__0219d9ac(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    u8 *tentacles;
    s32 i;

    FUN_02044570(boss, 0, 1);
    FUN_02044570(boss, 11, 1);
    FUN_02044570(boss, 12, 1);
    FUN_02044570(boss, 13, 1);
    FUN_02044570(boss, 14, 1);
    *(s32 *)(*(u8 **)(self + 8) + 128) = 1;
    tentacles = *(u8 **)(boss + 236);
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            *(s32 *)(tentacles + i * 188 + 24) = 2;
        }
    }
}

void FUN_overlay_21__0219dc5c(u8 *self) {
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 32) = -1;
    *(s32 *)(self + 36) = -1;
    *(s32 *)(self + 28) = 0;
}

void FUN_overlay_21__0219e434(u8 *self) {
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *t = *(u8 **)(self + 12) + i * 188;
        *(s32 *)(t + 28) = 0;
        *(s32 *)(t + 36) = 0;
    }
}

void FUN_overlay_21__0219e538(u8 *self) {
    u32 st = *(u32 *)(self + 12);
    u8 *boss = *(u8 **)(self + 4);
    u8 *ctx  = *(u8 **)(self + 8);

    switch (st) {
    case 0:
        *(s32 *)(ctx + 128) = 1;
        FUN_02037924(ctx);
        break;
    case 1: {
        u16 cur_ang = *(u16 *)(boss + 264);
        s32 done = 0;
        s32 target[3];
        if (FUN_overlay_21__0219a7c4(ctx, target)) {
            s32 base_pos[3], diff[3];
            u16 delta, step;
            s16 scr[2];
            copy_vec3(base_pos, boss + 252);
            diff[0] = target[0] - base_pos[0];
            diff[1] = target[1] - base_pos[1];
            diff[2] = target[2] - base_pos[2];
            if (diff[0] != 0 || diff[1] != 0 || diff[2] != 0) {
                FUN_0205c8cc(diff, diff);
            }
            delta = (u16)(FUN_0205c9e4(diff[0], diff[2]) - 0x8000u - cur_ang);
            if (delta >= 0x8000u) {
                delta = (u16)(0x10000u - (u32)delta);
            }
            step = *(u16 *)(self + 20);
            if (step < 0x200u) {
                step = (u16)(step + 17u);
                *(u16 *)(self + 20) = step;
            }
            step = *(u16 *)(self + 20);
            if (delta < step) {
                *(u16 *)(self + 20) = 0;
                done = 1;
            } else {
                delta = step;
            }
            if (*(s32 *)(boss + 232) == 1) {
                delta = (u16)(0x10000u - (u32)delta);
            }
            *(u16 *)(boss + 264) = (u16)(cur_ang + delta);
            if ((*(s32 *)(self + 24) % 3) == 0) {
                FUN_overlay_21__021992a8(boss, OV21_S32(0x021a17a4u), -1);
            }
            FUN_02090f74(scr, FUN_02090c20(), base_pos, 0);
            FUN_020c1d7c(26, 13, (s32)scr[0], (u32)(s32)scr[1], 4);
        } else {
            done = 1;
        }
        if (done) {
            s32 i;
            *(s32 *)(self + 12) = 2;
            for (i = 0; i < 2; i++) {
                u8 *t = *(u8 **)(self + 16) + i * 188;
                if (*(s32 *)(t + 20) != 12) {
                    *(s32 *)(t + 24) = 9;
                    *(s32 *)(*(u8 **)(self + 16) + i * 188 + 124) = *(s32 *)(ctx + 140);
                }
            }
            *(s32 *)(self + 24) = 0;
        }
        *(s32 *)(self + 24) += 1;
        break;
    }
    case 2:
        if (FUN_overlay_21__0219911c(boss, 7u)) {
            *(s32 *)(self + 12) = 3;
        }
        break;
    case 3: {
        u16 cur_ang = *(u16 *)(boss + 264);
        u16 target_ang = (u16)((*(u32 *)(ctx + 136) << 29) >> 16);
        u16 delta = (u16)(target_ang - cur_ang);
        s32 rev = 0;
        s32 done = 0;
        u16 step;
        if (delta >= 0x8000u) {
            delta = (u16)(0x10000u - (u32)delta);
            rev = 1;
        }
        step = *(u16 *)(self + 20);
        if (step < 0x200u) {
            step = (u16)(step + 17u);
            *(u16 *)(self + 20) = step;
        }
        step = *(u16 *)(self + 20);
        if (delta < step) {
            done = 1;
        } else {
            delta = step;
        }
        if (rev) {
            delta = (u16)(0x10000u - (u32)delta);
        }
        *(u16 *)(boss + 264) = (u16)(cur_ang + delta);
        if ((*(s32 *)(self + 24) % 3) == 0) {
            FUN_overlay_21__021992a8(boss, OV21_S32(0x021a17a4u), -1);
        }
        if (done) {
            *(s32 *)(ctx + 128) = 1;
            FUN_02037924(ctx);
        }
        *(s32 *)(self + 24) += 1;
        break;
    }
    default:
        break;
    }
}

void FUN_overlay_21__0219e74c(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    s32 i;
    *(s32 *)(ctx + 192) = *(s32 *)(ctx + 136);
    for (i = 0; i < 4; i++) {
        u8 *t = *(u8 **)(self + 16) + i * 188;
        *(s32 *)(t + 28) = 0;
        *(s32 *)(t + 36) = 0;
        *(s32 *)(t + 132) = 0;
    }
}

void FUN_overlay_21__0219e9e4(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    s32 i;
    if (*(s32 *)(self + 20) != -1) {
        FUN_02075068(boss, *(s32 *)(self + 20));
        *(s32 *)(self + 20) = -1;
    }
    if (*(s32 *)(self + 24) != -1) {
        FUN_02072724(boss, *(s32 *)(self + 24));
        *(s32 *)(self + 24) = -1;
    }
    for (i = 0; i < 4; i++) {
        u8 *t = *(u8 **)(self + 16) + i * 188;
        *(s32 *)(t + 68) = *(s32 *)OV21_PTR(0x021a17f8u);
        *(s32 *)(t + 28) = 0;
        *(s32 *)(t + 36) = 0;
        FUN_02044570(boss, *(s32 *)(t + 44), 1);
        FUN_02044570(boss, *(s32 *)(t + 48), 1);
    }
}

void FUN_overlay_21__0219ec58(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    u8 *ctx  = *(u8 **)(self + 8);
    u8 *tentacles = *(u8 **)(boss + 236);
    s32 i;

    *(s32 *)(ctx + 128) = 1;
    *(s32 *)(ctx + 192) = *(s32 *)(self + 28);
    if (*(s32 *)(self + 24) != -1) {
        FUN_02075068(boss, *(s32 *)(self + 24));
        *(s32 *)(self + 24) = -1;
    }
    for (i = 0; i < 4; i++) {
        u8 *t = tentacles + i * 188;
        *(s32 *)(t + 28) = 0;
        *(s32 *)(t + 36) = 0;
    }
}

void FUN_overlay_21__0219ed14(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(s32 *)(ctx + 184) = 0;
    *(s32 *)(ctx + 188) = 0;
    *(s32 *)(ctx + 128) = 1;
}

void FUN_overlay_21__0219ed84(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    u8 *boss = *(u8 **)(self + 4);

    if (st == 0) {
        s32 pos[3];
        s32 step = *(s32 *)OV21_PTR(0x021a1884u);
        s32 limit = *(s32 *)OV21_PTR(0x021a1880u);
        copy_vec3(pos, boss + 240);
        *(s32 *)(self + 16) += step;
        pos[1] -= step;
        copy_vec3(boss + 240, pos);
        if (*(s32 *)(self + 16) >= limit) {
            FUN_02043ea4(boss, 0, 0);
            copy_vec3(boss + 240, DAT_020fc958);
            FUN_02037568(boss);
            *(s32 *)(self + 12) = 1;
        }
    } else if (st == 1) {
        if (*(u32 *)(self + 20) > 60u) {
            FUN_02037924(*(void **)(self + 8));
        }
        *(s32 *)(self + 20) += 1;
    }
}

void FUN_overlay_21__0219efa4(u8 *self) {
    FUN_overlay_21__0219a7d0(*(void **)(self + 8));
}

void FUN_overlay_21__0219f030(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(s32 *)(ctx + 168) = -1;
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 24) = -1;
    *(s32 *)(self + 16) = 0;
    *(s32 *)(self + 20) = 0;
}

void FUN_overlay_21__0219f934(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    u8 *ctx  = *(u8 **)(self + 8);

    if (*(s32 *)(self + 12) == 0) {
        u32 t = *(u32 *)(self + 32);
        if (t == 10u) {
            void *p = FUN_02039200(FUN_020352a4(DAT_02108cf4, *(u32 *)(self + 28)));
            if (p && !FUN_0203ae60(p)) {
                FUN_02094860(p);
            }
        } else if (t > 10u && t < 20u) {
            void *p = FUN_02039200(FUN_020352a4(DAT_02108cf4, *(u32 *)(self + 28)));
            if (p) {
                s32 idx = ((s32)(*(u16 *)(boss + 68)) >> 4) << 1;
                s32 spd = OV21_S32(0x021a19e0u);
                *(s32 *)(self + 16) += fx_mul((s32)DAT_020ed83c[idx], spd);
                *(s32 *)(self + 24) += fx_mul((s32)DAT_020ed83c[idx + 1], spd);
                FUN_02037ff0(p, (const s32 *)(self + 16));
            }
        }
    }

    if (FUN_02040d2c(boss, 0u)) {
        s32 st = *(s32 *)(self + 12);
        if (st == 0) {
            FUN_02040c0c(boss, 0, 4, 0x1000, 0u);
            *(s32 *)(self + 12) = 1;
        } else if (st == 1) {
            void *p = FUN_02039200(FUN_020352a4(DAT_02108cf4, *(u32 *)(self + 28)));
            if (p) {
                if (!FUN_0203ae60(p)) {
                    FUN_02094878(p);
                }
                if (*(u32 *)(self + 28) == FUN_0208546c()) {
                    call_player_v46();
                }
            }
            *(s32 *)(ctx + 128) = 1;
            FUN_02037924(ctx);
            *(s32 *)(self + 32) = 0;
        }
    }
    *(s32 *)(self + 32) += 1;
}

void FUN_overlay_21__0219fa8c(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    u8 *tentacles = *(u8 **)(*(u8 **)(self + 4) + 236);
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *t = tentacles + i * 188;
        if (i < 2) {
            *(s32 *)(t + 24) = 1;
        }
        *(s32 *)(t + 28) = 0;
        *(s32 *)(t + 36) = 0;
    }
    *(s32 *)(ctx + 248) = 1;
}

void FUN_overlay_21__0219fd28(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    u8 *ctx  = *(u8 **)(self + 8);
    u8 *tentacles = *(u8 **)(boss + 236);
    s32 i;

    if (FUN_02039200(FUN_020352a4(DAT_02108cf4, *(u32 *)(self + 28)))) {
        if (*(u32 *)(self + 28) == FUN_0208546c()) {
            call_player_v46();
        }
    }
    for (i = 0; i < 4; i++) {
        u8 *t = tentacles + i * 188;
        if (i < 2) {
            *(s32 *)(t + 24) = 1;
        }
        *(s32 *)(t + 28) = 0;
        *(s32 *)(t + 36) = 0;
    }
    if (*(s32 *)(self + 32) != -1) {
        FUN_02075068(boss, *(s32 *)(self + 32));
        *(s32 *)(self + 32) = -1;
    }
    *(s32 *)(ctx + 248) = 1;
}

void FUN_overlay_21__0219feb8(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    u8 *boss = *(u8 **)(self + 4);

    if (st == 0) {
        u32 t = *(u32 *)(self + 16);
        if (t == 20u) {
            if (*(s32 *)(self + 20) != -1) {
                u8 *eff = (u8 *)FUN_02075040(boss, *(s32 *)(self + 20));
                if (eff) {
                    *(u32 *)(eff + 228) |= 32u;
                    *(s32 *)(eff + 180) = 160;
                    FUN_0204b4d4(eff);
                }
            }
            FUN_020c1d7c(26, 17, 0, 0u, 4);
        }
        t = *(u32 *)(self + 16);
        if (t >= 20u && t < 110u) {
            s32 pos[3];
            copy_vec3(pos, boss + 240);
            pos[1] -= *(s32 *)OV21_PTR(0x021a1a54u);
            copy_vec3(boss + 240, pos);
        } else if (t == 110u) {
            FUN_02043ea4(boss, 0, 0);
            copy_vec3(boss + 240, DAT_020fc958);
            FUN_02037568(boss);
        } else if (t == 180u) {
            *(s32 *)(self + 12) = 1;
            *(s32 *)(self + 16) = 0;
        }
    } else if (st == 1) {
        if (FUN_02075090(boss) && *(s32 *)(boss + 216) == 0 && *(s32 *)(boss + 220) == 0) {
            *(u32 *)(boss + 148) |= 0x10000u;
        }
    }
    *(s32 *)(self + 16) += 1;
}

/* =========================================================================
 * 25 empty (bx lr) ov021 vtable methods
 * ========================================================================= */
void FUN_overlay_21__0219b6d4(void *self) { (void)self; }
void FUN_overlay_21__0219b71c(void *self) { (void)self; }
void FUN_overlay_21__0219b720(void *self) { (void)self; }
void FUN_overlay_21__0219b724(void *self) { (void)self; }
void FUN_overlay_21__0219d39c(void *self) { (void)self; }
void FUN_overlay_21__0219d82c(void *self) { (void)self; }
void FUN_overlay_21__0219da0c(void *self) { (void)self; }
void FUN_overlay_21__0219e2c4(void *self) { (void)self; }
void FUN_overlay_21__0219e3c4(void *self) { (void)self; }
void FUN_overlay_21__0219e454(void *self) { (void)self; }
void FUN_overlay_21__0219e780(void *self) { (void)self; }
void FUN_overlay_21__0219ea60(void *self) { (void)self; }
void FUN_overlay_21__0219eca0(void *self) { (void)self; }
void FUN_overlay_21__0219ed2c(void *self) { (void)self; }
void FUN_overlay_21__0219eebc(void *self) { (void)self; }
void FUN_overlay_21__0219efb0(void *self) { (void)self; }
void FUN_overlay_21__0219f01c(void *self) { (void)self; }
void FUN_overlay_21__0219f020(void *self) { (void)self; }
void FUN_overlay_21__0219f43c(void *self) { (void)self; }
void FUN_overlay_21__0219f51c(void *self) { (void)self; }
void FUN_overlay_21__0219f8c0(void *self) { (void)self; }
void FUN_overlay_21__0219fac4(void *self) { (void)self; }
void FUN_overlay_21__0219fda8(void *self) { (void)self; }
void FUN_overlay_21__0219ffd4(void *self) { (void)self; }
void FUN_overlay_21__0219ffd8(void *self) { (void)self; }
