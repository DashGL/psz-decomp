/* Native macOS port implementations for ov022 (Oblivion City Paru / Arca Plant bosses:
 * Humilias [enemy ID 63] and Chaos & Mobius [enemy ID 65]).
 * Implements auto_stubs.c entry FUN_overlay_22__02199238, 24 transitive Ghidra-missed
 * internal ov022 callees, and all 82 Ghidra-missed tail-referenced ov022 vtable/PMF
 * methods (62 non-trivial + 20 empty bx-lr).
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov022_mem[];
#define OV22_PTR(addr)  (g_ov022_mem + ((u32)(addr) - 0x02197f80u))
#define OV22_S32(addr)  (*(s32 *)OV22_PTR(addr))
#define OV22_U32(addr)  (*(u32 *)OV22_PTR(addr))

/* ARM9 external globals */
extern s32   DAT_020ed09c;
extern s16   DAT_020ed83c[];
extern s32   DAT_020fc958[3];
extern u8    DAT_0211a3c4[];
extern u8    DAT_0211a51c[];

/* ARM9 external callees */
extern void  FUN_02035408(s32 *, s32, s32, s32);
extern void  FUN_02035880(void *, s32, s32, s32, s32);
extern u32   FUN_02035b60(u32);
extern void  FUN_02036348(s32 *, const s32 *, const s32 *);
extern void  FUN_02036368(s32 *);
extern void *FUN_02036848(s32 *, const s32 *);
extern void  FUN_02040c78(void *, u32, u32);
extern s32   FUN_02040d2c(void *, u32);
extern s32   FUN_0205c86c(const s32 *);
extern void  FUN_0205c8cc(const s32 *, s32 *);
extern u16   FUN_0205c9e4(s32, s32);
extern s32   FUN_02084bd4(void *);
extern s32   FUN_02084d00(void *);
extern s32  *FUN_020991c0(s32 *, const s32 *);
extern void  FUN_020ba8ac(void *);
extern void  FUN_020bce3c(void *);

/* Banked src/ov022/ callees */
extern void *FUN_overlay_22__02197fe8(s8 *);
extern void  FUN_overlay_22__021989ec(void *, s32, s32);
extern void *FUN_overlay_22__02199f78(s8 *, s8, s8, s8, s8);
extern void *FUN_overlay_22__0219a048(void *);
extern u32   FUN_overlay_22__0219a05c(void *, u32);
extern void  FUN_overlay_22__0219a070(void *, s32);
extern void  FUN_overlay_22__0219a0c8(void *, s32);
extern void  FUN_overlay_22__0219a0f4(void *, u32);
extern u32   FUN_overlay_22__0219a110(void *);
extern u32   FUN_overlay_22__0219a130(void *);
extern s32   FUN_overlay_22__0219a168(void *, s32 *);
extern s32   FUN_overlay_22__0219a278(void *, s32 *);
extern void  FUN_overlay_22__0219a30c(void *, s32, u32);
extern void  FUN_overlay_22__0219a368(void *, s32, u32);
extern u32   FUN_overlay_22__0219a3c4(u32, u32, s32);
extern u16   FUN_overlay_22__0219a3f0(u16, u16, s32);
extern s32   FUN_overlay_22__0219a410(u32, u32);
extern s32   FUN_overlay_22__0219a41c(void *, s32 *, s32 *, s32);
extern s32   FUN_overlay_22__0219a5b8(void *);
extern s32   FUN_overlay_22__0219a5c4(s32, s32);
extern s32   FUN_overlay_22__0219a610(void *);
extern s32   FUN_overlay_22__0219a624(s32, s32, s32, s32);
extern void *FUN_overlay_22__0219a638(s32, s32);
extern s32   FUN_overlay_22__0219a680(void);
extern s32   FUN_overlay_22__0219a7e8(void);
extern s32   FUN_overlay_22__0219a860(void);
extern s32   FUN_overlay_22__0219a87c(void *, s8 *, s8 *, s32);
extern s32   FUN_overlay_22__0219a9a8(void *, s32, s32 *, u16 *);
extern void  FUN_overlay_22__0219aa30(void *, const s32 *, u16, u16, u16);
extern s32   FUN_overlay_22__0219acc4(void *);
extern s32   FUN_overlay_22__0219ace0(void *, u32, u32);
extern s32   FUN_overlay_22__0219ad08(void *, u32, u32);
extern void  FUN_overlay_22__0219ad2c(void *);
extern s32   FUN_overlay_22__0219ad48(void *);
extern void  FUN_overlay_22__0219ad70(void *, s32);
extern void  FUN_overlay_22__0219ad88(void *, s32, const void *);
extern void  FUN_overlay_22__0219ada4(void *, s32, s32, const void *);
extern void  FUN_overlay_22__0219ae34(void *, s32);
extern void  FUN_overlay_22__0219ae4c(void *, s32, const void *);
extern s32   FUN_overlay_22__0219ae68(void *, s32, s32, const s32 *);
extern void  FUN_overlay_22__0219aea0(void *, u32 *);
extern void  FUN_overlay_22__0219aebc(void *, u32, const s32 *);
extern void  FUN_overlay_22__0219af24(void *, s32, s32, s32);
extern void  FUN_overlay_22__0219af60(void *, s32, s32);
extern void *FUN_overlay_22__0219b0d8(s8 *);
extern void  FUN_overlay_22__0219b274(void *, s32, const s8 *);
extern void  FUN_overlay_22__0219b4c0(void *, s32);
extern void *FUN_overlay_22__0219c900(s8 *);
extern void  FUN_overlay_22__0219cb68(void *, s32, const s8 *);
extern s32   FUN_overlay_22__0219cc58(void *);
extern s32   FUN_overlay_22__0219ce4c(void *, s32, const s32 *, s32);
extern void  FUN_overlay_22__0219cff8(void *, s32);
extern s32   FUN_overlay_22__0219d1b0(void *);
extern s32   FUN_overlay_22__0219f030(s32);
extern void  FUN_overlay_22__0219f12c(void *);
extern void *FUN_overlay_22__0219f13c(s8 *);
extern void *FUN_overlay_22__0219f14c(u8 *, u8, s32);
extern void  FUN_overlay_22__0219f164(s8 *, const s8 *);
extern void  FUN_overlay_22__0219f180(void *, void *);
extern void  FUN_overlay_22__0219f190(const void *, const s8 *);
extern void  FUN_overlay_22__0219f22c(const void *, const s8 *);
extern void  FUN_overlay_22__0219f3e4(void *, s32);
extern s32   FUN_overlay_22__021a0428(void);
extern u32   FUN_overlay_22__021a0570(void *, s32 *, s32 *, u16 *);
extern void  FUN_overlay_22__021a05d4(void *, s8 *, s8 *);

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

static inline s8 fx_to_s8_round(s32 x) {
    return (s8)((x + 0x800) / 4096);
}

static inline s32 s8_grid_to_fx(s8 v) {
    float f = (float)((s32)v << 12);
    return (s32)(v > 0 ? (0.5f + f) : (f - 0.5f));
}

/* Forward declarations for internal ov022 shims */
void FUN_overlay_22__02199dd8(u8 *self);
s32  FUN_overlay_22__0219a120(u8 *self);
void FUN_overlay_22__0219a154(u8 *self, u32 val);
s32  FUN_overlay_22__0219a4e4(s32 *vec, s32 max_len);
void FUN_overlay_22__0219a900(u8 *self, s8 *out_x, s8 *out_z);
void FUN_overlay_22__0219a90c(u8 *self);
void FUN_overlay_22__0219aa6c(u8 *self);
void FUN_overlay_22__0219ac7c(u8 *self);
s32  FUN_overlay_22__0219b24c(u8 *self);
void FUN_overlay_22__0219b554(u8 *self);
void FUN_overlay_22__0219bbcc(u8 *self);
void FUN_overlay_22__0219bdc8(u8 *self);
void FUN_overlay_22__0219c888(s8 *dst, s8 a, s8 b, s8 c);
void FUN_overlay_22__0219c898(s8 *dst, s8 a, s8 b, s8 c, s8 d);
void FUN_overlay_22__0219cf94(u8 *self);
s32  FUN_overlay_22__0219d098(u8 *self);
s32  FUN_overlay_22__0219d0c8(u8 *self);
void FUN_overlay_22__0219d6d0(u8 *self);
void FUN_overlay_22__0219da40(u8 *self);
void FUN_overlay_22__0219dcf0(u8 *self);
void FUN_overlay_22__0219ed9c(s8 *dst, s8 a, s8 b, s8 c);
void FUN_overlay_22__0219f0cc(u8 *self, const s8 *rec);
s32  FUN_overlay_22__021a0540(u8 *self, s32 val);
s32  FUN_overlay_22__021a0558(u8 *self, s32 val);

