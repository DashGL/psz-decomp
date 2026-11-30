/* ============================================================================
 * HUD[4]: Items (0x02124ad4..0x02126950)
 * Missing ov004 functions decompiled for wasm32 native port.
 * ============================================================================ */
typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

extern u8 g_ov004_mem[];
extern u8 g_arm9_mem[];

#define OV4_PTR(addr)  (g_ov004_mem + ((u32)(addr) - 0x0211e640u))
#define OV4_U32(addr)  (*(u32 *)OV4_PTR(addr))
#define OV4_S32(addr)  (*(s32 *)OV4_PTR(addr))
#define OV4_PV(addr)   (*(void **)OV4_PTR(addr))
#define ARM9_PTR(addr) (g_arm9_mem + ((u32)(addr) - 0x02000000u))
#define ARM9_PV(addr)  (*(void **)ARM9_PTR(addr))
#define ARM9_U32(addr) (*(u32 *)ARM9_PTR(addr))

/* ARM9 callees (signatures verified against src/arm9 and port/shim) */
extern void *FUN_02039534(void *, const void *);
extern void *FUN_0203955c(void *);
extern int   FUN_0203a1a8(u8 *, int);
extern int   FUN_0203a1fc(void *);
extern void *FUN_0203b3b4(void *);
extern void  FUN_0203d010(void *);
extern int   FUN_0204daec(void *);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32, void *, u32);
extern void  FUN_02070174(void *, void *, int);
extern void  FUN_02071d0c(void *);
extern void *FUN_02072af0(void);
extern int   FUN_02072c20(void *, int, int);
extern void *FUN_02077f3c(void);
extern int   FUN_02077fec(void *);
extern int   FUN_02078038(void *);
extern void *FUN_02079114(void);
extern void  FUN_02079160(void *, const s32 *, u16, int, int, int, int, int, int);
extern void  FUN_0207920c(void *, s32, s32, int, u16, int, int);
extern void *FUN_02084568(void *);
extern void *FUN_020845a8(void *);
extern void *FUN_02084638(void *);
extern int   FUN_02084900(void *);
extern u32   FUN_020849d4(void *);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern s32   FUN_02087138(void *);
extern void *FUN_02088c7c(void);
extern void  FUN_02088cac(void);
extern void  FUN_02088ee8(void *);
extern void  FUN_0208b52c(void *, void *, int, const u32 *);
extern int   FUN_0208b8cc(void *, void *);
extern int   FUN_0208b99c(void *, void *);
extern void *FUN_0208bce4(void);
extern void  FUN_0208bd14(void *);
extern void  FUN_0208bdb8(void);
extern int   FUN_0209ca8c(char *, u8 *);
extern void *FUN_0209e0b0(u8 *);
extern void  FUN_020a1120(void);
extern void  FUN_020ac684(void *, int);
extern void  FUN_020ac6fc(void *);
extern void  FUN_020ac768(void *, int);
extern void  FUN_020ac7b8(void *);
extern void  FUN_020ac7ec(void *, int);
extern void  FUN_020ac854(void *);
extern void *FUN_020b00ac(void *, int);
extern void *FUN_020b00d0(void *, int);
extern int   FUN_020b0450(void *, int, int);
extern int   FUN_020b0494(void *);
extern int   FUN_020b077c(void *);
extern int   FUN_020b07f4(void *);
extern int   FUN_020b086c(void *);
extern int   FUN_020b08e4(void *, u32);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern int   FUN_020bbf6c(u32);
extern int   FUN_020bbf94(u32);
extern void  FUN_020c193c(u32, u32, int, u32, int);
extern void *FUN_020c1fc8(void);
extern int   FUN_020c247c(void *, const void *, u32);
extern int   FUN_020c2608(void *, int);
extern void  FUN_020c2624(void *, s32 *);
extern void *FUN_020c2b50(void *);
extern void *FUN_020c2b68(void *);
extern void  FUN_020c2bfc(void *, const void *, u32, u32, u32);
extern void  FUN_020c2c4c(void *);
extern int   FUN_020c2c80(void *);
extern void  FUN_020c2c8c(void *);
extern void  FUN_020c32b4(void *, u32);
extern void  FUN_020c331c(u32, u32, u32, int);
extern void  FUN_020c3788(void *, const char *, int, int, u32);
extern void  FUN_020c38f0(void *, u32);

/* Existing src/ov004 callees in HUD[4] range */
extern void *FUN_overlay_4__02124bf8(u8 *);
extern void  FUN_overlay_4__02124fa0(void *, s32 *, s32 *, int);
extern void  FUN_overlay_4__0212512c(void *, u32);
extern void  FUN_overlay_4__02125138(u8 *);
extern void  FUN_overlay_4__02125168(u8 *);
extern void  FUN_overlay_4__021251b8(void *);
extern void  FUN_overlay_4__021251dc(void *);
extern void *FUN_overlay_4__02125764(void *, const void *);
extern int   FUN_overlay_4__02125b5c(void *);
extern void  FUN_overlay_4__021263e0(void *);
extern void  FUN_overlay_4__02126460(void *);
extern void  FUN_overlay_4__02126504(void *);
extern void  FUN_overlay_4__02126554(void *);
extern void  FUN_overlay_4__021265b8(void *);
extern void  FUN_overlay_4__02126758(void *);
extern void  FUN_overlay_4__021268c0(void *);

