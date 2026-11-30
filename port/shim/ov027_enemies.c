/* Native macOS port implementations for ov027 (Makara Ruins enemies).
 * Implements the Ghidra-missed ov027 enemy factory (0x02199928), its
 * constructor (0x0219987c), packet/callback helpers (0x02197fc4, 0x021986ac,
 * 0x02199cf0), and all 70 Ghidra-missed ov027 vtable slots (49 empty bx-lr +
 * 21 non-trivial). Total: 75 functions.
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;

extern u8 g_ov027_mem[];
#define OV27_PTR(addr)  (g_ov027_mem + ((u32)(addr) - 0x02197f80u))
#define OV27_S32(addr)  (*(s32 *)OV27_PTR(addr))
#define OV27_U32(addr)  (*(u32 *)OV27_PTR(addr))

/* ARM9 external globals & callees */
extern s32   DAT_020ed09c;
extern s32   DAT_020ed0a0;
extern s32   DAT_020fc958[3];

extern void *FUN_020352dc(void *, u32, u32);
extern s32   FUN_02036c34(void *);
extern void  FUN_02036f08(void *, u32);
extern s32   FUN_020370b8(void *, s32, s32 *);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040ce8(void *, u32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern s32   FUN_02040d44(void *, s32);
extern s32   FUN_02041474(void *, s32);
extern void  FUN_02043ea4(void *, s32, s32);
extern void  FUN_02043f30(void *, u32, const s32 *);
extern void  FUN_020445a8(void *, s32, s32);
extern s32   FUN_0205c86c(const s32 *);
extern void  FUN_0205c8cc(const s32 *, s32 *);
extern void  FUN_02072724(void *, s32);
extern void  FUN_02075068(void *, s32);
extern s32   FUN_02075090(void *);
extern s32   FUN_02078188(s32);
extern s32   FUN_02078198(s32);
extern void *FUN_02091cc0(s32 *, const s32 *, const s32 *);
extern void *FUN_020ba894(u32);
extern void  FUN_020bbfbc(s32 *, s32);
extern void  FUN_020bce3c(void *);

/* Banked src/ov027/ callees */
extern void  FUN_overlay_27__0219a008(void *);
extern s32   FUN_overlay_27__0219a1f0(void *, s32 *);
extern void  FUN_overlay_27__0219aac4(void *, const s32 *);
extern void  FUN_overlay_27__0219ab04(void *, const s32 *);
extern void  FUN_overlay_27__0219b600(void *, const s32 *);
extern void  FUN_overlay_27__0219b640(void *, const s32 *);
extern s32   FUN_overlay_27__0219b664(void *);

/* =========================================================================
 * Enemy factory (DAT_020f24c0[22]) + constructor (0219987c)
 * ========================================================================= */

void *FUN_overlay_27__0219987c(u8 *self, u32 owner) {
    FUN_020352dc(self, owner, 22u);
    *(void **)self = OV27_PTR(0x0219c480u);
    *(s32 *)(self + 212) = 0;
    *(s32 *)(self + 216) = -1;
    *(s32 *)(self + 220) = -1;
    return self;
}

void *FUN_overlay_27__02199928(u32 owner, u32 kind) {
    void *p = FUN_020ba894(224u);
    (void)kind;
    if (p) {
        return FUN_overlay_27__0219987c((u8 *)p, owner);
    }
    return p;
}

/* =========================================================================
 * Packet / aggro / callback helpers (021986ac, 02197fc4, 02199cf0)
 * ========================================================================= */

int FUN_overlay_27__021986ac(u8 *self, s32 target_id) {
    if (FUN_02078188(target_id) || FUN_02078198(target_id)) {
        *(s32 *)(self + 52) = target_id;
    }
    *(u32 *)(self + 48) = OV27_U32(0x0219c28cu);
    *(u32 *)(self + 64) = 0u;
    return 0;
}

void FUN_overlay_27__02197fc4(u8 *self, const u8 *packet) {
    (void)FUN_overlay_27__021986ac(*(u8 **)(self + 16), *(const s32 *)(packet + 12));
}

void FUN_overlay_27__02199cf0(u8 *self) {
    struct {
        u8  b0;
        u8  b1;
        u8  b2;
        u8  b3;
        u32 id;
        u8  b8;
        u8  pad[3];
    } pkt;
    pkt.b0 = 3u;
    pkt.b1 = 0u;
    pkt.b2 = 4u;
    pkt.b3 = 0u;
    pkt.id = *(u32 *)(self + 12);
    pkt.b8 = 0u;
    pkt.pad[0] = 0u;
    pkt.pad[1] = 0u;
    pkt.pad[2] = 0u;
    FUN_020bce3c(&pkt);
}

/* =========================================================================
 * 21 non-trivial ov027 state-machine vtable methods
 * ========================================================================= */

void FUN_overlay_27__021986dc(u8 *self) {
    FUN_02040c0c(*(void **)(self + 4), 0, 0, 0x1000, 0u);
}

void FUN_overlay_27__021987cc(u8 *self) {
    u8 *ctx   = *(u8 **)(self + 8);
    u8 *owner = *(u8 **)(self + 4);
    s32 dt;
    s32 state;

    if (*(u32 *)(ctx + 44) & 2u) {
        FUN_02037924(ctx);
        return;
    }

    dt = FUN_02036c34(owner);
    state = *(s32 *)(self + 12);
    if (state == 0) {
        if (FUN_02040ce8(owner, 0u, 0u)) {
            *(s32 *)(self + 12) = 1;
        }
    } else if (state == 1) {
        s32 elapsed = *(s32 *)(self + 16) + dt;
        *(s32 *)(self + 16) = elapsed;
        if (elapsed >= OV27_S32(0x0219c2f8u)) {
            FUN_02040c0c(owner, 0, 8, 8 << 9, 0u);
            *(s32 *)(self + 12) = 2;
        }
    } else if (state == 2) {
        if (FUN_02040d2c(owner, 0u)) {
            FUN_02037924(ctx);
        }
    }
}

void FUN_overlay_27__02198dd8(u8 *self) {
    void *owner = *(void **)(self + 4);
    FUN_02075068(owner, *(s32 *)(self + 20));
    *(s32 *)(self + 20) = DAT_020ed09c;
    FUN_02072724(owner, *(s32 *)(self + 24));
    *(s32 *)(self + 24) = DAT_020ed0a0;
}

void FUN_overlay_27__02199330(u8 *self) {
    void *owner = *(void **)(self + 4);
    FUN_02075068(owner, *(s32 *)(self + 24));
    *(s32 *)(self + 24) = DAT_020ed09c;
    FUN_02072724(owner, *(s32 *)(self + 28));
    *(s32 *)(self + 28) = DAT_020ed0a0;
}

void FUN_overlay_27__0219a684(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(u32 *)(ctx + 92) &= ~1u;
    *(s32 *)(ctx + 84) = 1;
}

void FUN_overlay_27__0219a6d0(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(s32 *)(ctx + 84) = (*(u32 *)(ctx + 92) & 2u) ? 5 : 1;
}

void FUN_overlay_27__0219a854(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(u32 *)(ctx + 92) &= ~1u;
    *(s32 *)(ctx + 84) = 1;
}

void FUN_overlay_27__0219a8bc(u8 *self) {
    void *owner = *(void **)(self + 4);
    if (*(s32 *)(self + 12) > *(s32 *)(self + 16)) {
        if (FUN_02041474(owner, 0)) {
            FUN_02037924(*(void **)(self + 8));
        }
    }
    *(s32 *)(self + 12) += FUN_02036c34(owner);
}

void FUN_overlay_27__0219a8ec(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 84) = 2;
}