/* =========================================================================
 * Auto-stub entry: FUN_overlay_22__02199238 (Humilias reposition decision)
 * ========================================================================= */

void FUN_overlay_22__02199238(u8 *self) {
    s8 pkt[8];
    s32 px = 0;
    s32 pz = 0;
    u8 *actor;
    s8 gx = 0;
    s8 gz = 0;
    s32 i;

    if (FUN_overlay_22__0219acc4(self) != 1) {
        return;
    }
    FUN_overlay_22__02197fe8(pkt);
    actor = (u8 *)FUN_overlay_22__0219a638((s8)self[0x14d], 1);
    if (!actor) {
        self[0x14d] = (u8)(s8)FUN_overlay_22__0219a7e8();
        actor = (u8 *)FUN_overlay_22__0219a638((s8)self[0x14d], 1);
    }
    if (actor) {
        px = (s32)fx_to_s8_round(*(s32 *)(actor + 180));
        pz = (s32)fx_to_s8_round(*(s32 *)(actor + 188));
    }
    for (i = 0; i < 4; i++) {
        if (FUN_overlay_22__0219a87c(self, &gx, &gz, 4) == 1) {
            if (FUN_overlay_22__0219a624(px, pz, (s32)gx, (s32)gz) >= 4) {
                break;
            }
        }
    }
    FUN_overlay_22__02199f78(pkt, 5, (s8)self[0x14d], gx, gz);
    FUN_overlay_22__0219f22c(*(void **)(self + 4), pkt);
}

/* =========================================================================
 * Humilias body state methods (0x02199308..0x02199dd8)
 * ========================================================================= */

void FUN_overlay_22__02199308(u8 *self) {
    s32 v[3];
    s32 len;
    s32 frames;

    v[0] = ((s32)(s8)self[0x14e] << 12) - *(s32 *)(self + 16);
    v[1] = 0;
    v[2] = ((s32)(s8)self[0x14f] << 12) - *(s32 *)(self + 24);
    len = FUN_0205c86c(v);
    frames = (len * 300) / 0x2a99a;
    *(s32 *)(self + 76) = frames;
    if (frames < 30) {
        *(s32 *)(self + 76) = 30;
    }
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__021989ec(self, 1, 1);
}

void FUN_overlay_22__021998f0(u8 *self) {
    FUN_overlay_22__0219ad70(self, 15);
    FUN_overlay_22__0219a0f4(self, 35u);
    FUN_02035880(*(void **)(self + 4), **(s32 **)(self + 12), 4, 0, 0x1000);
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__021989ec(self, 1, 1);
}

void FUN_overlay_22__02199c4c(u8 *self) {
    FUN_overlay_22__0219ad2c(self);
}

void FUN_overlay_22__02199c54(u8 *self) {
    u8 *owner = *(u8 **)(self + 8);
    s32 limit = (s32)(*(s8 *)(*(u8 **)(owner + 60) + 2)) + 67;
    u32 anim = FUN_overlay_22__0219a110(self);
    s32 timer = *(s32 *)(self + 72);

    if (timer <= limit) {
        switch (anim) {
        case 27u:
        case 31u:
            if (FUN_overlay_22__0219a130(self) != 0u) {
                FUN_overlay_22__0219ad70(self, 13);
                if (*(s32 *)(self + 68) == 10) {
                    FUN_overlay_22__0219a0f4(self, 28u);
                } else {
                    FUN_overlay_22__0219a0f4(self, 32u);
                }
            }
            break;
        case 28u:
        case 32u:
            if (FUN_overlay_22__0219a130(self) != 0u) {
                if (*(s32 *)(self + 68) == 10) {
                    FUN_overlay_22__0219a0f4(self, 29u);
                } else {
                    FUN_overlay_22__0219a0f4(self, 33u);
                }
            }
            break;
        case 30u:
        case 34u:
            break;
        default:
            if (timer >= limit) {
                if (*(s32 *)(self + 68) == 10) {
                    FUN_overlay_22__0219a0f4(self, 30u);
                } else {
                    FUN_overlay_22__0219a0f4(self, 34u);
                }
            }
            break;
        }

        timer = *(s32 *)(self + 72);
        if (timer == 52) {
            s32 pos[3];
            u16 yaw = *(u16 *)(self + 42);
            s32 idx = ((s32)yaw >> 4) * 2;
            copy_vec3(pos, self + 16);
            pos[0] += fx_mul(DAT_020ed83c[idx], 0x3000);
            pos[2] += fx_mul(DAT_020ed83c[idx + 1], 0x3000);
            if (FUN_overlay_22__0219ace0(self, 12u, 0u) == 1) {
                FUN_overlay_22__0219ad08(self, (u32)pos[0], (u32)pos[2]);
            }
            FUN_overlay_22__0219ae68(self, 1, 0, pos);
            FUN_overlay_22__0219ad88(self, 14, pos);
        } else if (timer == 67) {
            FUN_overlay_22__0219ad2c(self);
        }
    } else {
        if (anim < 27u || anim > 34u) {
            FUN_overlay_22__02199dd8(self);
        }
    }
}

void FUN_overlay_22__02199dd8(u8 *self) {
    s8 diff;
    u16 yaw;
    s32 idx;
    s32 pos[3];
    s8 pkt[8];
    s8 gx;
    s8 gz;

    if (FUN_overlay_22__021a0428() != 1) {
        return;
    }
    diff = (s8)DAT_0211a3c4[13];
    yaw = *(u16 *)(self + 42);
    if (diff == 1 || diff == 2) {
        u32 r = FUN_02035b60(100u);
        if (r < 20u) {
            yaw = (u16)(yaw - 0x15180000u);
        } else if (r < 40u) {
            yaw = (u16)(yaw + 0x15180000u);
        }
    }
    idx = ((s32)yaw >> 4) * 2;
    pos[0] = *(s32 *)(self + 16) + fx_mul(DAT_020ed83c[idx], (s32)0xffff1000u);
    pos[1] = 0;
    pos[2] = *(s32 *)(self + 24) + fx_mul(DAT_020ed83c[idx + 1], (s32)0xffff1000u);
    FUN_overlay_22__0219a278(self, pos);
    gx = fx_to_s8_round(pos[0]);
    gz = fx_to_s8_round(pos[2]);
    FUN_overlay_22__02197fe8(pkt);
    FUN_overlay_22__02199f78(pkt, 6, -1, gx, gz);
    FUN_overlay_22__0219f22c(*(void **)(self + 4), pkt);
}

/* =========================================================================
 * Shared internal helpers (0x0219a120..0x0219b554)
 * ========================================================================= */

s32 FUN_overlay_22__0219a120(u8 *self) {
    return FUN_02040d2c(*(void **)(self + 4), **(u32 **)(self + 12));
}

void FUN_overlay_22__0219a154(u8 *self, u32 val) {
    FUN_02040c78(*(void **)(self + 4), **(u32 **)(self + 12), val);
}

s32 FUN_overlay_22__0219a4e4(s32 *vec, s32 max_len) {
    s32 tmp[3];
    s32 len;

    copy_vec3(tmp, vec);
    tmp[1] = 0;
    len = FUN_0205c86c(tmp);
    if (len <= 41 || len <= max_len) {
        return 0;
    }
    if (tmp[0] != 0 || tmp[1] != 0 || tmp[2] != 0) {
        FUN_0205c8cc(tmp, tmp);
    }
    tmp[0] = fx_mul(tmp[0], max_len);
    tmp[1] = fx_mul(tmp[1], max_len);
    tmp[2] = fx_mul(tmp[2], max_len);
    vec[0] = tmp[0];
    vec[2] = tmp[2];
    return 1;
}

void FUN_overlay_22__0219a900(u8 *self, s8 *out_x, s8 *out_z) {
    FUN_overlay_22__021a05d4(*(void **)(self + 8), out_x, out_z);
}

void FUN_overlay_22__0219a90c(u8 *self) {
    s32 pos[3];
    u16 ang = 0;

    copy_vec3(pos, DAT_020fc958);
    if (FUN_overlay_22__0219a9a8(self, 0, pos, &ang) == 1) {
        FUN_overlay_22__0219aa30(self, pos, 0, ang, 0);
    }
}

void FUN_overlay_22__0219aa6c(u8 *self) {
    s32 flag = (*(s32 *)(self + 20) <= 0x2000) ? 1 : 0;
    FUN_overlay_22__0219a070(self, flag);
}

void FUN_overlay_22__0219ac7c(u8 *self) {
    u16 phase = *(u16 *)(self + 88);
    s32 idx = ((s32)phase >> 4) * 2;
    *(s32 *)(self + 20) += fx_mul(DAT_020ed83c[idx], 137);
    *(u16 *)(self + 88) = (u16)(*(u16 *)(self + 88) + 0x444u);
}