/* Forward declarations for internal HUD[4] functions defined below */
void *FUN_overlay_4__02124cd4(void);
void  FUN_overlay_4__02124cfc(u8 *self);
void  FUN_overlay_4__02124d28(u8 *self);
void  FUN_overlay_4__02124d74(u8 *self);
void  FUN_overlay_4__021250f8(u8 *self);
void  FUN_overlay_4__021252a4(u8 *self);
void  FUN_overlay_4__021252c4(u8 *self);
void  FUN_overlay_4__02125348(u8 *self);
void  FUN_overlay_4__0212539c(u8 *self, u8 *item);
void  FUN_overlay_4__0212542c(u8 *self, u8 *item);
void  FUN_overlay_4__021254f8(u8 *self);
void  FUN_overlay_4__02125780(u8 *self);
void  FUN_overlay_4__02125794(u8 *self);
void  FUN_overlay_4__0212597c(u8 *self);
void  FUN_overlay_4__02125d94(u8 *self);
void  FUN_overlay_4__02125ec8(u8 *self);
void  FUN_overlay_4__02126258(u8 *self);
void  FUN_overlay_4__021262e4(u8 *self);
void  FUN_overlay_4__02126340(u8 *self);
void  FUN_overlay_4__0212683c(u8 *self, u8 *item, s32 bag_idx);
void  FUN_overlay_4__0212688c(u8 *self, u8 *item);

/* 0x02124ad4: HUD[4] Items Enter */
void FUN_overlay_4__02124ad4(void) {
    void *player = ARM9_PV(0x02108d04u);
    if (player) {
        *(u32 *)((u8 *)player + 0x250) |= 1u;
        FUN_0203d010(player);
    }
    *(volatile u16 *)0x0400100eu =
        (u16)((*(volatile u16 *)0x0400100eu & 0x43u) | (0xc5u << 2));
    if (!OV4_PV(0x02195f84u)) {
        void *p = FUN_020ba894(4u);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02195f84u) = p;
    }
    FUN_020c2c4c(OV4_PV(0x02195f84u));
    FUN_020c2bfc(OV4_PV(0x02195f84u), OV4_PTR(0x0212e8c8u), 7u, 3u, 5u);
    OV4_U32(0x02195f88u) = 0u;
}

/* 0x02124b4c: HUD[4] Items Exit */
void FUN_overlay_4__02124b4c(void) {
    void *bg;
    void *player;

    FUN_overlay_4__02124d28((u8 *)FUN_overlay_4__02124cd4());
    OV4_U32(0x02195f88u) = 0u;
    bg = OV4_PV(0x02195f84u);
    if (bg) {
        FUN_020c2c4c(bg);
        FUN_020c2c8c(bg);
        FUN_020c2b68(bg);
        FUN_020ba8ac(bg);
        OV4_PV(0x02195f84u) = (void *)0;
    }
    /* Clear Sub-BG1 text tilemap so Items text never bleeds back to Start Menu */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);

    player = ARM9_PV(0x02108d04u);
    if (player) {
        void (**vt)(void *) = *(void (***)(void *))player;
        if (vt && vt[23]) vt[23](player);
    }
}

/* 0x02124ba0: HUD[4] Items Update */
void FUN_overlay_4__02124ba0(void) {
    if (OV4_U32(0x02195f88u) == 0u) {
        if (FUN_020c2c80(OV4_PV(0x02195f84u)) != 0) {
            OV4_U32(0x02195f88u) = 1u;
            FUN_overlay_4__02124cfc((u8 *)FUN_overlay_4__02124cd4());
        }
        return;
    }
    FUN_overlay_4__02124d74((u8 *)FUN_overlay_4__02124cd4());
    if (FUN_020bbf6c(8u) != 0) {
        FUN_02072c20(FUN_02072af0(), 0, 1);
    }
}

/* 0x02124cd4: Items UI singleton getter/constructor */
void *FUN_overlay_4__02124cd4(void) {
    if (!OV4_PV(0x02195f8cu)) {
        void *p = FUN_020ba894(0xc0u);
        if (p) p = FUN_overlay_4__02124bf8((u8 *)p);
        OV4_PV(0x02195f8cu) = p;
    }
    return OV4_PV(0x02195f8cu);
}

/* 0x02124cfc: Load Items sprite archive */
void FUN_overlay_4__02124cfc(u8 *self) {
    *(s32 *)(self + 0x94) = FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212e8e0u), 2u);
    *(u32 *)(self + 0xbc) &= ~1u;
}

/* 0x02124d28: Teardown Items UI and destroy singleton */
void FUN_overlay_4__02124d28(u8 *self) {
    void *obj;
    void *inst;

    FUN_0208bdb8();
    FUN_020c2624(FUN_020c1fc8(), (s32 *)(self + 0x94));
    FUN_02088cac();
    obj = *(void **)(self + 0xa0);
    if (obj) {
        void (**vt)(void *) = *(void (***)(void *))obj;
        if (vt && vt[1]) vt[1](obj);
        *(void **)(self + 0xa0) = (void *)0;
    }
    inst = OV4_PV(0x02195f8cu);
    if (inst) {
        FUN_020ba8ac(inst);
        OV4_PV(0x02195f8cu) = (void *)0;
    }
}

