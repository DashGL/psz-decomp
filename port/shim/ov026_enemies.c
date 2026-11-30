/* Native macOS port implementations for ov026 (Rioh Snowfield enemies:
 * Usanny/Usanimere, Reyhound/Stagg, Hildegigas/Hildeghigas).
 * Implements all 67 Ghidra-missed ov026 vtable slots (48 empty bx-lr + 19 non-trivial).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov026_mem[];
#define OV26_PTR(addr)  (g_ov026_mem + ((u32)(addr) - 0x02197f80u))
#define OV26_S32(addr)  (*(s32 *)OV26_PTR(addr))

/* ARM9 external callees */
extern void  FUN_02036368(s32 *);
extern s32   FUN_020370b8(void *, s32, s32 *);
extern void  FUN_02037924(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern s32   FUN_02040d44(void *, s32);
extern s32   FUN_02041474(void *, s32);
extern void  FUN_020445a8(void *, s32, s32);
extern void  FUN_0205c8cc(const s32 *, s32 *);
extern void *FUN_02091cc0(s32 *, const s32 *, const s32 *);
extern void  FUN_020bbfbc(s32 *, s32);

/* Banked src/ov026/ callees */
extern u16   FUN_overlay_26__02198824(void *, const s32 *, u32, u32);
extern void  FUN_overlay_26__02198d48(void *, const s32 *);
extern void  FUN_overlay_26__02198d88(void *, const s32 *);
extern s32   FUN_overlay_26__02198dac(void *);
extern void  FUN_overlay_26__02199730(void *, const s32 *);
extern void  FUN_overlay_26__02199770(void *, const s32 *);
extern s32   FUN_overlay_26__02199794(void *);
extern s32   FUN_overlay_26__021997a8(void *);
extern s32   FUN_overlay_26__021997d0(void *);
extern s32   FUN_overlay_26__021997e4(void *);
extern void  FUN_overlay_26__0219a4b4(void *, const s32 *);
extern void  FUN_overlay_26__0219a4f4(void *, const s32 *);
extern s32   FUN_overlay_26__0219a518(void *);

/* =========================================================================
 * 19 non-trivial ov026 state-machine vtable methods
 * ========================================================================= */

void FUN_overlay_26__02198340(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_26__02198618(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    FUN_overlay_26__02198824(owner, (const s32 *)(self + 12), 6u << 6, 0u);
    if (FUN_02040d2c(owner, 0u)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_26__02198644(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 76) = 3;
}

void FUN_overlay_26__02198c30(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    u8 *owner = *(u8 **)(self + 4);
    s32 dir[3];
    u16 ang;
    s32 v1[3], v2[3];

    if (!FUN_020370b8(owner, *(s32 *)(ctx + 76), dir)) {
        FUN_02037924(ctx);
        return;
    }
    ang = *(u16 *)OV26_PTR(0x0219afd8u + (u32)(*(s32 *)(self + 12) * 2));
    if (dir[0] || dir[1] || dir[2]) {
        FUN_0205c8cc(dir, dir);
    }
    FUN_020bbfbc(dir, (s32)(u32)ang);
    FUN_02091cc0(v1, dir, (const s32 *)OV26_PTR(0x0219b41cu));
    FUN_overlay_26__02198d88(owner, v1);
    FUN_02091cc0(v2, dir, (const s32 *)OV26_PTR(0x0219b420u));
    FUN_overlay_26__02198d48(owner, v2);
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(ctx);
    }
}

void FUN_overlay_26__02199330(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    if (FUN_overlay_26__02198dac(owner) == 1) {
        FUN_overlay_26__02198d48(owner, (const s32 *)(self + 12));
    }
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_26__02199360(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_26__0219941c(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    FUN_overlay_26__02198d48(owner, (const s32 *)(self + 12));
    FUN_overlay_26__02198d88(owner, (const s32 *)(self + 24));
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_26__02199520(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 76) = -1;
}

void FUN_overlay_26__02199d2c(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_26__02199e3c(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = -1;
}

void FUN_overlay_26__02199f9c(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx = *(u8 **)(self + 8);

    if (FUN_overlay_26__021997a8(owner) == 1) {
        s32 dir[3];
        if (FUN_020370b8(owner, *(s32 *)(ctx + 80), dir) == 1) {
            s32 v1[3], v2[3];
            FUN_02036368(dir);
            FUN_02091cc0(v1, dir, (const s32 *)OV26_PTR(0x0219b68cu));
            *(s32 *)(self + 24) = v1[0];
            *(s32 *)(self + 28) = v1[1];
            *(s32 *)(self + 32) = v1[2];
            FUN_02091cc0(v2, dir, (const s32 *)OV26_PTR(0x0219b690u));
            *(s32 *)(self + 12) = v2[0];
            *(s32 *)(self + 16) = v2[1];
            *(s32 *)(self + 20) = v2[2];
        }
        FUN_overlay_26__02199770(owner, (const s32 *)(self + 24));
    }

    if (FUN_overlay_26__02199794(owner) == 1) {
        s32 damp = OV26_S32(0x0219b688u);
        FUN_overlay_26__02199730(owner, (const s32 *)(self + 12));
        *(s32 *)(self + 12) = (s32)((((s64)*(s32 *)(self + 12) * (s64)damp) + 0x800) >> 12);
        *(s32 *)(self + 16) = (s32)((((s64)*(s32 *)(self + 16) * (s64)damp) + 0x800) >> 12);
        *(s32 *)(self + 20) = (s32)((((s64)*(s32 *)(self + 20) * (s64)damp) + 0x800) >> 12);
    }

    if (FUN_02041474(owner, 0)) {
        s32 cnt = *(s32 *)(self + 36) + 1;
        *(s32 *)(self + 36) = cnt;
        if (cnt == 3) {
            FUN_02040c0c(owner, 0, 5, 4096, 0u);
        } else if (cnt == 4) {
            FUN_02037924(ctx);
        }
    }
}

void FUN_overlay_26__0219a0bc(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = -1;
}

void FUN_overlay_26__0219a218(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    if (FUN_overlay_26__021997e4(owner) == 1) {
        FUN_overlay_26__02199770(owner, (const s32 *)(self + 24));
    }
    if (FUN_overlay_26__021997d0(owner) == 1) {
        FUN_overlay_26__02199730(owner, (const s32 *)(self + 12));
    }
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_26__0219a25c(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 80) = -1;
}

void FUN_overlay_26__0219a390(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    u8 *owner = *(u8 **)(self + 4);
    s32 dir[3];
    u16 ang;
    s32 v1[3], v2[3];

    if (!FUN_020370b8(owner, *(s32 *)(ctx + 76), dir)) {
        FUN_02037924(ctx);
        return;
    }
    ang = *(u16 *)OV26_PTR(0x0219afe0u + (u32)(*(s32 *)(self + 12) * 2));
    if (dir[0] || dir[1] || dir[2]) {
        FUN_0205c8cc(dir, dir);
    }
    FUN_020bbfbc(dir, (s32)(u32)ang);
    FUN_02091cc0(v1, dir, (const s32 *)OV26_PTR(0x0219b710u));
    FUN_overlay_26__0219a4f4(owner, v1);
    FUN_02091cc0(v2, dir, (const s32 *)OV26_PTR(0x0219b714u));
    FUN_overlay_26__0219a4b4(owner, v2);
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(ctx);
    }
}

void FUN_overlay_26__0219ac38(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    if (FUN_overlay_26__0219a518(owner) == 1) {
        FUN_overlay_26__0219a4b4(owner, (const s32 *)(self + 12));
    }
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_26__0219ac68(u8 *self) {
    FUN_020445a8(*(void **)(self + 4), 0, 1);
}

void FUN_overlay_26__0219ad78(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    FUN_overlay_26__0219a4b4(owner, (const s32 *)(self + 12));
    FUN_overlay_26__0219a4f4(owner, (const s32 *)(self + 24));
    if (FUN_02040d44(owner, 0)) {
        FUN_02037924(*(void **)(self + 8));
    }
}

void FUN_overlay_26__0219ae94(u8 *self) {
    *(s32 *)(*(u8 **)(self + 8) + 76) = -1;
}

/* =========================================================================
 * 48 empty (bx lr) ov026 vtable slots
 * ========================================================================= */
void FUN_overlay_26__02198350(void *p) { (void)p; }
void FUN_overlay_26__021984dc(void *p) { (void)p; }
void FUN_overlay_26__021984fc(void *p) { (void)p; }
void FUN_overlay_26__02198538(void *p) { (void)p; }
void FUN_overlay_26__0219853c(void *p) { (void)p; }
void FUN_overlay_26__021985c8(void *p) { (void)p; }
void FUN_overlay_26__021985cc(void *p) { (void)p; }
void FUN_overlay_26__0219864c(void *p) { (void)p; }
void FUN_overlay_26__0219898c(void *p) { (void)p; }
void FUN_overlay_26__02198990(void *p) { (void)p; }
void FUN_overlay_26__02198b04(void *p) { (void)p; }
void FUN_overlay_26__02198b08(void *p) { (void)p; }
void FUN_overlay_26__02198cc0(void *p) { (void)p; }
void FUN_overlay_26__02198cc4(void *p) { (void)p; }
void FUN_overlay_26__02199370(void *p) { (void)p; }
void FUN_overlay_26__0219944c(void *p) { (void)p; }
void FUN_overlay_26__02199450(void *p) { (void)p; }
void FUN_overlay_26__0219952c(void *p) { (void)p; }
void FUN_overlay_26__02199568(void *p) { (void)p; }
void FUN_overlay_26__0219956c(void *p) { (void)p; }
void FUN_overlay_26__021995f8(void *p) { (void)p; }
void FUN_overlay_26__021995fc(void *p) { (void)p; }
void FUN_overlay_26__0219969c(void *p) { (void)p; }
void FUN_overlay_26__021996a0(void *p) { (void)p; }
void FUN_overlay_26__02199d3c(void *p) { (void)p; }
void FUN_overlay_26__02199e48(void *p) { (void)p; }
void FUN_overlay_26__02199e84(void *p) { (void)p; }
void FUN_overlay_26__02199e88(void *p) { (void)p; }
void FUN_overlay_26__02199f10(void *p) { (void)p; }
void FUN_overlay_26__02199f14(void *p) { (void)p; }
void FUN_overlay_26__0219a0c8(void *p) { (void)p; }
void FUN_overlay_26__0219a124(void *p) { (void)p; }
void FUN_overlay_26__0219a128(void *p) { (void)p; }
void FUN_overlay_26__0219a180(void *p) { (void)p; }
void FUN_overlay_26__0219a184(void *p) { (void)p; }
void FUN_overlay_26__0219a268(void *p) { (void)p; }
void FUN_overlay_26__0219a420(void *p) { (void)p; }
void FUN_overlay_26__0219a424(void *p) { (void)p; }
void FUN_overlay_26__0219ac78(void *p) { (void)p; }
void FUN_overlay_26__0219ada8(void *p) { (void)p; }
void FUN_overlay_26__0219adac(void *p) { (void)p; }
void FUN_overlay_26__0219aea0(void *p) { (void)p; }
void FUN_overlay_26__0219aedc(void *p) { (void)p; }
void FUN_overlay_26__0219aee0(void *p) { (void)p; }
void FUN_overlay_26__0219af68(void *p) { (void)p; }
void FUN_overlay_26__0219af6c(void *p) { (void)p; }
void FUN_overlay_26__0219afc4(void *p) { (void)p; }
void FUN_overlay_26__0219afc8(void *p) { (void)p; }