s32 FUN_overlay_22__0219b24c(u8 *self) {
    s32 st = *(s32 *)(self + 68);
    if (st < 0 || st >= 14) {
        return 0;
    }
    return (*(s8 *)(OV22_PTR(0x021a1270u) + st * 28) != 0) ? 1 : 0;
}

void FUN_overlay_22__0219b554(u8 *self) {
    s32 pos[3];
    u16 ang = 0;
    s32 handle;

    copy_vec3(pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 12, pos, &ang);
    handle = FUN_overlay_22__0219ae68(self, 16, 0, pos);
    FUN_overlay_22__0219af24(self, handle, 16, 1);
}

/* =========================================================================
 * Chaos (sub-entity 13) state methods & helpers (0x0219b590..0x0219c898)
 * ========================================================================= */

void FUN_overlay_22__0219b590(u8 *self) {
    s32 kind;

    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    kind = FUN_overlay_22__0219a5b8(self);
    if (kind == 63) {
        FUN_overlay_22__0219a0f4(self, 1u);
    } else if (kind == 65) {
        FUN_overlay_22__0219a0f4(self, 3u);
        FUN_overlay_22__0219a154(self, 0u);
    }
}

void FUN_overlay_22__0219b5d0(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 100));
}

void FUN_overlay_22__0219b5dc(u8 *self) {
    s32 pos[3];
    u16 ang = 0;
    s32 kind;
    s32 t;

    copy_vec3(pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 12, pos, &ang);
    kind = FUN_overlay_22__0219a5b8(self);
    if (kind == 63) {
        t = *(s32 *)(self + 72);
        if (t >= 74 && t <= 142) {
            FUN_overlay_22__0219ae4c(self, 0, pos);
            if ((*(s32 *)(self + 72) % 6) == 0) {
                FUN_overlay_22__0219ae68(self, 0, 0, pos);
            }
        }
    } else if (kind == 65) {
        if (*(s32 *)(self + 72) == 38) {
            FUN_overlay_22__0219a154(self, 0x1000u);
        }
        t = *(s32 *)(self + 72);
        FUN_overlay_22__0219b4c0(self, (t >= 50 && t <= 90) ? 1 : 0);
        if (*(s32 *)(self + 72) == 145) {
            FUN_overlay_22__0219b554(self);
        }
    }
}

void FUN_overlay_22__0219b674(u8 *self) {
    FUN_overlay_22__0219a05c(self, 0u);
    FUN_overlay_22__0219a070(self, 0);
}

void FUN_overlay_22__0219b688(u8 *self) {
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219a90c(self);
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 5u);
}

void FUN_overlay_22__0219b6c0(u8 *self) {
    FUN_overlay_22__0219b274(self, 9, (const s8 *)0);
}

void FUN_overlay_22__0219b6cc(u8 *self) {
    self[108] = 0;
    copy_vec3(self + 28, DAT_020fc958);
    *(s32 *)(self + 20) = 5 << 12;
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 15u);
}

void FUN_overlay_22__0219b720(u8 *self) {
    if (FUN_overlay_22__0219a120(self) == 1) {
        FUN_overlay_22__0219f030(3);
        FUN_overlay_22__0219a90c(self);
        *(s32 *)(self + 20) -= 3 << 10;
        FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
        FUN_overlay_22__0219a0f4(self, 5u);
        FUN_overlay_22__0219b274(self, 9, (const s8 *)0);
    }
}

void FUN_overlay_22__0219b76c(u8 *self) {
    *(s32 *)(self + 76) = 30;
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 5u);
}

void FUN_overlay_22__0219b7a0(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 100));
}

void FUN_overlay_22__0219b7ac(u8 *self) {
    s32 dst_pos[3];
    s32 eff_pos[3];
    u16 dst_ang = 0;
    u16 eff_ang = 0;
    s32 frac;

    copy_vec3(dst_pos, DAT_020fc958);
    FUN_overlay_22__021a0570(*(void **)(self + 8), &dst_pos[0], &dst_pos[2], &dst_ang);
    dst_pos[1] = 23 << 10;
    frac = FUN_overlay_22__0219a610(self);
    FUN_overlay_22__0219a41c(self + 16, (s32 *)(self + 48), dst_pos, frac);
    *(u16 *)(self + 42) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 62), dst_ang, frac);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219ae34(self, 7);

    if (*(s32 *)(self + 72) < *(s32 *)(self + 76) - 5) {
        if ((*(s32 *)(self + 72) % 6) == 0) {
            FUN_overlay_22__0219ae68(self, 0, 0, (const s32 *)(self + 16));
        }
    }

    copy_vec3(eff_pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 12, eff_pos, &eff_ang);
    if (*(s32 *)(self + 100) == DAT_020ed09c) {
        *(s32 *)(self + 100) = FUN_overlay_22__0219ae68(self, 15, 1, eff_pos);
        FUN_overlay_22__0219af24(self, *(s32 *)(self + 100), 16, 1);
    } else {
        FUN_overlay_22__0219aebc(self, *(u32 *)(self + 100), eff_pos);
    }

    if (*(s32 *)(self + 72) >= *(s32 *)(self + 76)) {
        FUN_overlay_22__0219b274(self, 6, (const s8 *)0);
    }
}

void FUN_overlay_22__0219b8a8(u8 *self) {
    copy_vec3(self + 28, DAT_020fc958);
    copy_vec3(self + 16, DAT_020fc958);
    *(s32 *)(self + 20) = 5 << 12;
    *(u16 *)(self + 40) = 0;
    *(u16 *)(self + 42) = 0;
    *(u16 *)(self + 44) = 0;
    FUN_overlay_22__021a0570(*(void **)(self + 8), (s32 *)(self + 16), (s32 *)(self + 24), (u16 *)(self + 42));
    FUN_overlay_22__0219f030(4);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 13u);
}

void FUN_overlay_22__0219b920(u8 *self) {
    if (FUN_overlay_22__0219a120(self) == 1) {
        FUN_overlay_22__0219b554(self);
        FUN_overlay_22__021a0540(*(u8 **)(self + 8), 2);
    }
}

void FUN_overlay_22__0219b93c(u8 *self) {
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 1);
}

void FUN_overlay_22__0219b950(u8 *self) {
    if (*(s32 *)(self + 72) <= 90) {
        s32 dst_pos[3];
        u16 ang = 0;
        s32 idx;
        s32 frac;

        copy_vec3(dst_pos, DAT_020fc958);
        FUN_overlay_22__021a0570(*(void **)(self + 8), &dst_pos[0], &dst_pos[2], &ang);
        ang = (u16)(ang + 0x8000u);
        idx = ((s32)ang >> 4) * 2;
        dst_pos[0] += fx_mul(DAT_020ed83c[idx + 1], 0x2000);
        dst_pos[2] -= fx_mul(DAT_020ed83c[idx], 0x2000);
        frac = FUN_overlay_22__0219a5c4(*(s32 *)(self + 72), 90);
        FUN_overlay_22__0219a41c(self + 16, (s32 *)(self + 48), dst_pos, frac);
        *(u16 *)(self + 42) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 62), ang, frac);
        FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    }
    FUN_overlay_22__0219ae34(self, 0);
    if (*(s32 *)(self + 72) >= 90) {
        FUN_overlay_22__0219b274(self, 8, (const s8 *)0);
    }
}

void FUN_overlay_22__0219ba34(u8 *self) {
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 1);
}

void FUN_overlay_22__0219ba48(u8 *self) {
    s32 cx = 0;
    s32 cz = 0;
    u16 base_ang = 0;
    s32 idx;
    u16 ang;

    FUN_overlay_22__021a0570(*(void **)(self + 8), &cx, &cz, &base_ang);
    ang = (u16)((-(*(s32 *)(self + 72) << 16) / 150) + (s32)base_ang + 0x8000);
    *(u16 *)(self + 42) = ang;
    idx = ((s32)ang >> 4) * 2;
    *(s32 *)(self + 16) = cx + fx_mul(DAT_020ed83c[idx + 1], 0x2000);
    *(s32 *)(self + 24) = cz - fx_mul(DAT_020ed83c[idx], 0x2000);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));

    if ((*(s32 *)(self + 72) % 22) == 0) {
        FUN_overlay_22__0219af60(self, 3, 8);
        FUN_overlay_22__0219af60(self, 4, 8);
    }
    if (*(s32 *)(self + 72) >= 150) {
        FUN_overlay_22__0219b274(self, 9, (const s8 *)0);
    }
}

void FUN_overlay_22__0219bb18(u8 *self) {
    u8 *owner = *(u8 **)(self + 8);
    *(s32 *)(self + 76) = (s32)(s8)owner[67];
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 1);
    FUN_overlay_22__0219a0f4(self, 5u);
}

void FUN_overlay_22__0219bb3c(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 100));
}