/* 0x02124d74: Main per-frame update & draw for Items UI */
void FUN_overlay_4__02124d74(u8 *self) {
    void *player = ARM9_PV(0x02108d04u);
    if (player) {
        *(u32 *)((u8 *)player + 0x250) |= 1u;
        FUN_0203d010(player);
    }

    if ((*(u32 *)(self + 0xbc) & 1u) == 0u) {
        if (FUN_020c2608(FUN_020c1fc8(), *(s32 *)(self + 0x94)) != 0) {
            *(u32 *)(self + 0xbc) |= 1u;
        }
        return;
    }

    FUN_overlay_4__021250f8(self);
    if (*(s32 *)(self + 0) <= 0) {
        return;
    }

    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }

    FUN_overlay_4__02125ec8(self);

    switch (*(s32 *)(self + 0)) {
    case 6:
    case 8:
        break;
    case 7:
        FUN_overlay_4__02126258(self);
        break;
    case 9:
        FUN_overlay_4__021262e4(self);
        break;
    default:
        FUN_overlay_4__021263e0(self);
        break;
    }

    FUN_overlay_4__021265b8(self);
    FUN_overlay_4__02126340(self);

    if (FUN_02087138(FUN_02086e3c()) != 0) {
        s32 xy[2];
        u8 *inv;
        void *num;
        int used;
        int cap;

        xy[0] = 0x76 << 12;
        xy[1] = 0x00155000;
        inv = (u8 *)FUN_02086e3c();
        num = FUN_02079114();
        used = FUN_020b0494(inv + 0x10);
        FUN_02079160(num, xy, 2u, 2, used, -1, -1, 8, 0);

        xy[0] = 0x8e << 12;
        inv = (u8 *)FUN_02086e3c();
        num = FUN_02079114();
        cap = (int)*(s16 *)(inv + 0x18);
        FUN_02079160(num, xy, 2u, 2, cap, -1, -1, 8, 0);
    }

    FUN_overlay_4__02126460(self);
    FUN_overlay_4__02126504(self);
    FUN_overlay_4__02126554(self);
}

/* 0x021250f8: State table dispatcher (0x0212d9b8, 11 states) */
void FUN_overlay_4__021250f8(u8 *self) {
    s32 st = *(s32 *)(self + 0);
    switch (st) {
    case 0:  FUN_overlay_4__02125138(self); break;
    case 1:  FUN_overlay_4__02125168(self); break;
    case 2:  FUN_overlay_4__021251b8(self); break;
    case 3:  FUN_overlay_4__021251dc(self); break;
    case 4:  FUN_overlay_4__021252a4(self); break;
    case 5:  FUN_overlay_4__021252c4(self); break;
    case 6:  FUN_overlay_4__02125348(self); break;
    case 7:  FUN_overlay_4__021254f8(self); break;
    case 8:  FUN_overlay_4__02125780(self); break;
    case 9:  FUN_overlay_4__02125794(self); break;
    case 10: FUN_overlay_4__0212597c(self); break;
    default: break;
    }
}

/* 0x021252a4: State 4 — enter item description view */
void FUN_overlay_4__021252a4(u8 *self) {
    s32 grp = *(s32 *)(self + 0x64);
    *(s32 *)(self + 0x60) = *(s32 *)(self + 0x4c + grp * 4);
    *(s32 *)(self + 0x4c + grp * 4) = *(s32 *)(self + 0x38 + grp * 4) + 5;
    FUN_overlay_4__0212512c(self, 5u);
}

/* 0x021252c4: State 5 — item description view */
void FUN_overlay_4__021252c4(u8 *self) {
    if (FUN_020bbf6c(2u) != 0 || FUN_020bbf6c(0x800u) != 0) {
        s32 grp = *(s32 *)(self + 0x64);
        FUN_020c193c(0u, 1u, 0, 0u, -1);
        *(s32 *)(self + 0x4c + grp * 4) = *(s32 *)(self + 0x60);
        *(s32 *)(self + 0x5c) = -1;
        *(u32 *)(self + 0xbc) &= ~8u;
        *(u32 *)(self + 0xbc) &= ~4u;
        if (*(s32 *)(self + 4) == 10) {
            *(s32 *)(self + 4) = 0;
            FUN_overlay_4__0212512c(self, 10u);
        } else {
            FUN_overlay_4__0212512c(self, 3u);
        }
    }
    FUN_overlay_4__021268c0(self);
}

/* 0x02125348: State 6 — populate action submenu for selected item */
void FUN_overlay_4__02125348(u8 *self) {
    if (FUN_02087138(FUN_02086e3c()) != 0) {
        s32 grp = *(s32 *)(self + 0x64);
        s32 idx = *(s32 *)(self + 0x38 + grp * 4);
        u8 *entry = OV4_PTR(0x021965d0u) + grp * 0x640 + idx * 0x14;
        if ((u32)(grp - 1) <= 1u) {
            FUN_overlay_4__0212542c(self, entry);
        } else {
            FUN_overlay_4__0212539c(self, entry);
        }
        FUN_02088ee8(FUN_02088c7c());
        FUN_overlay_4__0212512c(self, 7u);
    }
}

/* 0x0212539c: Build action menu for consumable/misc items (groups 0, 3) */
void FUN_overlay_4__0212539c(u8 *self, u8 *item) {
    s32 grp = *(s32 *)(self + 0x64);
    u8 *slot;

    if (grp != 0 && grp != 3) {
        return;
    }

    slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    if (slot && (s8)slot[0x20] == 2) {
        u8 key0[4];
        key0[0] = item[0];
        key0[1] = item[1];
        key0[2] = item[2];
        key0[3] = item[3];
        if (FUN_0203a1a8(key0, 0) != 0) {
            u8 key1[4];
            key1[0] = item[0];
            key1[1] = item[1];
            key1[2] = item[2];
            key1[3] = item[3];
            if (key1[2] == 9u) {
                *(s32 *)(self + 0x6c) = 6;
                *(s32 *)(self + 0x78) = 1;
                return;
            }
        }
    }

    *(s32 *)(self + 0x6c) = (FUN_0208b8cc(FUN_02088c7c(), item) == 0) ? 1 : 0;
    *(s32 *)(self + 0x70) = 6;
    *(s32 *)(self + 0x78) = 2;
}

