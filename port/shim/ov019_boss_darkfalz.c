/* Native macOS port implementations for ov019 (Dark Shrine final boss: Dark Falz).
 * Implements all 30 Ghidra-missed ov019 vtable/PMF slots (24 empty bx-lr + 6 non-trivial:
 * packet relay 0x02198b04, intro update 0x0219b844, death update 0x0219bf48,
 * altitude/orb attack update 0x0219c2b4, altitude snap 0x0219c7a4, barrier cleanup 0x0219c98c).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;

extern u8 g_ov019_mem[];
#define OV19_PTR(addr)  (g_ov019_mem + ((u32)(addr) - 0x02197f80u))
#define OV19_S32(addr)  (*(s32 *)OV19_PTR(addr))

/* ARM9 external callees */
extern void  FUN_02036f08(void *, u32);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040d44(void *, s32);
extern void  FUN_02043ea4(void *, s32, s32);
extern void *FUN_020ba894(u32);

/* Banked src/ov019/ callees */
extern void  FUN_overlay_19__021981f4(void *, s32 *);
extern s32   FUN_overlay_19__02198294(void *);
extern s32   FUN_overlay_19__021982a8(void *);
extern s32   FUN_overlay_19__021982bc(void *);
extern s32   FUN_overlay_19__02198418(void *);
extern s32   FUN_overlay_19__02198438(void *, void *);
extern void  FUN_overlay_19__021989dc(void *);
extern s32   FUN_overlay_19__02198a1c(void *);
extern void *FUN_overlay_19__0219a778(void *, const s32 *);
extern void  FUN_overlay_19__0219b0b8(void *, s8 *);

static inline void copy_vec3(void *dst, const void *src) {
    s32 *d = (s32 *)dst;
    const s32 *s = (const s32 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

/* =========================================================================
 * 6 non-trivial ov019 boss vtable / PMF methods
 * ========================================================================= */

void FUN_overlay_19__02198b04(u8 *self, u8 *msg) {
    FUN_overlay_19__0219b0b8(*(void **)(self + 16), (s8 *)(msg + 12));
}

void FUN_overlay_19__0219b844(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    s32 cnt = *(s32 *)(self + 12);
    s32 pos[3];
    s32 target_y;

    if (cnt < 30) {
        *(s32 *)(self + 12) = cnt + 1;
        return;
    }
    if (cnt == 30) {
        FUN_02040c0c(owner, 0, 0, -1, 0u);
        *(s32 *)(self + 12) = cnt + 1;
    }

    copy_vec3(pos, owner + 56);
    target_y = OV19_S32(0x0219d398u);
    if (target_y > pos[1]) {
        s32 step_y = OV19_S32(0x0219d394u);
        s32 dy = (target_y > pos[1] + step_y) ? step_y : (target_y - pos[1]);
        s32 delta[3];
        delta[0] = 0;
        delta[1] = dy;
        delta[2] = 0;
        FUN_overlay_19__021981f4(owner, delta);
    }

    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_19__0219bf48(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    u8 *owner = *(u8 **)(self + 4);

    if (st == 0) {
        if (FUN_02040d44(owner, 0)) {
            FUN_overlay_19__021989dc(owner);
            *(s32 *)(self + 12) = 1;
        }
    } else if (st == 1) {
        if (!FUN_overlay_19__02198a1c(owner)) {
            FUN_02043ea4(owner, 0, 0);
            FUN_02036f08(owner, 1u);
            *(u32 *)(owner + 148) |= 0x10000u;
            FUN_02037924(*(void **)(self + 8));
            *(s32 *)(self + 12) = 2;
        }
    }
}

void FUN_overlay_19__0219c2b4(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);

    if (FUN_overlay_19__02198294(owner) == 1 || FUN_overlay_19__021982a8(owner) == 1) {
        s32 pos[3];
        s32 cur_y, ny, min_y, max_y;
        s32 delta[3];

        copy_vec3(pos, owner + 56);
        cur_y = pos[1];
        ny = cur_y + *(s32 *)(self + 12);
        min_y = OV19_S32(0x0219d470u);
        max_y = OV19_S32(0x0219d474u);
        if (ny <= min_y) {
            ny = min_y;
        }
        if (ny >= max_y) {
            ny = max_y;
        }
        delta[0] = 0;
        delta[1] = ny - cur_y;
        delta[2] = 0;
        FUN_overlay_19__021981f4(owner, delta);
    }

    if (FUN_overlay_19__021982bc(owner) == 1 && FUN_overlay_19__02198418(owner) == 1) {
        s32 pos[3];
        void *child;
        copy_vec3(pos, owner + 56);
        child = FUN_020ba894(52u);
        if (child) {
            child = FUN_overlay_19__0219a778(child, pos);
        }
        FUN_overlay_19__02198438(owner, child);
    }

    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_19__0219c7a4(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    *(s32 *)(owner + 60) = *(s32 *)(self + 12);
}

void FUN_overlay_19__0219c98c(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    *(s32 *)(owner + 404) = 0;
    *(s32 *)(owner + 384) = 0;
}

/* =========================================================================
 * 24 empty (bx lr) ov019 vtable slots
 * ========================================================================= */
void FUN_overlay_19__0219b93c(void *p) { (void)p; }
void FUN_overlay_19__0219b9c0(void *p) { (void)p; }
void FUN_overlay_19__0219ba9c(void *p) { (void)p; }
void FUN_overlay_19__0219bbe0(void *p) { (void)p; }
void FUN_overlay_19__0219bdf8(void *p) { (void)p; }
void FUN_overlay_19__0219be08(void *p) { (void)p; }
void FUN_overlay_19__0219be0c(void *p) { (void)p; }
void FUN_overlay_19__0219be10(void *p) { (void)p; }
void FUN_overlay_19__0219be14(void *p) { (void)p; }
void FUN_overlay_19__0219be7c(void *p) { (void)p; }
void FUN_overlay_19__0219be80(void *p) { (void)p; }
void FUN_overlay_19__0219bfac(void *p) { (void)p; }
void FUN_overlay_19__0219bfb0(void *p) { (void)p; }
void FUN_overlay_19__0219c090(void *p) { (void)p; }
void FUN_overlay_19__0219c270(void *p) { (void)p; }
void FUN_overlay_19__0219c410(void *p) { (void)p; }
void FUN_overlay_19__0219c7d0(void *p) { (void)p; }
void FUN_overlay_19__0219cb34(void *p) { (void)p; }
void FUN_overlay_19__0219cbb8(void *p) { (void)p; }
void FUN_overlay_19__0219cc68(void *p) { (void)p; }
void FUN_overlay_19__0219ccbc(void *p) { (void)p; }
void FUN_overlay_19__0219ccc0(void *p) { (void)p; }
void FUN_overlay_19__0219cd28(void *p) { (void)p; }
void FUN_overlay_19__0219cd2c(void *p) { (void)p; }