void FUN_overlay_22__0219bb48(u8 *self) {
    u32 *guard = (u32 *)(OV22_PTR(0x021a1748u) + 60);
    if ((*guard & 1u) == 0u) {
        *(s32 *)(OV22_PTR(0x021a11fcu) + 4) = 0xe66;
        *guard |= 1u;
    }
    FUN_020991c0((s32 *)(self + 28), (const s32 *)OV22_PTR(0x021a1200u));
    FUN_02036848((s32 *)(self + 16), (const s32 *)(self + 28));
    FUN_overlay_22__0219ac7c(self);
    FUN_overlay_22__0219a168(self, (s32 *)(self + 16));
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219aa6c(self);
    if (FUN_overlay_22__0219a5b8(self) == 65) {
        FUN_overlay_22__0219b4c0(self, 1);
    }
    FUN_overlay_22__0219bbcc(self);
}

void FUN_overlay_22__0219bbcc(u8 *self) {
    s8 pkt[4];

    if (FUN_overlay_22__0219acc4(self) != 1) {
        return;
    }
    FUN_overlay_22__0219b0d8(pkt);
    pkt[0] = 10;
    pkt[1] = (s8)FUN_overlay_22__0219a680();
    FUN_overlay_22__0219f0cc(*(u8 **)(self + 4), pkt);
}

void FUN_overlay_22__0219bbf8(u8 *self) {
    *(s32 *)(self + 76) = 0x1c2;
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 1);
    FUN_overlay_22__0219a0f4(self, 5u);
}

void FUN_overlay_22__0219bc1c(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 100));
}

void FUN_overlay_22__0219bc28(u8 *self) {
    s32 t = *(s32 *)(self + 72);

    if (t <= 14) {
        u32 *guard = (u32 *)(OV22_PTR(0x021a1748u) + 52);
        FUN_overlay_22__0219a368(self, (s8)self[91], 0x400u);
        if ((*guard & 1u) == 0u) {
            *(s32 *)OV22_PTR(0x021a11fcu) = 0x800;
            *guard |= 1u;
        }
        FUN_020991c0((s32 *)(self + 28), (const s32 *)OV22_PTR(0x021a11fcu));
    } else {
        u16 wave_ang = (u16)((u32)t * 0x444u);
        s32 s = DAT_020ed83c[((s32)wave_ang >> 4) * 2];
        s32 scale = fx_mul(s, 0x400) + 0xc00;
        u16 step = (u16)((scale * 0x111) / 4096);
        FUN_overlay_22__0219a30c(self, (s8)self[91], (u32)step);

        if ((*(s32 *)(self + 72) % 30) == 0) {
            u32 *g48 = (u32 *)(OV22_PTR(0x021a1748u) + 48);
            u16 yaw;
            s32 idx;
            s32 impulse[3];

            if ((*g48 & 1u) == 0u) {
                *(s32 *)(OV22_PTR(0x021a11fcu) + 44) = 0x111;
                *g48 |= 1u;
            }
            yaw = *(u16 *)(self + 42);
            idx = ((s32)yaw >> 4) * 2;
            impulse[0] = DAT_020ed83c[idx];
            impulse[1] = 0;
            impulse[2] = DAT_020ed83c[idx + 1];
            FUN_020991c0(impulse, (const s32 *)OV22_PTR(0x021a1228u));
            if (*(s32 *)(self + 20) < 0x333) {
                impulse[1] = 171;
            }
            FUN_02036848((s32 *)(self + 28), impulse);
        }

        {
            u32 *g44 = (u32 *)(OV22_PTR(0x021a1748u) + 44);
            u32 *g40 = (u32 *)(OV22_PTR(0x021a1748u) + 40);
            if ((*g44 & 1u) == 0u) {
                *(s32 *)(OV22_PTR(0x021a11fcu) + 40) = 0xffc;
                *g44 |= 1u;
            }
            FUN_020991c0((s32 *)(self + 28), (const s32 *)OV22_PTR(0x021a1224u));
            if ((*g40 & 1u) == 0u) {
                *(s32 *)(OV22_PTR(0x021a11fcu) + 36) = 0x272;
                *g40 |= 1u;
            }
            FUN_overlay_22__0219a4e4((s32 *)(self + 28), *(s32 *)(OV22_PTR(0x021a11fcu) + 36));
        }
    }

    *(s32 *)(self + 32) -= 4;
    FUN_02036848((s32 *)(self + 16), (const s32 *)(self + 28));
    FUN_overlay_22__0219a168(self, (s32 *)(self + 16));
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219aa6c(self);
    FUN_overlay_22__0219ae34(self, 0);
    if (FUN_overlay_22__0219a5b8(self) == 65) {
        FUN_overlay_22__0219b4c0(self, 1);
    }
    FUN_overlay_22__0219bdc8(self);
}

void FUN_overlay_22__0219bdc8(u8 *self) {
    s32 t;
    u8 *target;
    u16 yaw;
    s32 idx;
    s32 fx_sin;
    s32 fx_cos;
    s32 px;
    s32 pz;
    s32 dx;
    s32 dz;
    s32 dist2;
    s32 dot;
    s32 in_range = 0;

    if (FUN_overlay_22__021a0428() != 1) {
        return;
    }
    t = *(s32 *)(self + 72);
    if (t < 120 || t >= *(s32 *)(self + 76)) {
        if (t >= *(s32 *)(self + 76)) {
            s8 pkt[4];
            FUN_overlay_22__0219b0d8(pkt);
            pkt[0] = 9;
            pkt[1] = -1;
            FUN_overlay_22__0219f0cc(*(u8 **)(self + 4), pkt);
        }
        return;
    }

    target = (u8 *)FUN_overlay_22__0219a638((s8)self[91], 1);
    if (!target) {
        return;
    }

    yaw = *(u16 *)(self + 42);
    idx = ((s32)yaw >> 4) * 2;
    fx_sin = fx_mul(DAT_020ed83c[idx], 0x4000);
    fx_cos = fx_mul(DAT_020ed83c[idx + 1], 0x4000);
    px = fx_sin + *(s32 *)(self + 16);
    pz = fx_cos + *(s32 *)(self + 24);

    {
        u32 *g36 = (u32 *)(OV22_PTR(0x021a1748u) + 36);
        if ((*g36 & 1u) == 0u) {
            *(s32 *)(OV22_PTR(0x021a11fcu) + 32) = 25 << 12;
            *g36 |= 1u;
        }
    }

    dz = *(s32 *)(target + 188) - pz;
    dx = *(s32 *)(target + 180) - px;
    dist2 = fx_mul(dx, dx) + fx_mul(dz, dz);
    dot = fx_mul(fx_sin, dx) + fx_mul(fx_cos, dz);
    if (dot > 0 && dist2 <= *(s32 *)(OV22_PTR(0x021a11fcu) + 32)) {
        in_range = 1;
    }

    if (in_range == 1 && FUN_overlay_22__0219a5b8(self) == 63) {
        s32 sx = 1;
        s32 sz = 1;
        s32 dir_x = fx_sin;
        s32 dir_z = fx_cos;
        s32 ax = px;
        s32 az = pz;
        s32 rx;
        s32 rz;
        s32 r2;
        s32 nrx;
        s32 nrz;
        s32 ndx;
        s32 ndz;
        s32 adiff;

        if (ax < 0) {
            dir_x = -dir_x;
            ax = -ax;
            sx = -1;
        }
        if (az < 0) {
            dir_z = -dir_z;
            az = -az;
            sz = -1;
        }

        {
            u32 *g32 = (u32 *)(OV22_PTR(0x021a1748u) + 32);
            u32 *g4  = (u32 *)(OV22_PTR(0x021a1748u) + 4);
            if ((*g32 & 1u) == 0u) {
                *(s32 *)(OV22_PTR(0x021a11fcu) + 28) = 9 << 14;
                *g32 |= 1u;
            }
            if ((*g4 & 1u) == 0u) {
                *(s32 *)(OV22_PTR(0x021a11fcu) + 24) = 9 << 16;
                *g4 |= 1u;
            }
        }

        rx = (15 << 12) - ax;
        rz = (15 << 12) - az;
        r2 = fx_mul(rx, rx) + fx_mul(rz, rz);
        nrx = fx_mul(rx, -0x1000);
        nrz = fx_mul(rz, -0x1000);
        ndx = fx_mul(dir_x, -0x1000);
        ndz = fx_mul(dir_z, -0x1000);
        adiff = FUN_overlay_22__0219a410((u32)FUN_0205c9e4(rx, rz), (u32)FUN_0205c9e4(dir_x, dir_z));

        if (r2 >= *(s32 *)(OV22_PTR(0x021a11fcu) + 28) &&
            r2 <= *(s32 *)(OV22_PTR(0x021a11fcu) + 24) &&
            nrx < 0 && nrz < 0 && ndx < 0 && ndz < 0 &&
            adiff < 0x1000) {
            s8 pkt[4];
            FUN_overlay_22__0219b0d8(pkt);
            FUN_overlay_22__0219c888(pkt, 12, (s8)(sx * 14), (s8)(sz * 14));
            FUN_overlay_22__0219f0cc(*(u8 **)(self + 4), pkt);
            return;
        }
    }

    if (in_range == 1) {
        u32 *g28 = (u32 *)(OV22_PTR(0x021a1748u) + 28);
        s32 vec[3];
        s8 pkt[4];

        if ((*g28 & 1u) == 0u) {
            *(s32 *)(OV22_PTR(0x021a11fcu) + 20) = 15 << 12;
            *g28 |= 1u;
        }
        vec[0] = fx_sin;
        vec[1] = 0;
        vec[2] = fx_cos;
        FUN_02036368(vec);
        FUN_020991c0(vec, (const s32 *)OV22_PTR(0x021a1210u));
        FUN_02036848(vec, (const s32 *)(self + 16));
        FUN_overlay_22__0219a168(self, vec);
        FUN_overlay_22__0219b0d8(pkt);
        FUN_overlay_22__0219c898(pkt, 11, (s8)self[91], fx_to_s8_round(vec[0]), fx_to_s8_round(vec[2]));
        FUN_overlay_22__0219f0cc(*(u8 **)(self + 4), pkt);
    }
}