/* 0x0212542c: Build action menu for equipment items (groups 1, 2) */
void FUN_overlay_4__0212542c(u8 *self, u8 *item) {
    s32 grp = *(s32 *)(self + 0x64);
    s32 idx;
    s32 bag_idx;
    u8 kind;

    if ((u32)(grp - 1) > 1u) {
        return;
    }

    idx = *(s32 *)(self + 0x38 + grp * 4);
    bag_idx = *(s32 *)(OV4_PTR(0x021965e0u) + grp * 0x640 + idx * 0x14);

    if (bag_idx == FUN_020b077c(FUN_02086e3c()) ||
        bag_idx == FUN_020b07f4(FUN_02086e3c()) ||
        bag_idx == FUN_020b086c(FUN_02086e3c())) {
        *(s32 *)(self + 0x6c) = 4;
        *(s32 *)(self + 0x70) = 5;
        *(s32 *)(self + 0x78) = 2;
        return;
    }

    grp = *(s32 *)(self + 0x64);
    idx = *(s32 *)(self + 0x38 + grp * 4);
    kind = *(OV4_PTR(0x021965d0u) + grp * 0x640 + idx * 0x14);
    if (kind == 2u) {
        u32 u;
        *(s32 *)(self + 0x6c) = 6;
        *(s32 *)(self + 0x78) = 1;
        for (u = 0; u < 4u; u++) {
            if (bag_idx == FUN_020b08e4(FUN_02086e3c(), u)) {
                *(s32 *)(self + 0x6c) = 5;
                return;
            }
        }
        return;
    }

    *(s32 *)(self + 0x6c) = (FUN_0208b99c(FUN_02088c7c(), item) == 0) ? 3 : 2;
    *(s32 *)(self + 0x70) = 6;
    *(s32 *)(self + 0x78) = 2;
}

/* 0x021254f8: State 7 — action submenu input & execution */
void FUN_overlay_4__021254f8(u8 *self) {
    s32 grp;
    s32 idx;
    u8 *entry;
    s32 bag_idx;
    void *player;
    s32 cmd;

    if (FUN_020bbf6c(2u) != 0) {
        FUN_020c193c(0u, 1u, 0, 0u, -1);
        FUN_overlay_4__0212512c(self, 1u);
        return;
    }

    FUN_overlay_4__021268c0(self);

    if (*(s32 *)(self + 0x74) <= -1) {
        *(s32 *)(self + 0x74) = 0;
    }

    if (FUN_020bbf94(0x80u) != 0 || FUN_020bbf94(0x40u) != 0) {
        s32 cur;
        s32 cnt;
        FUN_020c193c(0u, 2u, 0, 0u, -1);
        cur = (*(s32 *)(self + 0x74) == 0) ? 1 : 0;
        *(s32 *)(self + 0x74) = cur;
        cnt = *(s32 *)(self + 0x78);
        if (cur >= cnt) {
            *(s32 *)(self + 0x74) = cnt - 1;
        }
    }

    grp = *(s32 *)(self + 0x64);
    idx = *(s32 *)(self + 0x38 + grp * 4);
    entry = OV4_PTR(0x021965d0u) + grp * 0x640 + idx * 0x14;
    bag_idx = *(s32 *)(OV4_PTR(0x021965e0u) + grp * 0x640 + idx * 0x14);

    if (FUN_02087138(FUN_02086e3c()) == 0) {
        return;
    }

    FUN_overlay_4__0212539c(self, entry);
    FUN_overlay_4__0212542c(self, entry);

    if ((*(u32 *)(self + 0xbc) & 0x10u) != 0 || FUN_020bbf6c(1u) == 0) {
        return;
    }

    player = ARM9_PV(0x02108d04u);
    if (!player) {
        return;
    }

    cmd = *(s32 *)(self + 0x6c + (*(s32 *)(self + 0x74)) * 4);
    switch (cmd) {
    case 0:
        if (entry[1] == 4u) {
            s32 g = *(s32 *)(self + 0x64);
            s32 i = *(s32 *)(self + 0x38 + g * 4);
            *(u32 *)(self + 0xbc) &= ~4u;
            FUN_overlay_4__02125764(
                self + 0xa4,
                OV4_PTR(0x021965d0u) + g * 0x640 + i * 0x14);
            *(s32 *)(self + 0x34) = 0;
            *(s32 *)(self + 0x48) = 0;
            FUN_overlay_4__02125d94(self);
            FUN_overlay_4__0212512c(self, 10u);
        } else {
            FUN_02070174(player, entry, 1);
            FUN_overlay_4__0212512c(self, 1u);
            *(s32 *)(self + 0x74) = -1;
        }
        FUN_020c193c(0u, 0u, 0, 0u, -1);
        break;
    case 2:
        if (FUN_0208b99c(FUN_02088c7c(), entry) == 1) {
            FUN_overlay_4__0212683c(self, entry, bag_idx);
            FUN_020c193c(0u, 0u, 0, 0u, -1);
            FUN_overlay_4__0212512c(self, 1u);
            *(s32 *)(self + 0x74) = -1;
        } else {
            FUN_020c193c(0u, 5u, 0, 0u, -1);
        }
        break;
    case 4:
        FUN_overlay_4__0212688c(self, entry);
        FUN_overlay_4__0212512c(self, 3u);
        FUN_020c193c(0u, 0u, 0, 0u, -1);
        *(s32 *)(self + 0x74) = -1;
        break;
    case 6: {
        u8 key[4];
        FUN_020c193c(0u, 0u, 0, 0u, -1);
        *(s32 *)(self + 0x74) = -1;
        key[0] = entry[0];
        key[1] = entry[1];
        key[2] = entry[2];
        key[3] = entry[3];
        if (FUN_02084900(key) != 0) {
            FUN_overlay_4__0212512c(self, 8u);
        } else {
            FUN_020b0450((u8 *)FUN_02086e3c() + 0x10, bag_idx, -1);
            FUN_overlay_4__0212512c(self, 1u);
        }
        break;
    }
    default:
        FUN_020c193c(0u, 5u, 0, 0u, -1);
        break;
    }
}

