/* Native macOS port implementations for ov031 (Mother Trinity Boss).
 * Implements both EnemyFactoryTable entries (0x0219b070 for eid=66 Mother Trinity,
 * 0x0219968c for eid=67 Mother Trinity Piece), the unbanked projectile update
 * (0x0219c0e0), the auto-stubbed state sync handler (0x0219a658), all 4 non-tail
 * odd Thumb pointer targets (0x0219884c, 0x0219a740, 0x0219a9bc, 0x0219b500),
 * the transitive missing callee (0x0219bfac), and all 45 Ghidra-missed ov031
 * vtable slots (28 empty bx-lr + 17 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov031_mem[];
#define OV31_PTR(addr)  (g_ov031_mem + ((u32)(addr) - 0x02197f80u))
#define OV31_S32(addr)  (*(s32 *)OV31_PTR(addr))

/* ARM9 external globals */
extern s32   DAT_020fc988;
extern void *DAT_0210e24c;

/* ARM9 external callees */
extern void *FUN_0200c594(void *, void *(*)(void *), void *);
extern void  FUN_02035408(s32 *, s32, s32, s32);
extern void *FUN_02036848(s32 *, const s32 *);
extern s32   FUN_02036c34(void *);
extern void  FUN_02036f08(void *, u32);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern void *FUN_0204225c(void *, s32);
extern s32   FUN_0204260c(void *, u32, s32 *, s32 *);
extern void  FUN_02043ea4(void *, s32, s32);
extern void  FUN_02044570(void *, s32, s32);
extern void  FUN_02046bdc(void *, s32);
extern s32   FUN_02047440(void *);
extern s32   FUN_0204770c(void *);
extern void *FUN_0204daa8(s32);
extern void  FUN_02051128(void *);
extern s32   FUN_02075090(void *);
extern void *FUN_02090c20(void);
extern void  FUN_02090f74(s16 *, void *, const s32 *, s32);
extern void *FUN_020ba894(u32);
extern void  FUN_020c1d7c(s32, s32, s32, u32, s32);

/* Banked src/ov031/ callees */
extern void  FUN_overlay_31__0219886c(void *);
extern u16   FUN_overlay_31__02198fd8(void *);
extern void *FUN_overlay_31__02199440(void *, u32, u32);
extern void  FUN_overlay_31__0219982c(void *, const s8 *);
extern s32   FUN_overlay_31__0219a638(void *, s32);
extern void *FUN_overlay_31__0219a750(void *);
extern void *FUN_overlay_31__0219a768(void *);
extern void  FUN_overlay_31__0219a844(s32 *, void *, const s8 *);
extern void *FUN_overlay_31__0219af64(void *, u32, u32);
extern void  FUN_overlay_31__0219b318(void *);
extern void  FUN_overlay_31__0219b640(void *);
extern void  FUN_overlay_31__0219b9b0(void *, s32 *, s32 *, s32);
extern void  FUN_overlay_31__0219b9f8(void *, void *);
extern s32   FUN_overlay_31__0219bfa4(void *, s32);
extern void  FUN_overlay_31__0219bfcc(void *, const void *);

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

/* Forward declarations for internal ov031 shims */
void FUN_overlay_31__0219a740(u8 *self);
void FUN_overlay_31__0219b500(u8 *self);
void FUN_overlay_31__0219bfac(u8 *self, u32 cmd, u32 arg, u32 rot);

/* =========================================================================
 * Enemy factories (DAT_020f24c0[66] Mother Trinity, DAT_020f24c0[67] Piece)
 * ========================================================================= */

void *FUN_overlay_31__0219b070(u32 owner, u32 kind) {
    void *p = FUN_020ba894(324u);
    if (p) {
        return FUN_overlay_31__0219af64(p, owner, kind);
    }
    return p;
}

void *FUN_overlay_31__0219968c(u32 owner, u32 kind) {
    void *p = FUN_020ba894(292u);
    if (p) {
        return FUN_overlay_31__02199440(p, owner, kind);
    }
    return p;
}