void FUN_overlay_22__0219c1a0(u8 *self) {
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
}

void FUN_overlay_22__0219c1b4(u8 *self) {
    s8 cnt;
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 100));
    FUN_overlay_22__0219ad2c(self);
    cnt = (s8)self[108];
    if (cnt < 127) {
        self[108] = (u8)(cnt + 1);
    }
}

void FUN_overlay_22__0219c774(u8 *self) {
    FUN_overlay_22__0219ad88(self, 20, self + 16);
    copy_vec3(self + 28, DAT_020fc958);
    *(s32 *)(self + 20) = 5 << 12;
    *(u16 *)(self + 42) = (u16)(*(u16 *)(self + 42) + 0x4000u);
    *(u16 *)(self + 44) = (u16)(*(u16 *)(self + 44) + 0x4000u);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 9u);
}

void FUN_overlay_22__0219c888(s8 *dst, s8 a, s8 b, s8 c) {
    dst[0] = a;
    dst[1] = -1;
    dst[2] = b;
    dst[3] = c;
}

void FUN_overlay_22__0219c898(s8 *dst, s8 a, s8 b, s8 c, s8 d) {
    dst[0] = a;
    dst[1] = b;
    dst[2] = c;
    dst[3] = d;
}

/* =========================================================================
 * Mobius (sub-entity 14) dtors, state methods & helpers (0x0219ca20..0x0219ed9c)
 * ========================================================================= */

static void call_mobius_exit_pmf(u8 *self) {
    s32 st = *(s32 *)(self + 68);
    u8 *entry = OV22_PTR(0x021a1434u) + st * 24;
    u32 fn_word = *(u32 *)(entry + 0);
    s32 delta = *(s32 *)(entry + 4);
    if (fn_word != 0u) {
        s32 adj = delta >> 1;
        void *fn_ptr;
        if (delta & 1) {
            u8 *vt = *(u8 **)(self + adj);
            fn_ptr = *(void **)(vt + fn_word);
        } else {
            fn_ptr = (void *)(unsigned long)fn_word;
        }
        ((void (*)(void *))fn_ptr)(self + adj);
    }
}

void *FUN_overlay_22__0219ca20(u8 *self) {
    *(void **)self = OV22_PTR(0x021a1424u);
    call_mobius_exit_pmf(self);
    FUN_overlay_22__0219a048(self);
    return self;
}

void *FUN_overlay_22__0219ca70(u8 *self) {
    *(void **)self = OV22_PTR(0x021a1424u);
    call_mobius_exit_pmf(self);
    FUN_overlay_22__0219a048(self);
    FUN_020ba8ac(self);
    return self;
}

void FUN_overlay_22__0219cf94(u8 *self) {
    s32 pos[3];
    u16 ang = 0;

    copy_vec3(pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 0, pos, &ang);
    if (*(s32 *)(self + 204) == DAT_020ed09c) {
        *(s32 *)(self + 204) = FUN_overlay_22__0219ae68(self, 10, 1, pos);
        FUN_overlay_22__0219af24(self, *(s32 *)(self + 204), 16, 1);
    } else {
        FUN_overlay_22__0219aebc(self, *(u32 *)(self + 204), pos);
    }
}

s32 FUN_overlay_22__0219d098(u8 *self) {
    if (*(s32 *)(self + 188) >= 3) {
        s8 pkt[4];
        FUN_overlay_22__0219c900(pkt);
        pkt[0] = 7;
        pkt[1] = -1;
        FUN_overlay_22__0219f190(*(void **)(self + 4), pkt);
        return 1;
    }
    return 0;
}

s32 FUN_overlay_22__0219d0c8(u8 *self) {
    s32 flag = 0;
    s8 out_z = 0;
    s8 out_x = 0;
    u8 *actor;
    s32 cnt;

    actor = (u8 *)FUN_overlay_22__0219a638(FUN_overlay_22__0219a680(), 1);
    if (actor) {
        out_x = fx_to_s8_round(*(s32 *)(actor + 180));
        out_z = fx_to_s8_round(*(s32 *)(actor + 188));
    }

    cnt = *(s32 *)(self + 188);
    if (cnt == 0) {
        s32 candidates[4];
        s32 n = 0;
        s32 i;
        for (i = 0; i < 4; i++) {
            if ((s8)self[94 + i * 4] != 0) {
                candidates[n++] = i;
            }
        }
        if (n != 0) {
            s32 pick = candidates[FUN_02035b60((u32)n)];
            out_x = (s8)self[95 + pick * 4];
            out_z = (s8)self[96 + pick * 4];
            flag = 1;
        }
        if (flag == 0 && *(s32 *)(self + 192) >= 8) {
            flag = 1;
        }
    } else if (cnt < 3) {
        flag = 1;
    }

    if (flag == 1) {
        s8 pkt[4];
        FUN_overlay_22__0219a900(self, &out_x, &out_z);
        FUN_overlay_22__0219c900(pkt);
        FUN_overlay_22__0219ed9c(pkt, 12, out_x, out_z);
        FUN_overlay_22__0219f190(*(void **)(self + 4), pkt);
        return 1;
    }
    return 0;
}

void FUN_overlay_22__0219d264(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 208));
}

void FUN_overlay_22__0219d270(u8 *self) {
    s32 pos[3];
    u16 ang = 0;
    s32 kind;
    s32 t;

    copy_vec3(pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 0, pos, &ang);
    kind = FUN_overlay_22__0219a5b8(self);
    if (kind == 63) {
        t = *(s32 *)(self + 72);
        if (t >= 0 && t <= 33) {
            FUN_overlay_22__0219ae4c(self, 3, pos);
        }
        t = *(s32 *)(self + 72);
        if (t >= 34 && t <= 165) {
            FUN_overlay_22__0219ae4c(self, 2, pos);
        }
        if (*(s32 *)(self + 72) == 18) {
            s32 spawn_pos[3];
            spawn_pos[0] = pos[0];
            spawn_pos[1] = 0;
            spawn_pos[2] = pos[2] + (6 << 10);
            FUN_overlay_22__0219ae68(self, 9, 0, spawn_pos);
            FUN_overlay_22__0219ce4c(self, 1, spawn_pos, 60);
        }
    } else if (kind == 65) {
        s32 active;
        t = *(s32 *)(self + 72);
        if (t == 148) {
            FUN_overlay_22__0219ad88(self, 10, pos);
        } else if (t == 160) {
            FUN_overlay_22__0219ad88(self, 9, pos);
        }
        t = *(s32 *)(self + 72);
        if (t >= 0 && t <= 90) {
            FUN_overlay_22__0219ae4c(self, 2, pos);
        }
        t = *(s32 *)(self + 72);
        active = (t >= 50 && t <= 90) ? 1 : 0;
        FUN_overlay_22__0219cff8(self, active);
        if (active == 1) {
            FUN_overlay_22__0219ae34(self, 7);
        }
    }
}

void FUN_overlay_22__0219d378(u8 *self) {
    *(s32 *)(self + 156) = 1;
    *(s32 *)(self + 160) = 1;
}

void FUN_overlay_22__0219d388(u8 *self) {
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219a90c(self);
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 4u);
}

void FUN_overlay_22__0219d3c0(u8 *self) {
    FUN_overlay_22__0219cb68(self, 10, (const s8 *)0);
}

void FUN_overlay_22__0219d3cc(u8 *self) {
    FUN_overlay_22__0219ad70(self, 18);
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 14u);
}

void FUN_overlay_22__0219d418(u8 *self) {
    FUN_overlay_22__0219a90c(self);
    FUN_overlay_22__0219a0f4(self, 4u);
}

void FUN_overlay_22__0219d480(u8 *self) {
    *(s32 *)(self + 76) = 30;
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 4u);
}

