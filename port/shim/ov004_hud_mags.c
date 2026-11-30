/* Native port implementations for ov004 HUD[6] Mags (0x02121c5c..0x021231e4).
 * Implements only the 19 missing ov004 functions in range; existing src/ov004/
 * functions are declared extern and not redefined.
 */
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

typedef struct {
    u32 w[4];
} MagItem16;

typedef struct {
    u16 h[4];
    s32 xy[2];
} MagDrawCmd;

/* ARM9 externs (signatures verified against src/arm9/ and port/shim/) */
extern void *FUN_0200c938(void *, int);
extern void *FUN_02039534(void *, const void *);
extern int   FUN_0203a1a8(const void *, int);
extern int   FUN_0203a820(const void *, int);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32, void *, u32);
extern void  FUN_02071d0c(void *);
extern void *FUN_02072af0(void);
extern int   FUN_02072c20(void *, int, int);
extern void *FUN_02077930(void);
extern void *FUN_02077e34(void *, int, int, int);
extern void *FUN_02077f3c(void);
extern int   FUN_02078038(void *);
extern int   FUN_02084900(const void *);
extern void *FUN_02086e3c(void);
extern s32   FUN_02087138(void *);
extern void *FUN_02088c7c(void);
extern void  FUN_02088c88(void);
extern void  FUN_02088cac(void);
extern void  FUN_02088cd0(void *, void *);
extern void  FUN_02088dd8(void *, void *, u32, u32);
extern void  FUN_02088e10(void *, void *, int, int);
extern void  FUN_02088e58(void *, u32);
extern void  FUN_0208b4e8(void *);
extern int   FUN_0208badc(void *, void *, int);
extern int   FUN_0208bb6c(void *, void *);
extern void *FUN_0208bce4(void);
extern void  FUN_0208bcf0(void);
extern void  FUN_0208bd14(void *);
extern void  FUN_0208bdb8(void);
extern u32   FUN_02098d84(const void *);
extern int   FUN_020a810c(MagItem16);
extern int   FUN_020a816c(void *, MagItem16, int);
extern int   FUN_020a8298(void *, void *, int);
extern int   FUN_020a8b1c(void *);
extern void  FUN_020ac7ec(void *, int);
extern void  FUN_020ac854(void *);
extern void *FUN_020b00ac(void *, int);
extern int   FUN_020b0450(void *, int, int);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern int   FUN_020bbf6c(u32);
extern int   FUN_020bbf94(u32);
extern void  FUN_020c193c(int, int, int, int, int);
extern void *FUN_020c1fc8(void);
extern int   FUN_020c2438(void *, const void *, const void *, int);
extern void  FUN_020c2624(void *, void *);
extern void *FUN_020c2b50(void *);
extern void *FUN_020c2b68(void *);
extern void  FUN_020c2b84(void *, const void *, int, int, int);
extern void  FUN_020c2c4c(void *);
extern int   FUN_020c2c80(void *);
extern void  FUN_020c32b4(const void *, int);
extern void *FUN_020c3564(void *);
extern void  FUN_020c35ac(void *, int);
extern void  FUN_020c35d4(void *, const void *);

/* Existing src/ov004/ functions in HUD[6] Mags range */
extern void  FUN_overlay_4__02121f6c(void *);
extern void  FUN_overlay_4__02122010(void *);
extern void  FUN_overlay_4__02122038(void *);
extern void  FUN_overlay_4__0212205c(void *);
extern void *FUN_overlay_4__02122148(void *, const void *);
extern void  FUN_overlay_4__02122168(void *);
extern void  FUN_overlay_4__02122a64(void *, int);
extern void  FUN_overlay_4__02122aec(void *, int);
extern void  FUN_overlay_4__02122b48(void *, int, int, int);
extern void  FUN_overlay_4__02122c48(void *);
extern void  FUN_overlay_4__02122cf4(void *);
extern void  FUN_overlay_4__02122e50(void *, void *);
extern void  FUN_overlay_4__02122eec(void *);
extern void  FUN_overlay_4__02122f18(void *);
extern void  FUN_overlay_4__0212306c(void *);