/* 0x02125780: State 8 — initialize drop quantity selector */
void FUN_overlay_4__02125780(u8 *self) {
    *(s32 *)(self + 0x7c) = 1;
    *(s32 *)(self + 0x80) = 1;
    FUN_overlay_4__0212512c(self, 9u);
}

/* 0x02125794: State 9 — drop quantity selector */
void FUN_overlay_4__02125794(u8 *self) {
    if (FUN_02087138(FUN_02086e3c()) != 0) {
        s32 grp = *(s32 *)(self + 0x64);
        s32 idx = *(s32 *)(self + 0x38 + grp * 4);
        s32 bag_idx = *(s32 *)(OV4_PTR(0x021965e0u) + grp * 0x640 + idx * 0x14);
        const u32 *src = (const u32 *)FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, bag_idx);
        u32 item_copy[4];
        s32 max_qty = 1;
        int changed = 0;

        if (src) {
            item_copy[0] = src[0];
            item_copy[1] = src[1];
            item_copy[2] = src[2];
            item_copy[3] = src[3];
            max_qty = (s32)FUN_020849d4(item_copy);
        }

        if (FUN_020bbf94(0x80u) != 0) {
            if (*(s32 *)(self + 0x80) == 1) {
                *(s32 *)(self + 0x80) = max_qty;
            } else {
                *(s32 *)(self + 0x80) -= *(s32 *)(self + 0x7c);
            }
            *(s32 *)(self + 0x98) = 3;
            *(s32 *)(self + 0x9c) = 3;
            changed = 1;
        } else if (FUN_020bbf94(0x40u) != 0) {
            if (*(s32 *)(self + 0x80) == max_qty) {
                *(s32 *)(self + 0x80) = 1;
            } else {
                *(s32 *)(self + 0x80) += *(s32 *)(self + 0x7c);
            }
            *(s32 *)(self + 0x98) = 3;
            *(s32 *)(self + 0x9c) = 2;
            changed = 1;
        } else if (FUN_020bbf6c(0x10u) != 0) {
            if (*(s32 *)(self + 0x7c) == 1) {
                *(s32 *)(self + 0x80) = 1;
            } else {
                *(s32 *)(self + 0x7c) = 1;
            }
            changed = 1;
        } else if (FUN_020bbf6c(0x20u) != 0) {
            if (*(s32 *)(self + 0x7c) == 10) {
                *(s32 *)(self + 0x80) = max_qty;
            } else {
                *(s32 *)(self + 0x7c) = 10;
            }
            changed = 1;
        }

        if (changed == 1) {
            FUN_020c193c(0u, 2u, 0, 0u, -1);
        }
        if (*(s32 *)(self + 0x80) < 1) {
            *(s32 *)(self + 0x80) = 1;
        }
        if (*(s32 *)(self + 0x80) > max_qty) {
            *(s32 *)(self + 0x80) = max_qty;
        }
    }

    FUN_overlay_4__021262e4(self);

    if ((*(u32 *)(self + 0xbc) & 0x10u) == 0u && FUN_020bbf6c(1u) != 0) {
        s32 qty = *(s32 *)(self + 0x80);
        s32 grp = *(s32 *)(self + 0x64);
        s32 idx = *(s32 *)(self + 0x38 + grp * 4);
        s32 bag_idx = *(s32 *)(OV4_PTR(0x021965e0u) + grp * 0x640 + idx * 0x14);
        FUN_020c193c(0u, 0u, 0, 0u, -1);
        FUN_020b0450((u8 *)FUN_02086e3c() + 0x10, bag_idx, qty);
        FUN_overlay_4__02125b5c(self);
        FUN_overlay_4__0212512c(self, 1u);
    } else if (FUN_020bbf6c(2u) != 0) {
        FUN_020c193c(0u, 1u, 0, 0u, -1);
        *(s32 *)(self + 0x74) = 0;
        FUN_overlay_4__0212512c(self, 6u);
    }

    FUN_overlay_4__021268c0(self);
}