void FUN_overlay_22__0219d4b4(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 208));
}

void FUN_overlay_22__0219d4c0(u8 *self) {
    s32 dst_pos[3];
    s32 eff_pos[3];
    u16 dst_ang = 0;
    u16 eff_ang = 0;
    s32 frac;

    copy_vec3(dst_pos, DAT_020fc958);
    FUN_overlay_22__021a0570(*(void **)(self + 8), &dst_pos[0], &dst_pos[2], &dst_ang);
    frac = FUN_overlay_22__0219a610(self);
    FUN_overlay_22__0219a41c(self + 16, (s32 *)(self + 48), dst_pos, frac);
    *(u16 *)(self + 42) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 62), dst_ang, frac);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219ae34(self, 7);

    copy_vec3(eff_pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 0, eff_pos, &eff_ang);
    FUN_overlay_22__0219cff8(self, 1);

    if (*(s32 *)(self + 72) >= *(s32 *)(self + 76)) {
        FUN_overlay_22__0219cb68(self, 6, (const s8 *)0);
    }
}

void FUN_overlay_22__0219d568(u8 *self) {
    copy_vec3(self + 28, DAT_020fc958);
    copy_vec3(self + 16, DAT_020fc958);
    *(u16 *)(self + 40) = 0;
    *(u16 *)(self + 42) = 0;
    *(u16 *)(self + 44) = 0;
    FUN_overlay_22__021a0570(*(void **)(self + 8), (s32 *)(self + 16), (s32 *)(self + 24), (u16 *)(self + 42));
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 12u);
}

void FUN_overlay_22__0219d5d4(u8 *self) {
    if (FUN_overlay_22__0219a120(self) == 1) {
        FUN_overlay_22__0219ad70(self, 10);
        FUN_overlay_22__021a0558(*(u8 **)(self + 8), 2);
    }
}

void FUN_overlay_22__0219d624(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 204));
}

void FUN_overlay_22__0219d630(u8 *self) {
    s32 target_pos[3] = { 0, 5 << 10, 0 };
    u8 *owner;
    u8 *chaos;

    if (*(s32 *)(self + 72) <= 30) {
        s32 frac = FUN_overlay_22__0219a5c4(*(s32 *)(self + 72), 30);
        FUN_overlay_22__0219a41c(self + 16, (s32 *)(self + 48), target_pos, frac);
    } else {
        copy_vec3(self + 16, target_pos);
    }

    owner = *(u8 **)(self + 8);
    chaos = *(u8 **)(owner + 52);
    if (chaos) {
        s32 diff[3];
        u16 yaw;
        FUN_02036348(diff, (const s32 *)(chaos + 16), (const s32 *)(self + 16));
        yaw = FUN_0205c9e4(diff[0], diff[2]);
        *(u16 *)(self + 42) = (u16)FUN_overlay_22__0219a3c4(*(u16 *)(self + 42), (u32)yaw, 0x444);
    }

    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    if (*(s32 *)(self + 72) >= 30) {
        FUN_overlay_22__0219cf94(self);
    }
    if (*(s32 *)(self + 72) == 30) {
        FUN_overlay_22__0219ad70(self, 6);
    }
    FUN_overlay_22__0219d6d0(self);
}

void FUN_overlay_22__0219d6d0(u8 *self) {
    s32 mode = 0;
    u8 *owner;

    if (FUN_overlay_22__0219acc4(self) != 1) {
        return;
    }
    owner = *(u8 **)(self + 8);
    if (FUN_overlay_22__0219b24c(*(u8 **)(owner + 52)) == 1) {
        owner = *(u8 **)(self + 8);
        if (FUN_overlay_22__0219cc58(*(void **)(owner + 56)) == 1) {
            mode = 2;
        }
    }
    if (mode != 0) {
        FUN_overlay_22__0219f3e4(*(void **)(self + 4), mode);
    }
}

void FUN_overlay_22__0219d724(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 204));
}

void FUN_overlay_22__0219d730(u8 *self) {
    s32 t = *(s32 *)(self + 72);

    if (t <= 75) {
        s32 dst_pos[3];
        u16 ang = 0;
        s32 idx;
        s32 frac;

        copy_vec3(dst_pos, DAT_020fc958);
        FUN_overlay_22__021a0570(*(void **)(self + 8), &dst_pos[0], &dst_pos[2], &ang);
        idx = ((s32)ang >> 4) * 2;
        dst_pos[0] += fx_mul(DAT_020ed83c[idx + 1], 0x2000);
        dst_pos[2] -= fx_mul(DAT_020ed83c[idx], 0x2000);
        dst_pos[1] = 5 << 10;
        frac = FUN_overlay_22__0219a5c4(*(s32 *)(self + 72), 75);
        FUN_overlay_22__0219a41c(self + 16, (s32 *)(self + 48), dst_pos, frac);
        *(u16 *)(self + 42) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 62), ang, frac);
    } else {
        s32 rem = 90 - t;
        if (rem > 0) {
            *(s32 *)(self + 20) += (-0x800 - *(s32 *)(self + 20)) / rem;
        } else {
            *(s32 *)(self + 20) = -0x800;
        }
    }

    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219cf94(self);
    if (*(s32 *)(self + 72) >= 90) {
        FUN_overlay_22__0219cb68(self, 9, (const s8 *)0);
    }
}

void FUN_overlay_22__0219d964(u8 *self) {
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 208));
}

void FUN_overlay_22__0219d970(u8 *self) {
    u32 *g8 = (u32 *)(OV22_PTR(0x021a1788u) + 8);
    if ((*g8 & 1u) == 0u) {
        *(s32 *)(OV22_PTR(0x021a13f8u) + 4) = 0xe66;
        *g8 |= 1u;
    }
    FUN_020991c0((s32 *)(self + 28), (const s32 *)OV22_PTR(0x021a13fcu));
    FUN_02036848((s32 *)(self + 16), (const s32 *)(self + 28));

    if (*(s32 *)(self + 168) == 1) {
        FUN_overlay_22__0219ac7c(self);
    } else {
        s32 y = *(s32 *)(self + 20);
        y += fx_mul(0x2000 - y, 0x400);
        *(s32 *)(self + 20) = y;
        if (y >= 0x1e66 && y <= 0x219a) {
            *(s32 *)(self + 168) = 1;
        }
    }

    FUN_overlay_22__0219a168(self, (s32 *)(self + 16));
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219aa6c(self);
    if (FUN_overlay_22__0219a5b8(self) == 65) {
        FUN_overlay_22__0219cff8(self, 1);
    }
    FUN_overlay_22__0219da40(self);
}

void FUN_overlay_22__0219da40(u8 *self) {
    s32 mode = 0;
    s32 kind;

    if (FUN_overlay_22__0219acc4(self) != 1) {
        return;
    }
    kind = FUN_overlay_22__0219a5b8(self);
    if (kind == 65) {
        u8 *owner = *(u8 **)(self + 8);
        u8 *chaos = *(u8 **)(owner + 52);
        if (chaos && FUN_overlay_22__0219b24c(chaos) == 1) {
            u8 *owner2 = *(u8 **)(self + 8);
            s32 timer = *(s32 *)(self + 196);
            s32 limit = (s32)(*(s8 *)(*(u8 **)(owner2 + 60) + 7)) * 30;
            if (timer >= limit || (s8)(*(u8 **)(owner2 + 52))[108] >= 1) {
                mode = 1;
            }
        }
    }

    if (mode == 0) {
        s8 pkt[4];
        s8 gx = 0;
        s8 gz = 0;

        if (FUN_overlay_22__0219d098(self) == 1) {
            return;
        }
        if (kind == 63 && FUN_overlay_22__0219d0c8(self) == 1) {
            return;
        }
        if (kind == 65 && FUN_overlay_22__0219d1b0(self) == 1) {
            return;
        }
        FUN_overlay_22__0219c900(pkt);
        FUN_overlay_22__0219a87c(self, &gx, &gz, 8);
        FUN_overlay_22__0219ed9c(pkt, 11, gx, gz);
        FUN_overlay_22__0219f190(*(void **)(self + 4), pkt);
    } else if (mode == 1 || mode == 2) {
        FUN_overlay_22__0219f3e4(*(void **)(self + 4), mode);
    }
}

void FUN_overlay_22__0219db20(u8 *self) {
    u8 *owner;
    if (*(s32 *)(self + 192) < 8) {
        *(s32 *)(self + 192) += 1;
    }
    owner = *(u8 **)(self + 8);
    *(s32 *)(self + 76) = (s32)(s8)owner[69];
    FUN_overlay_22__0219a070(self, 1);
    FUN_overlay_22__0219a0c8(self, 1);
    FUN_overlay_22__0219a0f4(self, 4u);
}

