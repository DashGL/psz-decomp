/* Native macOS port implementations for ov030 (Dark Shrine enemies:
 * Zaphobos/Zaphobos Dyna, Eulid/Eulidveil/Eulad/Euladveil, Arkzein/Arkzein R).
 * Implements the Ghidra-missed ov030 helper (0x02199e88) and all 43
 * Ghidra-missed ov030 vtable slots (36 empty bx-lr + 7 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;

extern u8 g_ov030_mem[];
#define OV30_PTR(addr)  (g_ov030_mem + ((u32)(addr) - 0x02197f80u))
#define OV30_S32(addr)  (*(s32 *)OV30_PTR(addr))

/* ARM9 external globals */
extern s16   DAT_020ed83c[];
extern s32   DAT_020fc988;

/* ARM9 external callees */
extern void *FUN_02034b8c(void *, u32);
extern void  FUN_02036348(void *, const u32 *, const u32 *);
extern s32   FUN_02036c34(void *);
extern void  FUN_02037390(u32 *, s32 *);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern void  FUN_020445a8(void *, s32, s32);
extern s32   FUN_02078188(s32);
extern s32   FUN_02078198(s32);
extern void  FUN_0208e67c(void *);
extern void  FUN_02092654(s32 *, s32 *);

/* Banked src/ov030/ callees */
extern s32   FUN_overlay_30__02199ab4(void *, void *);
extern void  FUN_overlay_30__0219a7d0(void *);

/* =========================================================================
 * Ghidra-missed ov030 target/AI reset helper (called by 021995f0 / 02199640)
 * ========================================================================= */

s32 FUN_overlay_30__02199e88(u8 *self, s32 target_id) {
    if (FUN_02078188(target_id) != 0 || FUN_02078198(target_id) != 0) {
        *(s32 *)(self + 80) = target_id;
    }
    *(s32 *)(self + 76) = OV30_S32(0x0219aff4u);
    *(s32 *)(self + 88) = 0;
    FUN_0208e67c(self + 32);
    return 0;
}

/* =========================================================================
 * 7 non-trivial ov030 state-machine vtable methods
 * ========================================================================= */

void FUN_overlay_30__02197f80(u8 *self) {
    void *owner = *(void **)(self + 4);
    FUN_02040c0c(owner, 0, 0, 0x1000, 0u);
    FUN_020445a8(owner, 0, 0);
}