/* =========================================================================
 * Non-tail odd Thumb pointer targets, sync/packet handlers & transitive callee
 * ========================================================================= */

void FUN_overlay_31__0219884c(u8 *self, const s32 *pos, s32 scalar) {
    if (*(s32 *)self != 5) {
        *(s32 *)self = 1;
        *(s32 *)(self + 12) = 0;
        *(s32 *)(self + 16) = scalar;
        copy_vec3(self + 32, pos);
    }
}

void FUN_overlay_31__0219a658(u8 *self, u32 state_id, s32 cell_arg, u32 rot_arg) {
    u8 *actor = *(u8 **)(self + 4);
    void *mgr = *(void **)OV31_PTR(0x0219d0a0u);
    s8 cell = (s8)cell_arg;

    if (!mgr) {
        u32 *guard = (u32 *)OV31_PTR(0x0219d0a4u);
        if ((*guard & 1u) == 0u) {
            FUN_overlay_31__0219a750(OV31_PTR(0x0219d0b4u));
            FUN_0200c594(OV31_PTR(0x0219d0b4u), FUN_overlay_31__0219a768, OV31_PTR(0x0219d130u));
            *guard |= 1u;
        }
        mgr = OV31_PTR(0x0219d0b4u);
    }

    *(u32 *)(self + 84) = state_id;
    if (*(s8 *)(self + 92) == cell) {
        s32 pos[3];
        FUN_overlay_31__0219a844(pos, mgr, &cell);
        copy_vec3(actor + 56, pos);
        if (cell != *(s8 *)(actor + 220)) {
            FUN_overlay_31__0219982c(actor, &cell);
        }
    } else {
        *(s8 *)(self + 92) = cell;
    }

    if ((u32)(*(u16 *)(self + 94)) == rot_arg) {
        *(u16 *)(actor + 68) = (u16)rot_arg;
    } else {
        *(u16 *)(self + 94) = (u16)rot_arg;
    }

    FUN_02037924(self);
}

void FUN_overlay_31__0219a740(u8 *self) {
    *(u16 *)(self + 96) = 0xffffu;
}

void FUN_overlay_31__0219a9bc(u8 *self, const u8 *packet) {
    u8 *ai = *(u8 **)(self + 16);
    if (ai && packet[12] < 9u) {
        FUN_overlay_31__0219bfac(ai, (u32)packet[12], (u32)packet[13], (u32)(*(const u16 *)(packet + 14)));
    }
}

void FUN_overlay_31__0219b500(u8 *self) {
    copy_vec3(self + 56, OV31_PTR(0x0219cf40u));
    *(u16 *)(self + 68) = 0;
}

void FUN_overlay_31__0219bfac(u8 *self, u32 cmd, u32 arg, u32 rot) {
    *(u32 *)(self + 92) = cmd;
    *(u32 *)(self + 104) = arg;
    *(u16 *)(self + 102) = (u16)rot;
    FUN_02037924(self);
}

/* =========================================================================
 * 18 non-trivial ov031 vtable methods (17 Ghidra-missed + 0x0219c0e0)
 * ========================================================================= */

void FUN_overlay_31__02197f80(u8 *self) {
    FUN_02040c0c(*(void **)(self + 4), 0, 2, 0x1000, 0u);
}

void FUN_overlay_31__02198154(u8 *self) {
    FUN_02040c0c(*(void **)(self + 4), 0, 4, 0x1000, 0u);
}

void FUN_overlay_31__02198198(u8 *self) {
    FUN_overlay_31__0219bfcc(*(void **)(self + 8), OV31_PTR(0x0219cb6cu));
}

void FUN_overlay_31__02198688(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    FUN_02040c0c(actor, *(s32 *)(actor + 224), 5, 0x1000, 0u);
    FUN_overlay_31__0219886c(actor + 240);
}