void FUN_overlay_22__0219db5c(u8 *self) {
    copy_vec3(self + 28, DAT_020fc958);
    *(s32 *)(self + 16) = s8_grid_to_fx((s8)self[92]);
    *(s32 *)(self + 24) = s8_grid_to_fx((s8)self[93]);
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 208));
}

void FUN_overlay_22__0219dbdc(u8 *self) {
    s32 frac = FUN_overlay_22__0219a610(self);
    s32 dst_pos[3];
    s32 prev_pos[3];
    s32 delta[3];
    s32 gx = s8_grid_to_fx((s8)self[92]);
    s32 gz = s8_grid_to_fx((s8)self[93]);

    FUN_02035408(dst_pos, gx, *(s32 *)(self + 20), gz);
    copy_vec3(prev_pos, self + 16);
    FUN_overlay_22__0219a41c(self + 16, (s32 *)(self + 48), dst_pos, frac);
    *(s32 *)(self + 20) = prev_pos[1];
    FUN_02036348(delta, (const s32 *)(self + 16), prev_pos);
    delta[1] = 0;
    if (FUN_0205c86c(delta) > 41) {
        u16 yaw = FUN_0205c9e4(delta[0], delta[2]);
        *(u16 *)(self + 42) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 42), yaw, 0x400);
    }
    FUN_overlay_22__0219ac7c(self);
    FUN_overlay_22__0219a168(self, (s32 *)(self + 16));
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219aa6c(self);
    FUN_overlay_22__0219ae34(self, 2);
    if (FUN_overlay_22__0219a5b8(self) == 65) {
        FUN_overlay_22__0219cff8(self, 1);
    }
    FUN_overlay_22__0219dcf0(self);
}

void FUN_overlay_22__0219dcf0(u8 *self) {
    s8 pkt[4];
    if (FUN_overlay_22__0219acc4(self) != 1) {
        return;
    }
    FUN_overlay_22__0219c900(pkt);
    pkt[0] = 10;
    pkt[1] = -1;
    FUN_overlay_22__0219f190(*(void **)(self + 4), pkt);
}

void FUN_overlay_22__0219e2d0(u8 *self) {
    copy_vec3(self + 28, DAT_020fc958);
    *(s32 *)(self + 164) = 1;
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 4u);
}

void FUN_overlay_22__0219e308(u8 *self) {
    *(s32 *)(self + 156) = 1;
    *(s32 *)(self + 160) = 1;
    *(s32 *)(self + 164) = 0;
    *(u16 *)(self + 40) = 0;
    FUN_overlay_22__0219ad2c(self);
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 208));
}

void FUN_overlay_22__0219e334(u8 *self) {
    u8 *target = (u8 *)FUN_overlay_22__0219a638((s8)self[91], 1);
    s32 t = *(s32 *)(self + 72);

    if (t <= 14) {
        if (t & 1) {
            FUN_overlay_22__0219a05c(self, 1u);
            *(s32 *)(self + 156) = 1;
            *(s32 *)(self + 160) = 1;
        } else {
            FUN_overlay_22__0219a05c(self, 0u);
            *(s32 *)(self + 156) = 0;
            if (FUN_overlay_22__0219a860() == 0) {
                *(s32 *)(self + 160) = 0;
            }
        }
    } else if (t >= 15 && t <= 104) {
        FUN_overlay_22__0219a05c(self, 0u);
        *(s32 *)(self + 156) = 0;
        if (FUN_overlay_22__0219a860() == 0) {
            *(s32 *)(self + 160) = 0;
        }
    } else if (t >= 105 && t <= 119) {
        if (t & 1) {
            FUN_overlay_22__0219a05c(self, 1u);
            *(s32 *)(self + 156) = 1;
            *(s32 *)(self + 160) = 1;
        } else {
            FUN_overlay_22__0219a05c(self, 0u);
            *(s32 *)(self + 156) = 0;
            if (FUN_overlay_22__0219a860() == 0) {
                *(s32 *)(self + 160) = 0;
            }
        }
    } else if (t >= 120 && t <= 149) {
        s32 base_y;
        u16 half_ang;
        s32 sin_v;

        FUN_overlay_22__0219a05c(self, 1u);
        *(s32 *)(self + 156) = 1;
        *(s32 *)(self + 160) = 1;
        *(u16 *)(self + 40) = (u16)(*(u16 *)(self + 40) - 0x888u);
        base_y = ((*(s32 *)(self + 72) - 120) * (10 << 10)) / 30;
        half_ang = (u16)(*(u16 *)(self + 40) >> 1);
        sin_v = DAT_020ed83c[((s32)half_ang >> 4) * 2];
        *(s32 *)(self + 20) = base_y + (fx_mul(sin_v, 14 << 10) - 0x800);
        *(s32 *)(self + 16) += *(s32 *)(self + 28);
        *(s32 *)(self + 24) += *(s32 *)(self + 36);
        if (*(s32 *)(self + 72) == 120) {
            FUN_overlay_22__0219ad70(self, 4);
        }
        FUN_overlay_22__0219cff8(self, 1);
    }

    t = *(s32 *)(self + 72);
    if (t >= 15 && t <= 119) {
        s32 diff[3];
        s32 len;
        u16 yaw;
        s32 idx;

        diff[0] = *(s32 *)(self + 16);
        diff[1] = -0x800;
        diff[2] = *(s32 *)(self + 24);
        if (target) {
            diff[0] = *(s32 *)(target + 180);
            diff[2] = *(s32 *)(target + 188);
        }
        diff[0] -= *(s32 *)(self + 16);
        diff[1] -= *(s32 *)(self + 20);
        diff[2] -= *(s32 *)(self + 24);
        if (FUN_0205c86c(diff) > 41) {
            u16 dst_yaw = FUN_0205c9e4(diff[0], diff[2]);
            *(u16 *)(self + 42) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 42), dst_yaw, 0x400);
        }
        len = FUN_0205c86c(diff);
        if (len <= 0x4000) {
            copy_vec3(diff, DAT_020fc958);
        } else {
            s32 denom = 105 - *(s32 *)(self + 72);
            s32 scale = (denom != 0) ? ((len - 0x4000) / denom) : 0;
            FUN_02036368(diff);
            FUN_020991c0(diff, &scale);
        }
        FUN_02036848((s32 *)(self + 16), diff);

        yaw = *(u16 *)(self + 42);
        idx = ((s32)yaw >> 4) * 2;
        *(s32 *)(self + 28) = fx_mul(DAT_020ed83c[idx], 0x555);
        *(s32 *)(self + 32) = 0;
        *(s32 *)(self + 36) = fx_mul(DAT_020ed83c[idx + 1], 0x555);
    }

    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));

    t = *(s32 *)(self + 72);
    if (t == 1) {
        s32 eff_pos[3];
        s32 handle;
        FUN_02035408(eff_pos, *(s32 *)(self + 16), *(s32 *)(self + 20) + (6 << 10), *(s32 *)(self + 24));
        handle = FUN_overlay_22__0219ae68(self, 14, 0, eff_pos);
        FUN_overlay_22__0219af24(self, handle, 16, 1);
    } else if (t == 105) {
        s32 eff_pos[3];
        s32 handle;
        FUN_02035408(eff_pos, *(s32 *)(self + 16), *(s32 *)(self + 20) + (6 << 10), *(s32 *)(self + 24));
        handle = FUN_overlay_22__0219ae68(self, 13, 0, eff_pos);
        FUN_overlay_22__0219af24(self, handle, 16, 1);
    }

    t = *(s32 *)(self + 72);
    if (t == 120) {
        FUN_overlay_22__0219ace0(self, 2u, 0u);
    } else if (t == 149) {
        FUN_overlay_22__0219ad2c(self);
    }

    if (FUN_overlay_22__0219ad48(self) == 1) {
        FUN_overlay_22__0219ad08(self, *(u32 *)(self + 16), *(u32 *)(self + 24));
    }

    t = *(s32 *)(self + 72);
    if (t >= 0 && t <= 119) {
        FUN_overlay_22__0219ae34(self, 5);
    }
    if (*(s32 *)(self + 72) >= 149) {
        FUN_overlay_22__0219cb68(self, 10, (const s8 *)0);
    }
}

void FUN_overlay_22__0219e658(u8 *self) {
    *(s32 *)(self + 200) = 0;
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 4u);
}

void FUN_overlay_22__0219e690(u8 *self) {
    *(s32 *)(self + 200) = 0;
    *(u16 *)(self + 40) = 0;
    FUN_overlay_22__0219aea0(self, (u32 *)(self + 208));
    FUN_overlay_22__0219ad2c(self);
}

void FUN_overlay_22__0219e95c(u8 *self) {
    FUN_overlay_22__0219ad70(self, 18);
    copy_vec3(self + 28, DAT_020fc958);
    *(s32 *)(self + 20) = 5 << 12;
    *(u16 *)(self + 42) = (u16)(*(u16 *)(self + 42) + 0x4000u);
    *(u16 *)(self + 44) = (u16)(*(u16 *)(self + 44) + 0x4000u);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 8u);
}