void FUN_overlay_27__0219a98c(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx   = *(u8 **)(self + 8);
    s32 target[3];
    s32 phase;

    target[0] = DAT_020fc958[0];
    target[1] = DAT_020fc958[1];
    target[2] = DAT_020fc958[2];

    phase = *(s32 *)(self + 28);
    if (phase == 0) {
        *(s32 *)(self + 20) += OV27_S32(0x0219c5e0u);
        FUN_02043f30(owner, 0u, (const s32 *)(self + 16));
        if (*(s32 *)(self + 12) == 29) {
            *(s32 *)(self + 28) = 1;
            *(s32 *)(self + 12) = 0;
        }
    } else if (phase == 1) {
        s32 owner_pos[3];
        if (*(u32 *)(self + 12) > 300u || *(s32 *)(ctx + 96) != 0) {
            FUN_02037924(ctx);
        }
        owner_pos[0] = *(s32 *)(owner + 56);
        owner_pos[1] = *(s32 *)(owner + 60);
        owner_pos[2] = *(s32 *)(owner + 64);
        if (FUN_overlay_27__0219a1f0(ctx, target)) {
            s32 diff[3];
            diff[0] = target[0] - owner_pos[0];
            diff[1] = target[1] - owner_pos[1];
            diff[2] = target[2] - owner_pos[2];
            if (FUN_0205c86c(diff) < OV27_S32(0x0219c5e4u)) {
                *(s32 *)(self + 28) = 2;
                *(s32 *)(self + 12) = 0;
            }
        }
    } else if (phase == 2) {
        if (*(u32 *)(self + 12) > 15u) {
            FUN_02037924(ctx);
        }
    }

    *(u32 *)(self + 12) += 1u;
}