void FUN_overlay_31__021986b0(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    s32 slot = *(s32 *)(actor + 224);
    if (FUN_02040d2c(actor, (u32)slot)) {
        if (!FUN_overlay_31__0219a638(*(void **)(self + 8), 1)) {
            FUN_02040c0c(actor, slot, 0, 0x1000, 0u);
        }
    }
}

void FUN_overlay_31__02198cd0(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    FUN_02044570(actor, *(s32 *)(actor + 232), 1);
    if (*(s32 *)(self + 12) != 0) {
        copy_vec3(actor + 56, self + 16);
    }
}

void FUN_overlay_31__02198ef8(u8 *self) {
    FUN_overlay_31__0219a740(*(u8 **)(self + 8));
}

void FUN_overlay_31__02198f74(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    *(u16 *)(actor + 68) = FUN_overlay_31__02198fd8(self);
    if (DAT_020fc988 >= *(s32 *)(self + 16)) {
        *(u16 *)(actor + 68) = *(u16 *)(self + 14);
        FUN_overlay_31__0219a638(*(void **)(self + 8), 4);
        *(s32 *)(self + 16) = OV31_S32(0x0219cc94u);
    }
    *(s32 *)(self + 16) -= FUN_02036c34(actor);
}

void FUN_overlay_31__02198fc4(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    FUN_02044570(actor, *(s32 *)(actor + 232), 1);
}

void FUN_overlay_31__021990a0(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    if (DAT_020fc988 >= *(s32 *)(self + 12)) {
        FUN_overlay_31__0219a638(*(void **)(self + 8), 2);
        *(s32 *)(self + 12) = OV31_S32(0x0219ccb4u);
    }
    *(s32 *)(self + 12) -= FUN_02036c34(actor);
}

void FUN_overlay_31__0219941c(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    FUN_02044570(actor, *(s32 *)(actor + 232), 1);
}

void FUN_overlay_31__0219aa70(u8 *self) {
    u8 *boss = *(u8 **)(self + 4);
    if (DAT_020fc988 >= *(s32 *)(self + 12)) {
        FUN_overlay_31__0219bfa4(*(void **)(self + 8), 2);
        *(s32 *)(self + 12) = OV31_S32(0x0219ce24u);
    }
    *(s32 *)(self + 12) -= FUN_02036c34(boss);
}

void FUN_overlay_31__0219aab0(u8 *self) {
    (void)self;
    FUN_02051128(DAT_0210e24c);
}

void FUN_overlay_31__0219ab44(u8 *self) {
    FUN_overlay_31__0219b500(*(u8 **)(self + 4));
}

void FUN_overlay_31__0219abb0(u8 *self) {
    FUN_overlay_31__0219b318(*(void **)(self + 4));
}

void FUN_overlay_31__0219ac40(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    u8 *boss = *(u8 **)(self + 4);
    if (st == 0) {
        if (FUN_02040d2c(boss, 0u)) {
            FUN_02043ea4(boss, 0, 0);
            FUN_02043ea4(boss, 2, 0);
            FUN_02036f08(boss, 1u);
            *(s32 *)(self + 12) = 1;
        }
    } else if (st == 1) {
        if (FUN_02075090(boss)) {
            *(u32 *)(boss + 148) |= 0x10000u;
        }
    }
}

void FUN_overlay_31__0219ad50(u8 *self) {
    FUN_overlay_31__0219b640(*(void **)(self + 4));
}