/* Forward declarations for functions defined in this file */
void  FUN_overlay_4__02121c5c(void);
void  FUN_overlay_4__02121cbc(void);
void  FUN_overlay_4__02121d08(void);
void  FUN_overlay_4__02121d44(u8 *slot);
void *FUN_overlay_4__02121d68(u8 *self);
void *FUN_overlay_4__02121e54(u8 *self);
void  FUN_overlay_4__02121e7c(void);
void  FUN_overlay_4__02121ea0(void);
void  FUN_overlay_4__02121eb4(void);
void  FUN_overlay_4__02121ed8(u8 *self);
void  FUN_overlay_4__02121f34(u8 *self);
void  FUN_overlay_4__02121f84(u8 *self);
void  FUN_overlay_4__021221d0(u8 *self);
void  FUN_overlay_4__02122314(u8 *self);
void  FUN_overlay_4__02122558(u8 *self);
void  FUN_overlay_4__021227a0(u8 *self);
void  FUN_overlay_4__021227e4(u8 *self);
void  FUN_overlay_4__021228f8(u8 *self);
void  FUN_overlay_4__02123038(void *self);

/* 0x02121c5c: HUD[6] Mags Enter */
void FUN_overlay_4__02121c5c(void) {
    void *pl = ARM9_PV(0x02108d04u);
    if (pl) {
        *(u32 *)((u8 *)pl + 0x250) |= 1u;
    }
    OV4_U32(0x02192d5cu) = 0u;
    if (!OV4_PV(0x02192d60u)) {
        void *p = FUN_020ba894(4u);
        if (p) {
            p = FUN_020c2b50(p);
        }
        OV4_PV(0x02192d60u) = p;
    }
    if (OV4_PV(0x02192d60u)) {
        FUN_020c2c4c(OV4_PV(0x02192d60u));
        FUN_020c2b84(OV4_PV(0x02192d60u), OV4_PTR(0x0212e7ecu), 7, 3, 5);
    }
}

/* 0x02121cbc: HUD[6] Mags Exit */
void FUN_overlay_4__02121cbc(void) {
    void *bg;
    void *pl;

    FUN_overlay_4__02121eb4();
    FUN_0208bdb8();
    FUN_02088cac();

    bg = OV4_PV(0x02192d60u);
    if (bg) {
        FUN_020c2c4c(bg);
        FUN_020c2b68(bg);
        FUN_020ba8ac(bg);
        OV4_PV(0x02192d60u) = (void *)0;
    }
    /* Clear Sub-BG1 text tilemap so old submenu text never bleeds back to Start Menu */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);

    pl = ARM9_PV(0x02108d04u);
    if (pl) {
        void (**vt)(void *) = *(void (***)(void *))pl;
        if (vt && vt[23]) {
            vt[23](pl);
        }
    }
}

/* 0x02121d08: HUD[6] Mags Update */
void FUN_overlay_4__02121d08(void) {
    void *p;
    if (OV4_U32(0x02192d5cu) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02192d60u))) {
            return;
        }
        OV4_U32(0x02192d5cu) = 1u;
        FUN_overlay_4__02121e7c();
        FUN_0208bcf0();
        FUN_02088c88();
    }
    FUN_overlay_4__02121ea0();
    p = FUN_0208bce4();
    if (p) {
        FUN_0208bd14(p);
    }
}

/* 0x02121d44: Initialize 24-byte Mag/Feed slot record */
void FUN_overlay_4__02121d44(u8 *slot) {
    int i;
    slot[0] = 0xffu;
    slot[1] = 0xffu;
    slot[2] = 0xffu;
    slot[3] = 0xffu;
    for (i = 0; i < 3; i++) {
        *(u32 *)(slot + 4 + i * 4) = 0u;
    }
    *(s32 *)(slot + 0x10) = -1;
    *(s32 *)(slot + 0x14) = 0;
}