void FUN_overlay_22__0219ea7c(u8 *self) {
    FUN_overlay_22__0219ad70(self, 18);
    copy_vec3(self + 28, DAT_020fc958);
    FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
    FUN_overlay_22__0219a05c(self, 1u);
    FUN_overlay_22__0219a070(self, 0);
    FUN_overlay_22__0219a0f4(self, 14u);
}

void FUN_overlay_22__0219eac8(u8 *self) {
    FUN_overlay_22__0219ad2c(self);
}

void FUN_overlay_22__0219ead0(u8 *self) {
    s32 eff_pos[3];
    u16 eff_ang = 0;
    s32 t;

    if (FUN_overlay_22__0219a110(self) == 14u) {
        s32 y = *(s32 *)(self + 20);
        y += fx_mul(-0x800 - y, 0x800);
        *(s32 *)(self + 20) = y;
    } else if (*(s32 *)(self + 72) <= 149) {
        u8 *target = (u8 *)FUN_overlay_22__0219a638(FUN_overlay_22__0219a7e8(), 1);
        u32 *g4 = (u32 *)(OV22_PTR(0x021a1788u) + 4);
        s32 acc;
        s32 max_spd;
        u16 yaw;
        s32 idx;

        if (target) {
            u16 dst_yaw = FUN_0205c9e4(*(s32 *)(target + 180) - *(s32 *)(self + 16),
                                       *(s32 *)(target + 188) - *(s32 *)(self + 24));
            *(u16 *)(self + 42) = (u16)FUN_overlay_22__0219a3c4(*(u16 *)(self + 42), (u32)dst_yaw, 0x444);
        }

        if ((*g4 & 1u) == 0u) {
            *(s32 *)OV22_PTR(0x021a13f8u) = 0xf33;
            *g4 |= 1u;
        }
        FUN_020991c0((s32 *)(self + 28), (const s32 *)OV22_PTR(0x021a13f8u));

        t = *(s32 *)(self + 72);
        if (t < 70) {
            acc = 0x1a1;
            max_spd = 0x414;
        } else if (t < 110) {
            acc = 69;
            max_spd = 174;
        } else {
            acc = 174 << 2;
            max_spd = acc << 1;
        }

        yaw = *(u16 *)(self + 42);
        idx = ((s32)yaw >> 4) * 2;
        *(s32 *)(self + 28) += fx_mul(acc, DAT_020ed83c[idx]);
        *(s32 *)(self + 36) += fx_mul(acc, DAT_020ed83c[idx + 1]);

        if (FUN_0205c86c((const s32 *)(self + 28)) > max_spd) {
            FUN_02036368((s32 *)(self + 28));
            FUN_020991c0((s32 *)(self + 28), &max_spd);
        }

        *(s32 *)(self + 16) += *(s32 *)(self + 28);
        *(s32 *)(self + 24) += *(s32 *)(self + 36);
        if (*(s32 *)(self + 72) < 110) {
            *(s32 *)(self + 20) = -0x800;
        } else {
            *(s32 *)(self + 20) -= 105;
        }

        *(u16 *)(self + 40) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 40), 0, 0x333);
        *(u16 *)(self + 44) = FUN_overlay_22__0219a3f0(*(u16 *)(self + 44), 0, 0x333);
        if (FUN_02035b60(15u) == 0u) {
            *(u16 *)(self + 40) = (u16)(*(u16 *)(self + 40) + (u16)(FUN_02035b60(0x2000u) - 0x1000u));
        }
        if (FUN_02035b60(15u) == 0u) {
            *(u16 *)(self + 44) = (u16)(*(u16 *)(self + 44) + (u16)(FUN_02035b60(0x2000u) - 0x1000u));
        }
        if (FUN_02035b60(15u) == 0u) {
            FUN_overlay_22__0219ae4c(self, 2, self + 16);
        }
    }

    copy_vec3(eff_pos, self + 16);
    FUN_overlay_22__0219a9a8(self, 0, eff_pos, &eff_ang);

    if (*(s32 *)(self + 72) <= 149) {
        s32 saved_y = *(s32 *)(self + 20);
        FUN_overlay_22__0219a168(self, (s32 *)(self + 16));
        *(s32 *)(self + 20) = saved_y;
        FUN_overlay_22__0219aa30(self, (const s32 *)(self + 16), *(u16 *)(self + 40), *(u16 *)(self + 42), *(u16 *)(self + 44));
        if ((*(s32 *)(self + 72) % 15) == 0) {
            s32 handle = FUN_overlay_22__0219ae68(self, 19, 0, eff_pos);
            FUN_overlay_22__0219af24(self, handle, 16, 1);
        }
    }

    t = *(s32 *)(self + 72);
    if (t == 70 || t == 110 || t == 150) {
        s32 handle;
        if (t == 150) {
            FUN_overlay_22__0219a05c(self, 0u);
        }
        handle = FUN_overlay_22__0219ae68(self, 20, 0, eff_pos);
        FUN_overlay_22__0219af24(self, handle, 16, 1);
        FUN_overlay_22__0219ada4(self, 3, 3, eff_pos);
        FUN_overlay_22__0219ace0(self, 6u, 0u);
        FUN_overlay_22__0219ad08(self, *(u32 *)(self + 16), *(u32 *)(self + 24));
    } else if (t == 85 || t == 125 || t == 164) {
        FUN_overlay_22__0219ad2c(self);
    }
}

void FUN_overlay_22__0219ed9c(s8 *dst, s8 a, s8 b, s8 c) {
    dst[0] = a;
    dst[1] = -1;
    dst[2] = b;
    dst[3] = c;
}

/* =========================================================================
 * Sync packet sender + AI controller split-ready flags (0x0219f0cc..0x021a0558)
 * ========================================================================= */

void FUN_overlay_22__0219f0cc(u8 *self, const s8 *rec) {
    u8 pkt[16];

    FUN_overlay_22__0219f12c(pkt);
    FUN_overlay_22__0219f13c((s8 *)(pkt + 12));
    FUN_overlay_22__0219f14c(pkt, 0, 16);
    *(u32 *)(pkt + 4) = *(u32 *)(self + 12);
    FUN_overlay_22__0219f164((s8 *)(pkt + 12), rec);
    FUN_020bce3c(pkt);
    if (FUN_02084bd4(DAT_0211a51c) == 1 && FUN_02084d00(DAT_0211a51c) == 1) {
        FUN_overlay_22__0219f180(self, pkt);
    }
}

s32 FUN_overlay_22__021a0540(u8 *self, s32 val) {
    void *cur = *(void **)(self + 8);
    if (cur && cur == *(void **)(self + 112)) {
        *(s32 *)(self + 76) = val;
        return 1;
    }
    return 0;
}

s32 FUN_overlay_22__021a0558(u8 *self, s32 val) {
    void *cur = *(void **)(self + 8);
    if (cur && cur == *(void **)(self + 112)) {
        *(s32 *)(self + 80) = val;
        return 1;
    }
    return 0;
}

/* =========================================================================
 * 20 empty (bx lr) ov022 vtable / PMF methods
 * ========================================================================= */

/* 1-arg PMF / AI-state methods */
void FUN_overlay_22__021991cc(void *self) { (void)self; }
void FUN_overlay_22__02199368(void *self) { (void)self; }
void FUN_overlay_22__021994dc(void *self) { (void)self; }
void FUN_overlay_22__021995d8(void *self) { (void)self; }
void FUN_overlay_22__02199738(void *self) { (void)self; }
void FUN_overlay_22__02199f04(void *self) { (void)self; }
void FUN_overlay_22__0219c7dc(void *self) { (void)self; }
void FUN_overlay_22__0219e9c0(void *self) { (void)self; }
void FUN_overlay_22__0219edd4(void *self) { (void)self; }
void FUN_overlay_22__0219ee00(void *self) { (void)self; }
void FUN_overlay_22__0219eea8(void *self) { (void)self; }
void FUN_overlay_22__0219eed4(void *self) { (void)self; }
void FUN_overlay_22__021a074c(void *self) { (void)self; }
void FUN_overlay_22__021a0750(void *self) { (void)self; }
void FUN_overlay_22__021a0754(void *self) { (void)self; }
void FUN_overlay_22__021a07bc(void *self) { (void)self; }
void FUN_overlay_22__021a095c(void *self) { (void)self; }

/* 2-arg base projectile virtual methods (vt@0x021a1698 slots 0..2) */
void FUN_overlay_22__0219f624(void *self, void *owner) { (void)self; (void)owner; }
void FUN_overlay_22__0219f6fc(void *self, void *owner) { (void)self; (void)owner; }
void FUN_overlay_22__021a00b8(void *self, void *owner) { (void)self; (void)owner; }