s32 FUN_overlay_31__0219c0e0(u8 *self) {
    s32 res = FUN_02047440(self);
    if (res != 0) {
        FUN_overlay_31__0219b9f8(*(void **)(self + 260), self + 92);
        return res;
    }
    if (FUN_0204770c(self) == 0) {
        return res;
    }
    if (*(s32 *)(self + 148) > (55 << 12)) {
        void *owner_mdl = *(void **)(self + 48);
        s32 i;
        for (i = 0; i < 5; i++) {
            void *slot = FUN_0204225c(owner_mdl, i);
            if (slot) {
                FUN_02046bdc(slot, 0x1ccd);
            }
        }
    }
    {
        const s32 *cfg = (const s32 *)OV31_PTR(0x0219d028u);
        if (cfg[0] > *(s32 *)(self + 148)) {
            u8 *target = (u8 *)FUN_0204daa8(*(s32 *)(self + 264));
            if (target) {
                void *mdl = *(void **)(target + 140);
                if (mdl) {
                    s32 mtx43[12];
                    s32 mtx33[9];
                    s32 pos[3];
                    FUN_0204260c(mdl, 0u, mtx43, mtx33);
                    FUN_02035408(pos, mtx43[9], mtx43[10], mtx43[11]);
                    copy_vec3(self + 92, pos);
                }
            }
        } else if (*(s32 *)(self + 268) == 0) {
            s32 dir[3];
            s32 start_pos[3];
            *(s32 *)(self + 268) = 1;
            dir[0] = 0;
            dir[1] = cfg[1];
            dir[2] = 0;
            start_pos[0] = fx_mul(dir[0], -0x5000);
            start_pos[1] = fx_mul(dir[1], -0x5000);
            start_pos[2] = fx_mul(dir[2], -0x5000);
            FUN_02036848(start_pos, (const s32 *)(self + 92));
            FUN_overlay_31__0219b9b0(*(void **)(self + 260), start_pos, dir, 15);
        }
    }
    {
        s32 pos[3];
        s16 scr[2];
        copy_vec3(pos, self + 92);
        FUN_02090f74(scr, FUN_02090c20(), pos, 1);
        FUN_020c1d7c(28, 28, (s32)scr[0], (u32)(s32)scr[1], 4);
    }
    return res;
}

/* =========================================================================
 * 28 empty (bx lr) ov031 vtable methods
 * ========================================================================= */
void FUN_overlay_31__02197fc8(void *self) { (void)self; }
void FUN_overlay_31__02197fcc(void *self) { (void)self; }
void FUN_overlay_31__021981a8(void *self) { (void)self; }
void FUN_overlay_31__021986ec(void *self) { (void)self; }
void FUN_overlay_31__021986f0(void *self) { (void)self; }
void FUN_overlay_31__02198cf8(void *self) { (void)self; }
void FUN_overlay_31__02198db4(void *self) { (void)self; }
void FUN_overlay_31__02198db8(void *self) { (void)self; }
void FUN_overlay_31__02198eb0(void *self) { (void)self; }
void FUN_overlay_31__02198eb4(void *self) { (void)self; }
void FUN_overlay_31__02198ef4(void *self) { (void)self; }
void FUN_overlay_31__02198f04(void *self) { (void)self; }
void FUN_overlay_31__02199044(void *self) { (void)self; }
void FUN_overlay_31__021990e0(void *self) { (void)self; }
void FUN_overlay_31__021990e4(void *self) { (void)self; }
void FUN_overlay_31__02199430(void *self) { (void)self; }
void FUN_overlay_31__0219aac0(void *self) { (void)self; }
void FUN_overlay_31__0219ab50(void *self) { (void)self; }
void FUN_overlay_31__0219abbc(void *self) { (void)self; }
void FUN_overlay_31__0219ac9c(void *self) { (void)self; }
void FUN_overlay_31__0219aca0(void *self) { (void)self; }
void FUN_overlay_31__0219acf4(void *self) { (void)self; }
void FUN_overlay_31__0219acf8(void *self) { (void)self; }
void FUN_overlay_31__0219ad5c(void *self) { (void)self; }
void FUN_overlay_31__0219adb0(void *self) { (void)self; }
void FUN_overlay_31__0219adb4(void *self) { (void)self; }
void FUN_overlay_31__0219af50(void *self) { (void)self; }
void FUN_overlay_31__0219af54(void *self) { (void)self; }