/* 0x02121d68: Mags menu controller constructor (size 0x7c) */
void *FUN_overlay_4__02121d68(u8 *self) {
    int tab, j;

    *(s32 *)(self + 0x18) = 0;
    *(s32 *)(self + 0x1c) = 0;
    *(s32 *)(self + 0x20) = 0;
    FUN_0200c938(self + 0x24, 0x10);
    FUN_0200c938(self + 0x34, 0x10);
    FUN_0200c938(self + 0x44, 0x10);
    *(s32 *)(self + 0x54) = 0;
    *(s32 *)(self + 0x58) = 0;
    *(s32 *)(self + 0x5c) = 0;
    *(s32 *)(self + 0x60) = 0;
    *(s32 *)(self + 0x64) = 0;
    *(s32 *)(self + 0x68) = 2;
    *(void **)(self + 0x6c) = (void *)0;
    *(s32 *)(self + 0x70) = 0;
    *(s32 *)(self + 0x74) = -1;
    *(s32 *)(self + 0x78) = 0;

    *(s32 *)(self + 0x74) = FUN_020c2438(
        FUN_020c1fc8(), OV4_PTR(0x0212e804u), OV4_PTR(0x0212e81cu), 2);

    FUN_overlay_4__02121d44(self);

    for (tab = 0; tab < 4; tab++) {
        u8 *tab_base = OV4_PTR(0x021934e8u) + tab * 0x780;
        for (j = 0; j < 80; j++) {
            FUN_overlay_4__02121d44(tab_base + j * 0x18);
        }
        *(s32 *)(self + 0x34 + tab * 4) = 0;
        *(s32 *)(self + 0x44 + tab * 4) = 0;
        *(s32 *)(self + 0x24 + tab * 4) = 0;
    }

    for (j = 0; j < 80; j++) {
        FUN_overlay_4__02121d44(OV4_PTR(0x02192d68u) + j * 0x18);
    }

    if (!*(void **)(self + 0x6c)) {
        void *win = FUN_020ba894(0x3cu);
        if (win) {
            win = FUN_020c3564(win);
        }
        *(void **)(self + 0x6c) = win;
    }

    FUN_overlay_4__02121f34(self);
    FUN_020c193c(0, 4, 0, 0, -1);
    return self;
}

/* 0x02121e54: Mags menu controller destructor */
void *FUN_overlay_4__02121e54(u8 *self) {
    void *win = *(void **)(self + 0x6c);
    if (win) {
        void (**vt)(void *) = *(void (***)(void *))win;
        if (vt && vt[1]) {
            vt[1](win);
        }
        *(void **)(self + 0x6c) = (void *)0;
    }
    FUN_020c2624(FUN_020c1fc8(), self + 0x74);
    return self;
}

/* 0x02121e7c: Create Mags menu controller singleton */
void FUN_overlay_4__02121e7c(void) {
    if (!OV4_PV(0x02192d64u)) {
        void *p = FUN_020ba894(0x7cu);
        if (p) {
            p = FUN_overlay_4__02121d68((u8 *)p);
        }
        OV4_PV(0x02192d64u) = p;
    }
}

/* 0x02121ea0: Update Mags menu controller singleton */
void FUN_overlay_4__02121ea0(void) {
    void *p = OV4_PV(0x02192d64u);
    if (p) {
        FUN_overlay_4__02121ed8((u8 *)p);
    }
}

/* 0x02121eb4: Destroy Mags menu controller singleton */
void FUN_overlay_4__02121eb4(void) {
    void *p = OV4_PV(0x02192d64u);
    if (p) {
        FUN_overlay_4__02121e54((u8 *)p);
        FUN_020ba8ac(p);
        OV4_PV(0x02192d64u) = (void *)0;
    }
}

/* 0x02121ed8: Main per-frame update for Mags menu controller */
void FUN_overlay_4__02121ed8(u8 *self) {
    if (FUN_020bbf6c(8u) && *(s32 *)(self + 0x18) > 0 && *(s32 *)(self + 0x78) == 0) {
        *(s32 *)(self + 0x78) = 1;
        FUN_020c193c(0, 4, 0, 0, -1);
        FUN_02077e34(FUN_02077930(), 0, 0, 0);
        FUN_02072c20(FUN_02072af0(), 0, 1);
    }
    FUN_overlay_4__02121f84(self);
    FUN_overlay_4__02123038(self);
}