void FUN_overlay_30__02197fbc(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_30__021981d0(u8 *self) {
    void *owner = *(void **)(self + 4);
    if (DAT_020fc988 >= *(s32 *)(self + 12)) {
        u8 *ctx = *(u8 **)(self + 8);
        *(s32 *)(ctx + 72) = 1;
        FUN_02037924(ctx);
    }
    *(s32 *)(self + 12) -= FUN_02036c34(owner);
}

void FUN_overlay_30__021994a0(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_30__0219a3b0(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    void *owner = *(void **)(self + 4);

    if (st == 0) {
        if (FUN_02040d2c(owner, 0u)) {
            FUN_02040c0c(owner, 0, 1, 0x1000, 0u);
            *(s32 *)(self + 12) = 1;
        }
    } else if (st == 1) {
        s32 t = *(s32 *)(self + 16) + FUN_02036c34(owner);
        *(s32 *)(self + 16) = t;
        if (t >= OV30_S32(0x0219b054u)) {
            FUN_02037924(*(void **)(self + 8));
        }
    }
}

void FUN_overlay_30__0219a4ac(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    void *owner = *(void **)(self + 4);

    if (st == 0) {
        if (FUN_02040d2c(owner, 0u)) {
            FUN_02040c0c(owner, 0, 1, 0x1000, 0u);
            *(s32 *)(self + 12) = 1;
        }
    } else if (st == 1) {
        s32 t = *(s32 *)(self + 16) + FUN_02036c34(owner);
        *(s32 *)(self + 16) = t;
        if (t >= OV30_S32(0x0219b090u)) {
            FUN_02037924(*(void **)(self + 8));
        }
    }
}

void FUN_overlay_30__0219a6c8(u8 *self) {
    void *ctx = *(void **)(self + 8);
    u8 *owner = *(u8 **)(self + 4);
    s32 st = *(s32 *)(self + 12);

    if (st == 0) {
        s32 stop = 0;
        u16 ang;
        s32 idx;
        s32 probe[3];

        if (*(s32 *)(self + 16) == 0) {
            s32 target_pos[3];
            if (FUN_overlay_30__02199ab4(ctx, target_pos)) {
                s32 diff[3];
                u32 dist;
                FUN_02036348(diff, (const u32 *)(owner + 56), (const u32 *)target_pos);
                FUN_02037390(&dist, diff);
                if ((s32)dist <= OV30_S32(0x0219b0ecu)) {
                    stop = 1;
                }
            }
        }

        ang = *(u16 *)(self + 28);
        idx = ((s32)(u32)ang >> 4) << 1;
        probe[0] = (s32)DAT_020ed83c[idx];
        probe[1] = 0;
        probe[2] = (s32)DAT_020ed83c[idx + 1];
        FUN_02092654(probe, (s32 *)OV30_PTR(0x0219b0e8u));
        probe[0] += *(s32 *)(owner + 56);
        probe[1] += *(s32 *)(owner + 60);
        probe[2] += *(s32 *)(owner + 64);
        if (!FUN_02034b8c(probe, 256u)) {
            stop = 1;
        }

        if (stop || *(s32 *)(self + 24) >= *(s32 *)(self + 20)) {
            FUN_02040c0c(owner, 0, 10, 0x1000, 0u);
            *(s32 *)(self + 12) = 1;
        } else {
            FUN_overlay_30__0219a7d0(self);
        }
        *(s32 *)(self + 24) += FUN_02036c34(owner);
    } else if (st == 1) {
        if (FUN_02040d2c(owner, 0u)) {
            FUN_02037924(ctx);
        }
    }
}

/* =========================================================================
 * 36 empty (bx lr) ov030 vtable slots
 * ========================================================================= */
void FUN_overlay_30__02197fcc(void *p) { (void)p; }
void FUN_overlay_30__0219809c(void *p) { (void)p; }
void FUN_overlay_30__021980a0(void *p) { (void)p; }
void FUN_overlay_30__021980dc(void *p) { (void)p; }
void FUN_overlay_30__021980e0(void *p) { (void)p; }
void FUN_overlay_30__0219816c(void *p) { (void)p; }
void FUN_overlay_30__02198170(void *p) { (void)p; }
void FUN_overlay_30__02198208(void *p) { (void)p; }
void FUN_overlay_30__0219820c(void *p) { (void)p; }
void FUN_overlay_30__02198490(void *p) { (void)p; }
void FUN_overlay_30__02198494(void *p) { (void)p; }
void FUN_overlay_30__02198a1c(void *p) { (void)p; }
void FUN_overlay_30__02198a20(void *p) { (void)p; }
void FUN_overlay_30__02198a5c(void *p) { (void)p; }
void FUN_overlay_30__02198a60(void *p) { (void)p; }
void FUN_overlay_30__02198aec(void *p) { (void)p; }
void FUN_overlay_30__02198af0(void *p) { (void)p; }
void FUN_overlay_30__02198b98(void *p) { (void)p; }
void FUN_overlay_30__02198b9c(void *p) { (void)p; }
void FUN_overlay_30__02198d64(void *p) { (void)p; }
void FUN_overlay_30__02198e94(void *p) { (void)p; }
void FUN_overlay_30__021994b0(void *p) { (void)p; }
void FUN_overlay_30__0219a40c(void *p) { (void)p; }
void FUN_overlay_30__0219a410(void *p) { (void)p; }
void FUN_overlay_30__0219a470(void *p) { (void)p; }
void FUN_overlay_30__0219a474(void *p) { (void)p; }
void FUN_overlay_30__0219a508(void *p) { (void)p; }
void FUN_overlay_30__0219a50c(void *p) { (void)p; }
void FUN_overlay_30__0219a548(void *p) { (void)p; }
void FUN_overlay_30__0219a54c(void *p) { (void)p; }
void FUN_overlay_30__0219a5fc(void *p) { (void)p; }
void FUN_overlay_30__0219a600(void *p) { (void)p; }
void FUN_overlay_30__0219a7cc(void *p) { (void)p; }
void FUN_overlay_30__0219a8e8(void *p) { (void)p; }
void FUN_overlay_30__0219ab04(void *p) { (void)p; }
void FUN_overlay_30__0219ab08(void *p) { (void)p; }