/* 0x0212597c: State 10 — grinder target selection & grinding */
void FUN_overlay_4__0212597c(u8 *self) {
    FUN_overlay_4__02124fa0(
        self,
        (s32 *)(self + 0x34),
        (s32 *)(self + 0x48),
        *(s32 *)(self + 0x90));

    if (*(s32 *)(self + 0xb8) > 0) {
        (*(s32 *)(self + 0xb8))--;
    }

    if ((*(u32 *)(self + 0xbc) & 0x10u) == 0u &&
        FUN_020bbf6c(1u) != 0 &&
        *(s32 *)(self + 0xb8) == 0) {
        *(s32 *)(self + 0xb8) = 15;
        if (*(s32 *)(self + 0x90) != 0 && FUN_02087138(FUN_02086e3c()) == 1) {
            u32 remaining;
            s32 grinder_bag_idx;
            u8 *ent;
            u32 w;
            u32 grind;
            void *player;
            u8 *inv_arr;

            *(u32 *)(self + 0xbc) &= ~4u;
            remaining = FUN_020849d4(self + 0xa4);
            grinder_bag_idx = *(s32 *)(self + 0xb4);
            FUN_020b0450((u8 *)FUN_02086e3c() + 0x10, grinder_bag_idx, 1);
            FUN_02039534(
                self + 0xa4,
                FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, *(s32 *)(self + 0xb4)));

            ent = OV4_PTR(0x02195f90u) + (*(s32 *)(self + 0x34)) * 0x14;
            w = *(u32 *)(ent + 4);
            grind = ((u32)((s32)(w & 0xfe000000u) >> 25)) & 0x7fu;
            *(u32 *)(ent + 4) = (w & 0x01ffffffu) | ((grind + 1u) << 25);

            player = ARM9_PV(0x02108d04u);
            if (player) {
                FUN_0203b3b4(player);
            }

            if (FUN_0204daec(OV4_PTR(0x02195f90u) + (*(s32 *)(self + 0x34)) * 0x14) != 0) {
                FUN_020a1120();
            }

            inv_arr = *(u8 **)((u8 *)FUN_02086e3c() + 0x14);
            if (inv_arr) {
                s32 sel0 = *(s32 *)(self + 0x34);
                s32 bag_idx = *(s32 *)(OV4_PTR(0x02195fa0u) + sel0 * 0x14);
                FUN_02039534(inv_arr + (bag_idx << 4), OV4_PTR(0x02195f90u) + sel0 * 0x14);
            }

            FUN_020c193c(0u, 0u, 0, 0u, -1);
            *(u32 *)(self + 0xbc) &= ~4u;
            if (remaining == 1u) {
                *(s32 *)(self + 0x74) = 0;
                FUN_overlay_4__0212512c(self, 1u);
                return;
            }
            FUN_overlay_4__02125b5c(self);
            FUN_overlay_4__02125d94(self);
        } else {
            FUN_020c193c(0u, 5u, 0, 0u, -1);
        }
    }

    if (FUN_020bbf6c(0x800u) != 0) {
        *(s32 *)(self + 4) = *(s32 *)(self + 0);
        FUN_overlay_4__0212512c(self, 4u);
    }
    if (FUN_020bbf6c(2u) != 0) {
        FUN_020c193c(0u, 1u, 0, 0u, -1);
        *(s32 *)(self + 0x74) = 0;
        *(u32 *)(self + 0xbc) &= ~4u;
        FUN_overlay_4__0212512c(self, 1u);
    }

    FUN_overlay_4__021268c0(self);
}

/* 0x02125d94: Build list of grindable equipment at 0x02195f90 */
void FUN_overlay_4__02125d94(u8 *self) {
    int i;
    u8 gkey[4];
    void *ginfo;
    s32 max_rarity = 0;
    s32 count = 0;
    int grp;

    for (i = 0; i < 80; i++) {
        u8 *dst = OV4_PTR(0x02195f90u) + i * 0x14;
        FUN_0203955c(dst);
        *(s32 *)(dst + 0x10) = -1;
    }

    gkey[0] = self[0xa4];
    gkey[1] = self[0xa5];
    gkey[2] = self[0xa6];
    gkey[3] = self[0xa7];
    ginfo = FUN_02084638(gkey);
    if (ginfo) {
        max_rarity = (s32)((*(u16 *)ginfo) & 0x1fu) + 3;
    }

    for (grp = 1; grp <= 2; grp++) {
        u8 *grp_base = OV4_PTR(0x021965d0u) + grp * 0x640;
        int slot;
        for (slot = 0; slot < 80; slot++) {
            u8 *src_ent = grp_base + slot * 0x14;
            u32 item[4];
            u8 *item_b = (u8 *)item;
            s32 max_grind = 0;
            s32 rarity = 0;
            s32 cur_grind;

            item[0] = *(const u32 *)(src_ent + 0);
            item[1] = *(const u32 *)(src_ent + 4);
            item[2] = *(const u32 *)(src_ent + 8);
            item[3] = *(const u32 *)(src_ent + 12);

            if (*(s32 *)(src_ent + 0x10) < 0) {
                continue;
            }

            if (item_b[0] == 0u) {
                u8 key[4];
                u8 *w;
                key[0] = item_b[0];
                key[1] = item_b[1];
                key[2] = item_b[2];
                key[3] = item_b[3];
                w = (u8 *)FUN_02084568(key);
                if (w) {
                    max_grind = (s32)(s8)w[4];
                    rarity = (s32)((u32)(*(u16 *)(w + 0xa)) >> 11) + 1;
                }
            } else if (item_b[0] == 1u) {
                u8 key[4];
                u8 *a;
                key[0] = item_b[0];
                key[1] = item_b[1];
                key[2] = item_b[2];
                key[3] = item_b[3];
                a = (u8 *)FUN_020845a8(key);
                if (a) {
                    max_grind = (s32)(s8)a[9];
                    rarity = (s32)((*(u16 *)a) & 0x1fu) + 1;
                }
            }

            cur_grind = (s32)(((u32)((s32)(item[1] & 0xfe000000u) >> 25)) & 0x7fu);
            if (max_grind > cur_grind && rarity <= max_rarity) {
                u8 *dst = OV4_PTR(0x02195f90u) + count * 0x14;
                FUN_02039534(dst, item);
                *(s32 *)(dst + 0x10) = *(s32 *)(src_ent + 0x10);
                count++;
            }
        }
    }

    *(s32 *)(self + 0x90) = count;
}