/* 0x02121f34: Configure Mags menu text window */
void FUN_overlay_4__02121f34(u8 *self) {
    void *win = *(void **)(self + 0x6c);
    if (win) {
        u32 cfg[8];
        const u32 *src = (const u32 *)OV4_PTR(0x0212d7a8u);
        int i;
        FUN_020c35ac(win, 1);
        for (i = 0; i < 8; i++) {
            cfg[i] = src[i];
        }
        FUN_020c35d4(*(void **)(self + 0x6c), cfg);
        FUN_overlay_4__02121f6c(self);
    }
}

/* 0x02121f84: State machine dispatch and item detail preview update */
void FUN_overlay_4__02121f84(u8 *self) {
    s32 st;
    switch (*(s32 *)(self + 0x18)) {
    case 0: FUN_overlay_4__02122010(self); break;
    case 1: FUN_overlay_4__02122038(self); break;
    case 2: FUN_overlay_4__0212205c(self); break;
    case 3: FUN_overlay_4__02122168(self); break;
    case 4: FUN_overlay_4__021221d0(self); break;
    case 5: FUN_overlay_4__02122314(self); break;
    case 6: FUN_overlay_4__02122558(self); break;
    case 7: FUN_overlay_4__021227a0(self); break;
    case 8: FUN_overlay_4__021227e4(self); break;
    default: break;
    }

    st = *(s32 *)(self + 0x18);
    if (st == 4) {
        return;
    }
    if (st == 8) {
        s32 tab = *(s32 *)(self + 0x5c);
        s32 idx = *(s32 *)(self + 0x34 + tab * 4);
        u8 *entry = OV4_PTR(0x021934e8u) + tab * 0x780 + idx * 0x18;
        FUN_02088dd8(FUN_02088c7c(), entry, 0u, 0xffffffffu);
    } else {
        FUN_02088dd8(FUN_02088c7c(), self, 0u, 0xffffffffu);
    }

    if (*(s32 *)(self + 0x18) == 5) {
        FUN_02088e58(FUN_02088c7c(), 2u);
    }
    FUN_02088cd0(FUN_02088c7c(), (void *)0);
}

/* 0x021221d0: State 4 — Mag action submenu (Feed / Equip-Unequip) */
void FUN_overlay_4__021221d0(u8 *self) {
    if (FUN_020bbf6c(0x80u) || FUN_020bbf6c(0x40u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x60) = (*(s32 *)(self + 0x60) == 0) ? 1 : 0;
    }

    FUN_overlay_4__02122c48(self);
    FUN_overlay_4__02122aec(self, 0);
    FUN_overlay_4__02122eec(self);
    FUN_overlay_4__02122f18(self);

    if (FUN_020bbf6c(1u) && *(s32 *)(self + 0x78) == 0) {
        if (*(s32 *)(self + 0x60) == 0) {
            if (FUN_020a8b1c(self) == 1) {
                int i;
                FUN_020c193c(0, 0, 0, 0, -1);
                FUN_overlay_4__02121f6c(self);
                *(s32 *)(self + 0x5c) = 0;
                for (i = 0; i < 4; i++) {
                    *(s32 *)(self + 0x44 + i * 4) = 0;
                    *(s32 *)(self + 0x34 + i * 4) = 0;
                }
                *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
                *(s32 *)(self + 0x18) = 5;
            } else {
                FUN_020c193c(0, 5, 0, 0, -1);
            }
        } else {
            void *pl;
            FUN_020c193c(0, 0, 0, 0, -1);
            pl = ARM9_PV(0x02108d04u);
            if (pl) {
                if (*(s32 *)(self + 0x14) == 1) {
                    FUN_020ac854(pl);
                } else {
                    FUN_020ac7ec(pl, *(s32 *)(self + 0x10));
                }
            }
            FUN_overlay_4__0212306c(self);
            *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
            *(s32 *)(self + 0x18) = 2;
            FUN_02088e10(FUN_02088c7c(), self, 0, -1);
        }
    }

    if (FUN_020bbf6c(2u)) {
        FUN_overlay_4__02121f6c(self);
        *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
        *(s32 *)(self + 0x18) = 2;
        FUN_020c193c(0, 1, 0, 0, -1);
        FUN_02088e10(FUN_02088c7c(), self, 0, -1);
    }
}