void FUN_overlay_27__0219aa60(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    if (*(s32 *)(ctx + 96) == 0) {
        FUN_overlay_27__0219a008(ctx);
    }
}

void FUN_overlay_27__0219ae90(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_27__0219af70(u8 *self) {
    void *owner = *(void **)(self + 4);
    FUN_overlay_27__0219ab04(owner, (const s32 *)(self + 12));
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_27__0219af94(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 68) = -1;
}

void FUN_overlay_27__0219b0c8(u8 *self) {
    u32 phase = *(u32 *)(self + 12);
    u8 *owner = *(u8 **)(self + 4);
    if (phase == 0u) {
        FUN_overlay_27__0219aac4(owner, (const s32 *)(self + 16));
        if (FUN_02040d2c(owner, 0u)) {
            FUN_02043ea4(owner, 0, 0);
            FUN_02036f08(owner, 1u);
            *(u32 *)(self + 12) = 1u;
        }
    } else if (phase == 1u) {
        if (FUN_02075090(owner)) {
            *(u32 *)(owner + 148) |= 0x00010000u;
        }
    }
}

void FUN_overlay_27__0219b2ac(u8 *self) {
    void *owner = *(void **)(self + 4);
    u32 count;
    if (FUN_02041474(owner, 0)) {
        *(u32 *)(self + 12) += 1u;
    }
    count = *(u32 *)(self + 12);
    if (count < *(u32 *)(self + 16)) {
        FUN_overlay_27__0219aac4(owner, (const s32 *)(self + 24));
        FUN_overlay_27__0219ab04(owner, (const s32 *)(self + 36));
    } else if (count < *(u32 *)(self + 20)) {
        FUN_overlay_27__0219ab04(owner, (const s32 *)(self + 36));
    } else {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_27__0219b4e8(u8 *self) {
    u8 *ctx   = *(u8 **)(self + 8);
    u8 *owner = *(u8 **)(self + 4);
    s32 dir[3];
    s32 v1[3], v2[3];
    u16 ang;

    if (!FUN_020370b8(owner, *(s32 *)(ctx + 76), dir)) {
        FUN_02037924(ctx);
        return;
    }
    ang = *(const u16 *)OV27_PTR(0x0219bf2cu + (u32)(*(s32 *)(self + 12) * 2));
    if (dir[0] || dir[1] || dir[2]) {
        FUN_0205c8cc(dir, dir);
    }
    FUN_020bbfbc(dir, (s32)(u32)ang);
    FUN_02091cc0(v1, dir, (const s32 *)OV27_PTR(0x0219c748u));
    FUN_overlay_27__0219b640(owner, v1);
    FUN_02091cc0(v2, dir, (const s32 *)OV27_PTR(0x0219c74cu));
    FUN_overlay_27__0219b600(owner, v2);
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(ctx);
    }
}

void FUN_overlay_27__0219bbe8(u8 *self) {
    void *owner = *(void **)(self + 4);
    if (FUN_overlay_27__0219b664(owner) == 1) {
        FUN_overlay_27__0219b600(owner, (const s32 *)(self + 12));
    }
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_27__0219bc18(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_27__0219bcd4(u8 *self) {
    void *owner = *(void **)(self + 4);
    FUN_overlay_27__0219b600(owner, (const s32 *)(self + 12));
    FUN_overlay_27__0219b640(owner, (const s32 *)(self + 24));
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_27__0219bdd8(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 76) = -1;
}

/* =========================================================================
 * 49 empty (bx lr) ov027 vtable methods
 * ========================================================================= */
void FUN_overlay_27__02198708(void *self) { (void)self; }
void FUN_overlay_27__0219870c(void *self) { (void)self; }
void FUN_overlay_27__02198784(void *self) { (void)self; }
void FUN_overlay_27__02198788(void *self) { (void)self; }
void FUN_overlay_27__02198860(void *self) { (void)self; }
void FUN_overlay_27__02198864(void *self) { (void)self; }
void FUN_overlay_27__02198e04(void *self) { (void)self; }
void FUN_overlay_27__0219935c(void *self) { (void)self; }
void FUN_overlay_27__02199540(void *self) { (void)self; }
void FUN_overlay_27__02199544(void *self) { (void)self; }
void FUN_overlay_27__021995ac(void *self) { (void)self; }
void FUN_overlay_27__021995b0(void *self) { (void)self; }
void FUN_overlay_27__021995d4(void *self) { (void)self; }
void FUN_overlay_27__021995d8(void *self) { (void)self; }
void FUN_overlay_27__021995dc(void *self) { (void)self; }
void FUN_overlay_27__02199618(void *self) { (void)self; }
void FUN_overlay_27__0219961c(void *self) { (void)self; }
void FUN_overlay_27__0219a260(void *self) { (void)self; }
void FUN_overlay_27__0219a4d8(void *self) { (void)self; }
void FUN_overlay_27__0219a4dc(void *self) { (void)self; }
void FUN_overlay_27__0219a694(void *self) { (void)self; }
void FUN_overlay_27__0219a6f0(void *self) { (void)self; }
void FUN_overlay_27__0219a790(void *self) { (void)self; }
void FUN_overlay_27__0219a794(void *self) { (void)self; }
void FUN_overlay_27__0219a864(void *self) { (void)self; }
void FUN_overlay_27__0219a8f4(void *self) { (void)self; }
void FUN_overlay_27__0219aa70(void *self) { (void)self; }
void FUN_overlay_27__0219aea0(void *self) { (void)self; }
void FUN_overlay_27__0219afa0(void *self) { (void)self; }
void FUN_overlay_27__0219afdc(void *self) { (void)self; }
void FUN_overlay_27__0219afe0(void *self) { (void)self; }
void FUN_overlay_27__0219b124(void *self) { (void)self; }
void FUN_overlay_27__0219b128(void *self) { (void)self; }
void FUN_overlay_27__0219b2fc(void *self) { (void)self; }
void FUN_overlay_27__0219b300(void *self) { (void)self; }
void FUN_overlay_27__0219b3bc(void *self) { (void)self; }
void FUN_overlay_27__0219b3c0(void *self) { (void)self; }
void FUN_overlay_27__0219b578(void *self) { (void)self; }
void FUN_overlay_27__0219b57c(void *self) { (void)self; }
void FUN_overlay_27__0219bc28(void *self) { (void)self; }
void FUN_overlay_27__0219bd04(void *self) { (void)self; }
void FUN_overlay_27__0219bd08(void *self) { (void)self; }
void FUN_overlay_27__0219bde4(void *self) { (void)self; }
void FUN_overlay_27__0219be20(void *self) { (void)self; }
void FUN_overlay_27__0219be24(void *self) { (void)self; }
void FUN_overlay_27__0219beb0(void *self) { (void)self; }
void FUN_overlay_27__0219beb4(void *self) { (void)self; }
void FUN_overlay_27__0219bf0c(void *self) { (void)self; }
void FUN_overlay_27__0219bf10(void *self) { (void)self; }