/* 0x02125ec8: Render item list names, icons, quantities, or description */
void FUN_overlay_4__02125ec8(u8 *self) {
    s32 st;

    if ((*(u32 *)(self + 0xbc) & 2u) == 0u) {
        return;
    }

    st = *(s32 *)(self + 0);
    if (st == 4) {
        u8 *src;
        u32 item[4];
        char name[28];

        if (*(s32 *)(self + 4) == 10) {
            src = OV4_PTR(0x02195f90u) + (*(s32 *)(self + 0x34)) * 0x14;
        } else {
            s32 grp = *(s32 *)(self + 0x64);
            src = OV4_PTR(0x021965d0u) + grp * 0x640 + (*(s32 *)(self + 0x38 + grp * 4)) * 0x14;
        }
        item[0] = *(const u32 *)(src + 0);
        item[1] = *(const u32 *)(src + 4);
        item[2] = *(const u32 *)(src + 8);
        item[3] = *(const u32 *)(src + 12);

        FUN_020c38f0(*(void **)(self + 0xa0), 0u);
        if (FUN_0209ca8c(name, (u8 *)item) == 1) {
            FUN_020c3788(*(void **)(self + 0xa0), name, 0xf, 0, 2u);
        }
        return;
    }

    if (st == 5) {
        u8 *src;
        s32 bag_idx;
        u32 item[4];
        u32 pos[2];

        if (*(s32 *)(self + 4) == 10) {
            s32 sel0 = *(s32 *)(self + 0x34);
            src = OV4_PTR(0x02195f90u) + sel0 * 0x14;
            bag_idx = *(s32 *)(OV4_PTR(0x02195fa0u) + sel0 * 0x14);
        } else {
            s32 grp = *(s32 *)(self + 0x64);
            s32 idx = *(s32 *)(self + 0x38 + grp * 4);
            src = OV4_PTR(0x021965d0u) + grp * 0x640 + idx * 0x14;
            bag_idx = *(s32 *)(OV4_PTR(0x021965e0u) + grp * 0x640 + idx * 0x14);
        }
        item[0] = *(const u32 *)(src + 0);
        item[1] = *(const u32 *)(src + 4);
        item[2] = *(const u32 *)(src + 8);
        item[3] = *(const u32 *)(src + 12);

        if ((*(u32 *)(self + 0xbc) & 8u) == 0u) {
            u8 *item_b = (u8 *)item;
            u8 key[4];
            const char *desc;
            key[0] = item_b[0];
            key[1] = item_b[1];
            key[2] = item_b[2];
            key[3] = item_b[3];
            desc = (const char *)FUN_0209e0b0(key);
            if (desc) {
                FUN_020c3788(*(void **)(self + 0xa0), desc, 0, 0x18, 2u);
                *(u32 *)(self + 0xbc) |= 8u;
            }
        }

        pos[0] = OV4_U32(0x0212d918u + 0x3cu);
        pos[1] = OV4_U32(0x0212d918u + 0x40u);
        FUN_0208b52c(FUN_02088c7c(), item, bag_idx, pos);
        return;
    }

    {
        int dirty = 0;
        s32 top = (st == 10)
            ? *(s32 *)(self + 0x48)
            : *(s32 *)(self + 0x4c + (*(s32 *)(self + 0x64)) * 4);
        s32 y_off = 0;
        s32 total;
        u32 icon_x = OV4_U32(0x0212d918u + 0x24u);
        u32 qty_x = OV4_U32(0x0212d918u + 0x2cu);
        int row;

        if ((*(u32 *)(self + 0xbc) & 4u) == 0u) {
            FUN_020c38f0(*(void **)(self + 0xa0), 0u);
        }

        total = (*(s32 *)(self + 0) == 10)
            ? *(s32 *)(self + 0x90)
            : (s32)*(s16 *)(self + 0x84 + (*(s32 *)(self + 0x64)) * 2);

        for (row = 0; row < 5; row++) {
            s32 entry_idx = row + top;
            if (entry_idx < total) {
                u8 *src;
                u32 item[4];
                u8 *item_b = (u8 *)item;
                s32 bag_idx;
                void *inv_item;
                s32 y_fx;
                u32 pos[2];
                u8 key[4];

                if (*(s32 *)(self + 0) == 10) {
                    src = OV4_PTR(0x02195f90u) + entry_idx * 0x14;
                } else {
                    s32 grp = *(s32 *)(self + 0x64);
                    src = OV4_PTR(0x021965d0u) + grp * 0x640 + entry_idx * 0x14;
                }
                item[0] = *(const u32 *)(src + 0);
                item[1] = *(const u32 *)(src + 4);
                item[2] = *(const u32 *)(src + 8);
                item[3] = *(const u32 *)(src + 12);
                bag_idx = *(s32 *)(src + 0x10);

                inv_item = FUN_020b00d0((u8 *)FUN_02086e3c() + 0x10, bag_idx);
                if (inv_item && FUN_0203a1fc(inv_item) != 0) {
                    u8 *src2;
                    if (*(s32 *)(self + 0) == 10) {
                        FUN_overlay_4__02125d94(self);
                        src2 = OV4_PTR(0x02195f90u) + entry_idx * 0x14;
                    } else {
                        s32 grp = *(s32 *)(self + 0x64);
                        FUN_overlay_4__02125b5c(self);
                        src2 = OV4_PTR(0x021965d0u) + grp * 0x640 + entry_idx * 0x14;
                    }
                    bag_idx = *(s32 *)(src2 + 0x10);
                    FUN_02039534(item, src2);
                    *(u32 *)(self + 0xbc) &= ~4u;
                    FUN_020c38f0(*(void **)(self + 0xa0), 0u);
                    dirty = 1;
                }

                if ((*(u32 *)(self + 0xbc) & 4u) == 0u) {
                    char name[28];
                    name[0] = '\0';
                    if (FUN_0209ca8c(name, item_b) == 1) {
                        FUN_020c3788(*(void **)(self + 0xa0), name, 0xf, y_off, 2u);
                    }
                }

                y_fx = (y_off + 0xfc) << 12;
                pos[0] = icon_x;
                pos[1] = (u32)y_fx;
                FUN_0208b52c(FUN_02088c7c(), item, bag_idx, pos);

                key[0] = item_b[0];
                key[1] = item_b[1];
                key[2] = item_b[2];
                key[3] = item_b[3];
                if (FUN_02084900(key) == 1) {
                    int h = FUN_02078038(FUN_02077f3c());
                    s32 qpos[2];
                    void *num;
                    u32 qty;

                    FUN_020c331c(0x30u, 0x86u << 12, (u32)y_fx, h);
                    qpos[0] = (s32)qty_x;
                    qpos[1] = y_fx;
                    num = FUN_02079114();
                    qty = FUN_020849d4(inv_item ? inv_item : (void *)item);
                    FUN_02079160(num, qpos, 2u, 2, (s32)qty, -1, -1, 8, 0);
                }
            }
            y_off += 0xd;
        }

        if (dirty == 0) {
            *(u32 *)(self + 0xbc) |= 4u;
        }
    }
}