/* 0x02122314: State 5 — Gather and Shell-sort feedable items into 4 tabs */
void FUN_overlay_4__02122314(u8 *self) {
    if (FUN_02087138(FUN_02086e3c()) != 0) {
        int i, cat;
        for (i = 0; i < 4; i++) {
            *(s32 *)(self + 0x24 + i * 4) = 0;
        }

        for (i = 0; i < 80; i++) {
            MagItem16 item;
            const u32 *src = (const u32 *)FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, i);
            u8 key[4];
            s32 sum;
            int k;

            item.w[0] = src[0];
            item.w[1] = src[1];
            item.w[2] = src[2];
            item.w[3] = src[3];

            sum = 0;
            for (k = 0; k < 3; k++) {
                sum += (s32)item.w[1 + k];
            }

            key[0] = ((const u8 *)&item)[0];
            key[1] = ((const u8 *)&item)[1];
            key[2] = ((const u8 *)&item)[2];
            key[3] = ((const u8 *)&item)[3];
            if (FUN_02098d84(key) == 0xffffffffu && sum == 0) {
                continue;
            }

            key[0] = ((const u8 *)&item)[0];
            key[1] = ((const u8 *)&item)[1];
            key[2] = ((const u8 *)&item)[2];
            key[3] = ((const u8 *)&item)[3];
            if (FUN_0208badc(FUN_02088c7c(), key, i) == 1) {
                s32 tab = FUN_0208bb6c(FUN_02088c7c(), &item);
                s32 cnt = *(s32 *)(self + 0x24 + tab * 4);
                u8 *tab_base = OV4_PTR(0x021934e8u) + tab * 0x780;
                u8 *dst = tab_base + cnt * 0x18;

                FUN_02039534(dst, &item);
                *(s32 *)(dst + 0x10) = i;
                *(s32 *)(dst + 0x14) = 0;
                *(s32 *)(self + 0x24 + tab * 4) = cnt + 1;
            }
        }

        for (cat = 0; cat < 4; cat++) {
            s32 count = *(s32 *)(self + 0x24 + cat * 4);
            s32 gap = 1;
            u8 *tab_base = OV4_PTR(0x021934e8u) + cat * 0x780;

            while (gap < count / 3) {
                gap = gap * 3 + 1;
            }

            while (gap > 0) {
                s32 k;
                for (k = gap; k < count; k++) {
                    s32 j;
                    for (j = k - gap; j >= 0; j -= gap) {
                        u8 *a = tab_base + j * 0x18;
                        u8 *b = tab_base + (j + gap) * 0x18;
                        u8 ka[4], kb[4];
                        u32 left, right;

                        ka[0] = a[0]; ka[1] = a[1]; ka[2] = a[2]; ka[3] = a[3];
                        kb[0] = b[0]; kb[1] = b[1]; kb[2] = b[2]; kb[3] = b[3];

                        if (FUN_0203a820(ka, 0) && FUN_0203a1a8(ka, 0x11)) {
                            ka[0] = 3u;
                        }
                        if (FUN_0203a820(kb, 0) && FUN_0203a1a8(kb, 0x11)) {
                            kb[0] = 3u;
                        }

                        left = FUN_02098d84(ka);
                        right = FUN_02098d84(kb);
                        if (left > right || (left == right && *(s32 *)(a + 0x10) > *(s32 *)(b + 0x10))) {
                            u32 saved[6];
                            int w;
                            for (w = 0; w < 6; w++) {
                                saved[w] = ((const u32 *)a)[w];
                            }
                            FUN_overlay_4__02122148(a, b);
                            FUN_overlay_4__02122148(b, saved);
                        } else {
                            break;
                        }
                    }
                }
                gap /= 3;
            }
        }
    }

    FUN_overlay_4__02122a64(self, 4);
    FUN_overlay_4__02121f6c(self);
    *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
    *(s32 *)(self + 0x18) = 6;
}

/* 0x02122558: State 6 — Feed item selection and feeding execution */
void FUN_overlay_4__02122558(u8 *self) {
    s32 tab;

    FUN_overlay_4__02122cf4(self);
    FUN_overlay_4__021228f8(self);

    tab = *(s32 *)(self + 0x5c);
    FUN_overlay_4__02122b48(
        self, *(s32 *)(self + 0x34 + tab * 4), *(s32 *)(self + 0x44 + tab * 4), 4);

    if (FUN_020bbf6c(0x800u)) {
        tab = *(s32 *)(self + 0x5c);
        if (*(s32 *)(self + 0x24 + tab * 4) > 0) {
            FUN_overlay_4__02121f6c(self);
            FUN_0208b4e8(FUN_02088c7c());
            *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
            *(s32 *)(self + 0x18) = 8;
            FUN_020c193c(0, 0, 0, 0, -1);
        } else {
            FUN_020c193c(0, 5, 0, 0, -1);
        }
    }

    if (FUN_020bbf6c(1u) && *(s32 *)(self + 0x78) == 0) {
        tab = *(s32 *)(self + 0x5c);
        if (*(s32 *)(self + 0x24 + tab * 4) <= 0) {
            FUN_020c193c(0, 5, 0, 0, -1);
        } else {
            s32 cur = *(s32 *)(self + 0x34 + tab * 4);
            u8 *entry = OV4_PTR(0x021934e8u) + tab * 0x780 + cur * 0x18;
            if (*(s32 *)(entry + 0x14) == 1) {
                FUN_020c193c(0, 5, 0, 0, -1);
            } else {
                MagItem16 item;
                int fed;

                item.w[0] = ((const u32 *)entry)[0];
                item.w[1] = ((const u32 *)entry)[1];
                item.w[2] = ((const u32 *)entry)[2];
                item.w[3] = ((const u32 *)entry)[3];

                if (FUN_020a810c(item) == 1) {
                    fed = FUN_020a816c(self, item, *(s32 *)(self + 0x10));
                } else {
                    fed = FUN_020a8298(self, &item, *(s32 *)(self + 0x10));
                }

                if (fed == 1) {
                    if (FUN_02087138(FUN_02086e3c()) != 0) {
                        u8 *inv_items = *(u8 **)((u8 *)FUN_02086e3c() + 0x14);
                        u8 *ent;
                        u8 key[4];
                        s32 slot;

                        tab = *(s32 *)(self + 0x5c);
                        cur = *(s32 *)(self + 0x34 + tab * 4);
                        ent = OV4_PTR(0x021934e8u) + tab * 0x780 + cur * 0x18;
                        key[0] = ent[0];
                        key[1] = ent[1];
                        key[2] = ent[2];
                        key[3] = ent[3];
                        slot = *(s32 *)(ent + 0x10);

                        if (FUN_02084900(key) != 0) {
                            FUN_020b0450((u8 *)FUN_02086e3c() + 0x10, slot, 1);
                        } else {
                            FUN_020b0450((u8 *)FUN_02086e3c() + 0x10, slot, -1);
                        }

                        if (inv_items) {
                            FUN_02039534(inv_items + (*(s32 *)(self + 0x10)) * 16, self);
                        }

                        if (FUN_020a8b1c(self) == 0) {
                            *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
                            *(s32 *)(self + 0x18) = 3;
                        } else {
                            *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
                            *(s32 *)(self + 0x18) = 5;
                        }
                    }
                } else {
                    FUN_020c193c(0, 5, 0, 0, -1);
                }
            }
        }
    }

    if (FUN_020bbf6c(2u)) {
        int i;
        FUN_overlay_4__02121f6c(self);
        *(s32 *)(self + 0x5c) = 0;
        for (i = 0; i < 4; i++) {
            *(s32 *)(self + 0x44 + i * 4) = 0;
            *(s32 *)(self + 0x34 + i * 4) = 0;
        }
        *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
        *(s32 *)(self + 0x18) = 3;
        FUN_020c193c(0, 1, 0, 0, -1);
    }
}

/* 0x021227a0: State 7 — Inspect Mag description */
void FUN_overlay_4__021227a0(u8 *self) {
    s32 idx = *(s32 *)(self + 0x54);
    FUN_overlay_4__02122e50(self, OV4_PTR(0x02192d68u) + idx * 0x18);
    FUN_overlay_4__02122eec(self);

    if (FUN_020bbf6c(0x800u) || FUN_020bbf6c(2u)) {
        FUN_overlay_4__02121f6c(self);
        *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
        *(s32 *)(self + 0x18) = 2;
    }
}