/* 0x02126258: Draw action submenu command labels (State 7) */
void FUN_overlay_4__02126258(u8 *self) {
    const u16 *spr_src = (const u16 *)OV4_PTR(0x0212d95cu);
    const u32 *x_src = (const u32 *)OV4_PTR(0x0212d97cu);
    u16 spr_tbl[7];
    u32 x_tbl[7];
    u8 draw[16];
    int i;

    for (i = 0; i < 7; i++) {
        spr_tbl[i] = spr_src[i];
        x_tbl[i] = x_src[i];
    }

    FUN_02071d0c(draw);
    *(s32 *)(draw + 8) = 0xca << 12;
    *(s32 *)(draw + 12) = 0xfd << 12;

    for (i = 0; i < *(s32 *)(self + 0x78); i++) {
        if ((u32)i <= 2u) {
            u32 cmd = *(u32 *)(self + 0x6c + i * 4);
            if (cmd < 7u) {
                *(u16 *)(draw + 0) = spr_tbl[cmd];
                *(s32 *)(draw + 8) = (s32)x_tbl[cmd];
                FUN_020c32b4(draw, *(u32 *)(self + 0x94));
                *(s32 *)(draw + 12) += (3 << 14);
            }
        }
    }
}

/* 0x021262e4: Draw drop quantity prompt (State 9) */
void FUN_overlay_4__021262e4(u8 *self) {
    FUN_020c331c(0x10u, 0xc5u << 12, 0x3fu << 14, *(s32 *)(self + 0x94));
    FUN_020c331c(0x11u, 0x2bu << 14, 0x42u << 14, *(s32 *)(self + 0x94));
    FUN_0207920c(FUN_02079114(), 0x33 << 14, 0x00123000, 2, 2u, *(s32 *)(self + 0x80), 1);
    FUN_overlay_4__02126758(self);
}

/* 0x02126340: Draw item list scrollbar */
void FUN_overlay_4__02126340(u8 *self) {
    s32 st = *(s32 *)(self + 0);
    s32 top;
    s32 total;
    s32 max_top;
    s32 step;
    u8 draw[16];

    if (st == 5) {
        return;
    }

    if (st == 10) {
        top = *(s32 *)(self + 0x48);
        total = *(s32 *)(self + 0x90);
    } else {
        s32 grp = *(s32 *)(self + 0x64);
        top = *(s32 *)(self + 0x4c + grp * 4);
        total = (s32)*(s16 *)(self + 0x84 + grp * 2);
    }

    if (total <= 5) {
        return;
    }

    max_top = total - 5;
    step = (0xd << 14) / max_top;

    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 0x4eu;
    *(s32 *)(draw + 8) = 0x9e << 12;
    if (top >= max_top) {
        *(s32 *)(draw + 12) = 0x4b << 14;
    } else {
        *(s32 *)(draw + 12) = top * step + (0x3e << 14);
    }
    FUN_020c32b4(draw, (u32)FUN_02077fec(FUN_02077f3c()));

    *(u16 *)(draw + 0) = 0x14u;
    *(s32 *)(draw + 8) = 0x9e << 12;
    *(s32 *)(draw + 12) = 0x3e << 14;
    FUN_020c32b4(draw, *(u32 *)(self + 0x94));
}

/* 0x0212683c: Equip weapon / mag / armor */
void FUN_overlay_4__0212683c(u8 *self, u8 *item, s32 bag_idx) {
    void *player;
    u8 kind;
    (void)self;

    player = ARM9_PV(0x02108d04u);
    if (!player) {
        return;
    }

    kind = item[0];
    if (kind == 0u) {
        if (item[1] == 0x11u) {
            FUN_020ac7ec(player, bag_idx);
        } else {
            FUN_020ac684(player, bag_idx);
        }
    } else if (kind == 1u) {
        FUN_020ac768(player, bag_idx);
    }
}

/* 0x0212688c: Unequip weapon / mag / armor */
void FUN_overlay_4__0212688c(u8 *self, u8 *item) {
    void *player;
    u8 kind;
    (void)self;

    player = ARM9_PV(0x02108d04u);
    if (!player) {
        return;
    }

    kind = item[0];
    if (kind == 0u) {
        if (item[1] == 0x11u) {
            FUN_020ac854(player);
        } else {
            FUN_020ac6fc(player);
        }
    } else if (kind == 1u) {
        FUN_020ac7b8(player);
    }
}