/* 0x021227e4: State 8 — Inspect feed item description */
void FUN_overlay_4__021227e4(u8 *self) {
    s32 tab = *(s32 *)(self + 0x5c);
    s32 idx = *(s32 *)(self + 0x34 + tab * 4);
    FUN_overlay_4__02122e50(self, OV4_PTR(0x021934e8u) + tab * 0x780 + idx * 0x18);
    FUN_overlay_4__02122a64(self, 4);

    if (FUN_020bbf6c(0x800u) || FUN_020bbf6c(2u)) {
        FUN_overlay_4__02121f6c(self);
        *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
        *(s32 *)(self + 0x18) = 6;
        FUN_02088e58(FUN_02088c7c(), 2u);
    }
}

/* 0x021228f8: Feed list category tab and cursor navigation */
void FUN_overlay_4__021228f8(u8 *self) {
    s32 tab, old_scroll, cur, delta;

    if (FUN_020bbf94(0x10u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x64) = 3;
        *(s32 *)(self + 0x68) = 0;
        FUN_overlay_4__02121f6c(self);
        *(s32 *)(self + 0x5c) += 1;
        if (*(s32 *)(self + 0x5c) >= 4) {
            *(s32 *)(self + 0x5c) = 0;
        }
    } else if (FUN_020bbf94(0x20u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x64) = 3;
        *(s32 *)(self + 0x68) = 1;
        FUN_overlay_4__02121f6c(self);
        *(s32 *)(self + 0x5c) -= 1;
        if (*(s32 *)(self + 0x5c) < 0) {
            *(s32 *)(self + 0x5c) = 3;
        }
    }

    tab = *(s32 *)(self + 0x5c);
    if (*(s32 *)(self + 0x24 + tab * 4) > 0) {
        if (FUN_020bbf94(0x80u)) {
            FUN_020c193c(0, 2, 0, 0, -1);
            tab = *(s32 *)(self + 0x5c);
            *(s32 *)(self + 0x34 + tab * 4) += 1;
            if (*(s32 *)(self + 0x34 + tab * 4) >= *(s32 *)(self + 0x24 + tab * 4)) {
                *(s32 *)(self + 0x34 + tab * 4) = 0;
            }
        } else if (FUN_020bbf94(0x40u)) {
            FUN_020c193c(0, 2, 0, 0, -1);
            tab = *(s32 *)(self + 0x5c);
            *(s32 *)(self + 0x34 + tab * 4) -= 1;
            if (*(s32 *)(self + 0x34 + tab * 4) < 0) {
                *(s32 *)(self + 0x34 + tab * 4) = *(s32 *)(self + 0x24 + tab * 4) - 1;
            }
        }
    }

    tab = *(s32 *)(self + 0x5c);
    if (*(s32 *)(self + 0x34 + tab * 4) >= *(s32 *)(self + 0x24 + tab * 4)) {
        *(s32 *)(self + 0x34 + tab * 4) = *(s32 *)(self + 0x24 + tab * 4) - 1;
    }
    if (*(s32 *)(self + 0x34 + tab * 4) < 0) {
        *(s32 *)(self + 0x34 + tab * 4) = 0;
    }

    old_scroll = *(s32 *)(self + 0x44 + tab * 4);
    cur = *(s32 *)(self + 0x34 + tab * 4);
    delta = cur - old_scroll;
    if (delta >= 5) {
        *(s32 *)(self + 0x44 + tab * 4) = cur - 4;
    }
    if (delta < 0) {
        *(s32 *)(self + 0x44 + tab * 4) = cur;
    }
    if (*(s32 *)(self + 0x44 + tab * 4) < 0) {
        *(s32 *)(self + 0x44 + tab * 4) = 4;
    }
    if (old_scroll != *(s32 *)(self + 0x44 + tab * 4)) {
        *(s32 *)(self + 0x70) = 0;
    }
}

/* 0x02123038: Draw Mags menu header sprite */
void FUN_overlay_4__02123038(void *self) {
    MagDrawCmd d;
    (void)self;
    FUN_02071d0c(&d);
    d.h[0] = 0x27u;
    d.xy[0] = 0x49000;
    d.xy[1] = 0x16b000;
    FUN_020c32b4(&d, FUN_02078038(FUN_02077f3c()));
}
