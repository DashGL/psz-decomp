/* HUD[3]: Action Palette Menu (ov004: 0x02126950..0x02127568) */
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

/* ARM9 external prototypes (signatures verified against src/arm9/ and port/shim/) */
extern u8   *FUN_0200c938(void *, int);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32, void *, u32);
extern void  FUN_02071d0c(void *);
extern void *FUN_02072af0(void);
extern int   FUN_02072c20(void *, int, int);
extern void *FUN_02077930(void);
extern void  FUN_02077cd8(void *, int, int, int);
extern u32   FUN_02077d98(void *);
extern void *FUN_02077e34(void *, int, int, int);
extern void *FUN_02077f3c(void);
extern int   FUN_02077fec(void *);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern s32   FUN_02087138(void *);
extern void  FUN_0208971c(void *, const void *);
extern void *FUN_0208bce4(void);
extern void  FUN_0208bcf0(void);
extern void  FUN_0208bd14(void *);
extern void  FUN_0208bdb8(void);
extern void *FUN_0208efa8(void *, int, int, int);
extern void *FUN_0208f068(void);
extern u32   FUN_020afdf4(u32);
extern u32   FUN_020afe00(u32);
extern int   FUN_020b7030(void *, int);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern int   FUN_020bbf6c(u32);
extern int   FUN_020bbf94(u32);
extern void  FUN_020c193c(int, int, int, int, int);
extern void *FUN_020c1fc8(void);
extern int   FUN_020c247c(void *, const void *, int);
extern int   FUN_020c2608(void *, int);
extern void  FUN_020c2624(void *, void *);
extern void *FUN_020c2b50(void *);
extern void *FUN_020c2b68(void *);
extern void  FUN_020c2bfc(void *, const void *, int, int, int);
extern void  FUN_020c2c4c(void *);
extern int   FUN_020c2c80(void *);
extern int   FUN_020c2d94(int, int, int);
extern int   FUN_020c2e38(void);
extern void  FUN_020c32b4(const void *, int);
extern void *FUN_020c3564(void *);
extern void  FUN_020c35ac(void *, int);
extern void  FUN_020c35d4(void *, const void *);
extern void  FUN_020c3788(void *, const void *, int, int, int);
extern void  FUN_020c38f0(void *, int);

/* Forward declarations (ov004 HUD[3] Palette) */
void *FUN_overlay_4__02126950(u8 *self);
void *FUN_overlay_4__021269d4(void);
void  FUN_overlay_4__021269fc(u8 *self);
void  FUN_overlay_4__02126b30(u8 *self);
void  FUN_overlay_4__02126b98(u8 *self);
void  FUN_overlay_4__02126bd4(u8 *self);
void  FUN_overlay_4__02126e00(u8 *self);
void  FUN_overlay_4__02126e70(u8 *self);
void  FUN_overlay_4__02126f9c(u8 *self);
void  FUN_overlay_4__02127060(u8 *self);
void  FUN_overlay_4__02127118(u8 *self, s32 *col_ptr, s32 cols, s32 count);
void  FUN_overlay_4__0212713c(u8 *self);
void  FUN_overlay_4__02127154(u8 *self, s32 count, s32 cols, s32 rows, s32 visible_rows);
void  FUN_overlay_4__02127284(u8 *self);
void  FUN_overlay_4__021272dc(u8 *self);
s32   FUN_overlay_4__021273d4(u8 *self, s32 action_id);
s32   FUN_overlay_4__0212740c(u8 *self, s32 action_id);
void  FUN_overlay_4__0212747c(void);
void  FUN_overlay_4__021274dc(void);
void  FUN_overlay_4__0212751c(void);

/* 0x02126950: Palette UI constructor (size 0x8c) */
void *FUN_overlay_4__02126950(u8 *self) {
    int i;
    *(void **)(self + 0x00) = (void *)0;
    *(s32 *)(self + 0x04) = 0;
    *(s32 *)(self + 0x08) = -1;
    FUN_0200c938(self + 0x0c, 0x0c);
    *(s32 *)(self + 0x18) = 0;
    *(s32 *)(self + 0x1c) = -1;
    *(s32 *)(self + 0x20) = 0;
    *(s32 *)(self + 0x24) = 0;
    *(s32 *)(self + 0x28) = 0;
    *(s32 *)(self + 0x2c) = 0;
    *(s32 *)(self + 0x30) = 0;
    *(s32 *)(self + 0x34) = 0;
    *(s32 *)(self + 0x38) = 0;
    *(s32 *)(self + 0x3c) = 0;
    *(s32 *)(self + 0x40) = 0;
    FUN_0200c938(self + 0x44, 0x18);
    FUN_0200c938(self + 0x5c, 0x18);
    *(s32 *)(self + 0x74) = 0;
    *(s32 *)(self + 0x78) = 0;
    *(s32 *)(self + 0x7c) = 0;
    *(void **)(self + 0x80) = (void *)0;
    *(s32 *)(self + 0x84) = -1;
    *(s32 *)(self + 0x88) = 0;
    for (i = 0; i < 3; i++) {
        *(s32 *)(self + 0x0c + i * 4) = -1;
    }
    FUN_020c193c(0, 4, 0, 0, -1);
    return self;
}

/* 0x021269d4: Palette UI singleton getter */
void *FUN_overlay_4__021269d4(void) {
    if (!OV4_PV(0x02197ed0u)) {
        void *p = FUN_020ba894(0x8cu);
        if (p) p = FUN_overlay_4__02126950((u8 *)p);
        OV4_PV(0x02197ed0u) = p;
    }
    return OV4_PV(0x02197ed0u);
}

/* 0x021269fc: Palette UI open / load sprite packs & current palette */
void FUN_overlay_4__021269fc(u8 *self) {
    u8 *slot;
    s8 race;
    int group, sub, dst_idx;

    *(s32 *)(self + 0x0c) = FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212e8f8u), 2);
    *(s32 *)(self + 0x10) = FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212e914u), 2);
    *(s32 *)(self + 0x14) = FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212e930u), 2);
    *(s32 *)(self + 0x04) = 0;
    *(void **)(self + 0x00) = (void *)0;

    if (!FUN_02087138(FUN_02086e3c())) return;

    slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    race = (s8)slot[0x20];
    if (race == 0 || race == 1) {
        s8 cls = (s8)slot[0x22];
        if (cls == 0) {
            *(s32 *)(self + 0x04) = 0x17;
            *(void **)(self + 0x00) = OV4_PTR(0x0212db4cu);
        } else if (cls == 1) {
            *(s32 *)(self + 0x04) = 0x17;
            *(void **)(self + 0x00) = OV4_PTR(0x0212dc04u);
        } else if (cls == 2) {
            *(s32 *)(self + 0x04) = 0x1b;
            *(void **)(self + 0x00) = OV4_PTR(0x0212dcbcu);
        }
    } else if (race == 2) {
        *(s32 *)(self + 0x04) = 0x13;
        *(void **)(self + 0x00) = OV4_PTR(0x0212dab4u);
    }

    dst_idx = 0;
    for (group = 0; group < 2; group++) {
        u8 *grp_base = slot + group * 0x18;
        for (sub = 2; sub >= 0; sub--) {
            s32 val = *(s32 *)(grp_base + sub * 8 + 0x0cfc);
            s32 count = *(s32 *)(self + 0x04);
            s32 i;
            *(s32 *)(self + 0x44 + dst_idx * 4) = val;
            for (i = 0; i < count; i++) {
                const s32 *tbl = (const s32 *)(*(void **)self);
                if (*(s32 *)(self + 0x44 + dst_idx * 4) == tbl[i * 2]) {
                    *(s32 *)(self + 0x5c + dst_idx * 4) = i;
                    break;
                }
            }
            dst_idx++;
        }
    }

    *(s32 *)(self + 0x18) = 0;
    *(s32 *)(self + 0x1c) = -1;
    *(s32 *)(self + 0x28) = 0;
    *(s32 *)(self + 0x30) = 0;
    *(s32 *)(self + 0x2c) = 0;
    *(s32 *)(self + 0x24) = 0;
    *(s32 *)(self + 0x20) = 0;
    *(s32 *)(self + 0x3c) = 0;
    *(s32 *)(self + 0x38) = 0;
    *(s32 *)(self + 0x34) = 0;
    *(s32 *)(self + 0x40) = 0;
    *(s32 *)(self + 0x08) = -1;
    *(s32 *)(self + 0x74) = 0;
    *(s32 *)(self + 0x78) = 0;
    FUN_overlay_4__02127284(self);
}

/* 0x02126b30: Palette UI close / destroy */
void FUN_overlay_4__02126b30(u8 *self) {
    int i;
    void *tb = *(void **)(self + 0x80);
    if (tb) {
        void (**vt)(void *) = *(void (***)(void *))tb;
        if (vt && vt[1]) vt[1](tb);
        *(void **)(self + 0x80) = (void *)0;
    }
    for (i = 0; i < 3; i++) {
        if (*(s32 *)(self + 0x0c + i * 4) != -1) {
            FUN_020c2624(FUN_020c1fc8(), (s32 *)(self + 0x0c + i * 4));
            *(s32 *)(self + 0x0c + i * 4) = -1;
        }
    }
    if (OV4_PV(0x02197ed0u)) {
        FUN_020ba8ac(OV4_PV(0x02197ed0u));
    }
    OV4_PV(0x02197ed0u) = (void *)0;
}

/* 0x02126b98: Palette UI per-frame update */
void FUN_overlay_4__02126b98(u8 *self) {
    FUN_overlay_4__02126bd4(self);
    if (*(s32 *)(self + 0x08) > -1) {
        FUN_overlay_4__02126e00(self);
        FUN_overlay_4__02126e70(self);
        FUN_overlay_4__021272dc(self);
        FUN_overlay_4__02127060(self);
        FUN_overlay_4__02126f9c(self);
    }
}

/* 0x02126bd4: Palette UI state machine */
void FUN_overlay_4__02126bd4(u8 *self) {
    if (FUN_020bbf6c(8u) && *(s32 *)(self + 0x08) != 5) {
        FUN_020c193c(0, 4, 0, 0, -1);
        *(s32 *)(self + 0x7c) = 0;
        *(s32 *)(self + 0x08) = 5;
    }

    switch (*(s32 *)(self + 0x08)) {
    case -1: {
        void *mgr = FUN_020c1fc8();
        if (mgr &&
            FUN_020c2608(mgr, *(s32 *)(self + 0x0c)) &&
            FUN_020c2608(mgr, *(s32 *)(self + 0x10)) &&
            FUN_020c2608(mgr, *(s32 *)(self + 0x14))) {
            FUN_020c2d94(2, 1, 0);
            *(s32 *)(self + 0x08) = 0;
        }
        break;
    }
    case 0:
        if (!FUN_020c2e38()) {
            *(s32 *)(self + 0x08) = 1;
        }
        break;
    case 1:
        if (FUN_020bbf6c(1u)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            *(s32 *)(self + 0x08) = 2;
        }
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0, 1, 0, 0, -1);
            *(s32 *)(self + 0x7c) = 1;
            *(s32 *)(self + 0x08) = 5;
        }
        break;
    case 2:
        *(s32 *)(self + 0x08) = 3;
        break;
    case 3:
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0, 1, 0, 0, -1);
            *(s32 *)(self + 0x08) = 4;
            break;
        }
        if (!FUN_020bbf6c(1u)) {
            break;
        }
        {
            const s32 *tbl = (const s32 *)(*(void **)self);
            s32 cur = *(s32 *)(self + 0x18);
            if (tbl[cur * 2 + 1] == 1) {
                s32 tech = FUN_overlay_4__0212740c(self, tbl[cur * 2]);
                u8 *pl = (u8 *)ARM9_PV(0x02108d04u);
                if (!pl || FUN_020b7030(pl + 0x20, tech) <= 0) {
                    FUN_020c193c(0, 5, 0, 0, -1);
                    *(s32 *)(self + 0x08) = 4;
                    break;
                }
            }
            FUN_020c193c(0, 0, 0, 0, -1);
            {
                s32 act = ((const s32 *)(*(void **)self))[*(s32 *)(self + 0x18) * 2];
                if (act == -1 || act == 0x2a) {
                    *(s32 *)(self + 0x44 + *(s32 *)(self + 0x1c) * 4) = -1;
                } else if (act == 0x2b) {
                    int i;
                    for (i = 0; i < 6; i++) {
                        *(s32 *)(self + 0x44 + i * 4) = -1;
                    }
                } else {
                    int i;
                    for (i = 0; i < 6; i++) {
                        if (*(s32 *)(self + 0x44 + i * 4) == act) {
                            *(s32 *)(self + 0x44 + i * 4) = -1;
                            break;
                        }
                    }
                    {
                        s32 sel = *(s32 *)(self + 0x1c);
                        s32 cur2 = *(s32 *)(self + 0x18);
                        *(s32 *)(self + 0x44 + sel * 4) = ((const s32 *)(*(void **)self))[cur2 * 2];
                        *(s32 *)(self + 0x5c + sel * 4) = cur2;
                    }
                }
                *(s32 *)(self + 0x08) = 4;
            }
        }
        break;
    case 4:
        *(s32 *)(self + 0x08) = 1;
        break;
    case 5: {
        int idx = 0;
        int group, sub;
        for (group = 0; group < 2; group++) {
            for (sub = 2; sub >= 0; sub--) {
                FUN_02077cd8(FUN_02077930(), *(s32 *)(self + 0x44 + idx * 4), group, sub);
                idx++;
            }
        }
        if (*(s32 *)(self + 0x7c) == 0) {
            FUN_02077e34(FUN_02077930(), 0, 0, 0);
        }
        FUN_02072c20(FUN_02072af0(), *(s32 *)(self + 0x7c), 1);
        *(s32 *)(self + 0x08) = 6;
        break;
    }
    default:
        break;
    }
}

/* 0x02126e00: Draw 6 equipped action palette icons */
void FUN_overlay_4__02126e00(u8 *self) {
    u8 draw[16];
    const u8 *pos_tbl;
    int i;

    if (!*(void **)self) return;

    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 0u;
    pos_tbl = OV4_PTR(0x0212da44u);

    for (i = 0; i < 6; i++) {
        s32 act = *(s32 *)(self + 0x44 + i * 4);
        if (act != -1 && act != 0x2a && act != 0x2b) {
            s32 tidx = *(s32 *)(self + 0x5c + i * 4);
            u32 id = ((const u32 *)(*(void **)self))[tidx * 2];
            u32 bank;
            *(u16 *)(draw + 0) = (u16)FUN_020afe00(id);
            FUN_0208971c(draw + 8, pos_tbl + i * 8);
            bank = FUN_020afdf4(id);
            FUN_020c32b4(draw, *(s32 *)(self + 0x0c + bank * 4));
        }
    }
}

/* 0x02126e70: Draw action list icons (2x4 visible window) and scrollbar */
void FUN_overlay_4__02126e70(u8 *self) {
    u8 draw[16];
    s32 scroll_row;
    s32 total;
    s32 idx;
    s32 end_idx;
    s32 slot_i;
    s32 max_scroll;
    s32 step;

    if (!*(void **)self) return;

    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 0u;

    scroll_row = *(s32 *)(self + 0x34);
    total = *(s32 *)(self + 0x04);
    idx = scroll_row << 2;
    end_idx = idx + 8;
    if (end_idx > total) end_idx = total;

    for (slot_i = 0; idx < end_idx; idx++, slot_i++) {
        int can_draw = 1;
        u8 *pl = (u8 *)ARM9_PV(0x02108d04u);
        if (pl) {
            const s32 *ent = ((const s32 *)(*(void **)self)) + idx * 2;
            if (ent[1] == 1) {
                s32 tech = FUN_overlay_4__0212740c(self, ent[0]);
                can_draw = (FUN_020b7030(pl + 0x20, tech) > 0) ? 1 : 0;
            }
        }
        FUN_0208971c(draw + 8, OV4_PTR(0x0212da74u) + slot_i * 8);
        if (can_draw) {
            u32 id = ((const u32 *)(*(void **)self))[idx * 2];
            u32 bank;
            *(u16 *)(draw + 0) = (u16)FUN_020afe00(id);
            bank = FUN_020afdf4(id);
            FUN_020c32b4(draw, *(s32 *)(self + 0x0c + bank * 4));
        }
        if (slot_i >= 4) {
            *(u16 *)(draw + 0) = 0u;
            *(s32 *)(draw + 8) -= (1 << 14);
            *(s32 *)(draw + 12) -= (1 << 14);
            FUN_020c32b4(draw, *(s32 *)(self + 0x14));
        }
    }

    total = *(s32 *)(self + 0x04);
    max_scroll = (total / 4) - 1;
    step = (max_scroll != 0) ? ((0x27 << 12) / max_scroll) : 0;
    if (total > 2) {
        s32 base_xy = 0x3e << 14;
        *(u16 *)(draw + 0) = 0x4eu;
        *(s32 *)(draw + 8) = base_xy;
        if (max_scroll == scroll_row) {
            *(s32 *)(draw + 12) = 0x0011f000;
        } else {
            *(s32 *)(draw + 12) = scroll_row * step + base_xy;
        }
    }
    FUN_020c32b4(draw, FUN_02077fec(FUN_02077f3c()));
}

/* 0x02126f9c: Draw selection cursor(s) */
void FUN_overlay_4__02126f9c(u8 *self) {
    u8 draw[16];
    s32 sel_slot;

    FUN_02071d0c(draw);
    sel_slot = *(s32 *)(self + 0x1c);
    if (sel_slot == -1) {
        s32 cur = *(s32 *)(self + 0x18);
        if (cur >= 0 && cur < 6) {
            *(u16 *)(draw + 0) = 1u;
            *(s32 *)(draw + 8)  = *(const s32 *)(OV4_PTR(0x0212da44u) + cur * 8) - (1 << 14);
            *(s32 *)(draw + 12) = *(const s32 *)(OV4_PTR(0x0212da48u) + cur * 8) - (1 << 14);
            FUN_020c32b4(draw, *(s32 *)(self + 0x14));
        }
    } else {
        s32 rel;
        if (sel_slot >= 0 && sel_slot < 6) {
            *(u16 *)(draw + 0) = 2u;
            *(s32 *)(draw + 8)  = *(const s32 *)(OV4_PTR(0x0212da44u) + sel_slot * 8) - (2 << 13);
            *(s32 *)(draw + 12) = *(const s32 *)(OV4_PTR(0x0212da48u) + sel_slot * 8) - (2 << 13);
            FUN_020c32b4(draw, *(s32 *)(self + 0x14));
        }
        *(u16 *)(draw + 0) = 1u;
        rel = *(s32 *)(self + 0x18) - (*(s32 *)(self + 0x40) << 2);
        if (rel >= 0 && rel < 8) {
            *(s32 *)(draw + 8)  = *(const s32 *)(OV4_PTR(0x0212da74u) + rel * 8) - (1 << 14);
            *(s32 *)(draw + 12) = *(const s32 *)(OV4_PTR(0x0212da78u) + rel * 8) - (1 << 14);
            FUN_020c32b4(draw, *(s32 *)(self + 0x14));
        }
    }
}

/* 0x02127060: Cursor input & state transition bookkeeping */
void FUN_overlay_4__02127060(u8 *self) {
    switch (*(s32 *)(self + 0x08)) {
    case -1:
        *(s32 *)(self + 0x1c) = -1;
        *(s32 *)(self + 0x18) = 0;
        *(s32 *)(self + 0x38) = 0;
        *(s32 *)(self + 0x3c) = 0;
        *(s32 *)(self + 0x40) = 0;
        break;
    case 0:
        break;
    case 1:
        FUN_overlay_4__02127154(self, 6, 3, 2, 2);
        *(s32 *)(self + 0x40) = 0;
        break;
    case 2:
        *(s32 *)(self + 0x1c) = *(s32 *)(self + 0x18);
        *(s32 *)(self + 0x20) = *(s32 *)(self + 0x38);
        *(s32 *)(self + 0x24) = *(s32 *)(self + 0x3c);
        *(s32 *)(self + 0x18) = *(s32 *)(self + 0x28);
        *(s32 *)(self + 0x38) = *(s32 *)(self + 0x2c);
        *(s32 *)(self + 0x3c) = *(s32 *)(self + 0x30);
        *(s32 *)(self + 0x40) = *(s32 *)(self + 0x34);
        break;
    case 3: {
        s32 total = *(s32 *)(self + 0x04);
        s32 rows = total / 4;
        if (total % 4 != 0) rows++;
        FUN_overlay_4__02127154(self, total, 4, rows, 2);
        *(s32 *)(self + 0x34) = *(s32 *)(self + 0x40);
        break;
    }
    case 4:
        *(s32 *)(self + 0x2c) = *(s32 *)(self + 0x38);
        *(s32 *)(self + 0x30) = *(s32 *)(self + 0x3c);
        *(s32 *)(self + 0x34) = *(s32 *)(self + 0x40);
        *(s32 *)(self + 0x28) = *(s32 *)(self + 0x18);
        *(s32 *)(self + 0x18) = *(s32 *)(self + 0x1c);
        *(s32 *)(self + 0x38) = *(s32 *)(self + 0x20);
        *(s32 *)(self + 0x3c) = *(s32 *)(self + 0x24);
        *(s32 *)(self + 0x40) = 0;
        *(s32 *)(self + 0x1c) = -1;
        break;
    default:
        break;
    }
}

/* 0x02127118: Recursively decrement column until row*cols + col < count */
void FUN_overlay_4__02127118(u8 *self, s32 *col_ptr, s32 cols, s32 count) {
    s32 row = *(s32 *)(self + 0x38);
    s32 col = *col_ptr;
    if (col + row * cols >= count) {
        *col_ptr = col - 1;
        *(s32 *)(self + 0x88) = 1;
        FUN_overlay_4__02127118(self, col_ptr, cols, count);
    }
}

/* 0x0212713c: Restore clamped column before vertical move */
void FUN_overlay_4__0212713c(u8 *self) {
    if (*(s32 *)(self + 0x88) == 1) {
        *(s32 *)(self + 0x3c) += 1;
        *(s32 *)(self + 0x88) = 0;
    }
}

/* 0x02127154: 2D grid D-pad navigation & scroll window update */
void FUN_overlay_4__02127154(u8 *self, s32 count, s32 cols, s32 rows, s32 visible_rows) {
    s32 idx;

    if (FUN_020bbf94(0x20u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x3c) -= 1;
        if (*(s32 *)(self + 0x3c) < 0) {
            *(s32 *)(self + 0x3c) = cols - 1;
            FUN_overlay_4__02127118(self, (s32 *)(self + 0x3c), cols, count);
        }
    } else if (FUN_020bbf94(0x10u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x3c) += 1;
        if (*(s32 *)(self + 0x3c) >= cols) {
            *(s32 *)(self + 0x3c) = 0;
        }
    }

    if (FUN_020bbf94(0x40u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        FUN_overlay_4__0212713c(self);
        *(s32 *)(self + 0x38) -= 1;
        if (*(s32 *)(self + 0x38) < 0) {
            *(s32 *)(self + 0x38) = rows - 1;
        }
        FUN_overlay_4__02127118(self, (s32 *)(self + 0x3c), cols, count);
    } else if (FUN_020bbf94(0x80u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        FUN_overlay_4__0212713c(self);
        *(s32 *)(self + 0x38) += 1;
        if (*(s32 *)(self + 0x38) >= rows) {
            *(s32 *)(self + 0x38) = 0;
        }
        FUN_overlay_4__02127118(self, (s32 *)(self + 0x3c), cols, count);
    }

    idx = *(s32 *)(self + 0x3c) + *(s32 *)(self + 0x38) * cols;
    *(s32 *)(self + 0x18) = idx;
    if (idx >= count) {
        *(s32 *)(self + 0x3c) = 0;
        *(s32 *)(self + 0x18) = *(s32 *)(self + 0x38) * cols;
    }

    if (*(s32 *)(self + 0x38) >= *(s32 *)(self + 0x40) + visible_rows) {
        *(s32 *)(self + 0x40) = *(s32 *)(self + 0x38) - 1;
    }
    if (*(s32 *)(self + 0x38) < *(s32 *)(self + 0x40)) {
        *(s32 *)(self + 0x40) = *(s32 *)(self + 0x38);
    }
    if (*(s32 *)(self + 0x40) < 0) {
        *(s32 *)(self + 0x40) = visible_rows - 1;
    }
}

/* 0x02127284: Create & initialize description text box */
void FUN_overlay_4__02127284(u8 *self) {
    void *tb = FUN_020ba894(0x3cu);
    if (tb) tb = FUN_020c3564(tb);
    *(void **)(self + 0x80) = tb;
    if (tb) {
        u32 cfg[8];
        const u32 *src = (const u32 *)OV4_PTR(0x0212da24u);
        int i;
        FUN_020c35ac(tb, 1);
        for (i = 0; i < 8; i++) cfg[i] = src[i];
        FUN_020c35d4(*(void **)(self + 0x80), cfg);
        FUN_020c38f0(*(void **)(self + 0x80), 0);
    }
}

/* 0x021272dc: Update action description text */
void FUN_overlay_4__021272dc(u8 *self) {
    s32 state = *(s32 *)(self + 0x08);
    s32 act = -1;
    s32 cur = 0;
    void *tm;
    s32 lang;
    s32 txt_id;
    int known;
    u8 *pl;

    if (state == 1) {
        cur = *(s32 *)(self + 0x18);
        act = *(s32 *)(self + 0x44 + cur * 4);
    } else if (state == 3) {
        cur = *(s32 *)(self + 0x18);
        act = ((const s32 *)(*(void **)self))[cur * 2];
    }

    tm = FUN_0208f068();
    lang = (s32)FUN_02077d98(FUN_02077930());
    if (!tm) return;

    txt_id = FUN_overlay_4__021273d4(self, act);
    if (act == *(s32 *)(self + 0x84)) return;

    *(s32 *)(self + 0x84) = act;
    FUN_020c38f0(*(void **)(self + 0x80), 0);

    known = 0;
    pl = (u8 *)ARM9_PV(0x02108d04u);
    if (pl) {
        if (*(s32 *)(self + 0x08) == 3) {
            const s32 *ent = ((const s32 *)(*(void **)self)) + cur * 2;
            if (ent[1] == 1) {
                s32 tech = FUN_overlay_4__0212740c(self, act);
                if (FUN_020b7030(pl + 0x20, tech) > 0) {
                    known = 1;
                }
            } else {
                known = 1;
            }
        } else {
            known = 1;
        }
    }

    if (act != -1) {
        void *txt = (known == 1)
            ? FUN_0208efa8(tm, lang, 1, txt_id)
            : FUN_0208efa8(tm, lang, 3, 1);
        FUN_020c3788(*(void **)(self + 0x80), txt, 0, 0, 2);
    }
}

/* 0x021273d4: Map action ID -> description text ID */
s32 FUN_overlay_4__021273d4(u8 *self, s32 action_id) {
    const s32 *tbl = (const s32 *)OV4_PTR(0x0212dd94u);
    int i;
    (void)self;
    for (i = 0; i < 31; i++) {
        if (action_id == tbl[i * 2]) {
            return tbl[i * 2 + 1];
        }
    }
    return 0;
}

/* 0x0212740c: Map technique action ID -> technique index (0..10), or -1 */
s32 FUN_overlay_4__0212740c(u8 *self, s32 action_id) {
    (void)self;
    switch (action_id) {
    case 5:  return 0;
    case 7:  return 1;
    case 9:  return 2;
    case 11: return 3;
    case 13: return 4;
    case 15: return 5;
    case 17: return 6;
    case 19: return 7;
    case 21: return 8;
    case 23: return 9;
    case 25: return 10;
    default: return -1;
    }
}

/* 0x0212747c: HUD[3] Palette Enter */
void FUN_overlay_4__0212747c(void) {
    u8 *pl = (u8 *)ARM9_PV(0x02108d04u);
    if (pl) {
        *(u32 *)(pl + 0x250) |= 1u;
    }
    if (!OV4_PV(0x02197ed4u)) {
        void *p = FUN_020ba894(4u);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02197ed4u) = p;
    }
    FUN_020c2c4c(OV4_PV(0x02197ed4u));
    FUN_020c2bfc(OV4_PV(0x02197ed4u), OV4_PTR(0x0212e950u), 7, 3, 5);
    OV4_U32(0x02197ed8u) = 0u;
}

/* 0x021274dc: HUD[3] Palette Update */
void FUN_overlay_4__021274dc(void) {
    if (OV4_U32(0x02197ed8u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197ed4u))) return;
        OV4_U32(0x02197ed8u) = 1u;
        FUN_0208bcf0();
        FUN_overlay_4__021269fc((u8 *)FUN_overlay_4__021269d4());
    }
    {
        void *p = FUN_0208bce4();
        if (p) FUN_0208bd14(p);
    }
    FUN_overlay_4__02126b98((u8 *)FUN_overlay_4__021269d4());
}

/* 0x0212751c: HUD[3] Palette Exit */
void FUN_overlay_4__0212751c(void) {
    FUN_0208bdb8();
    FUN_overlay_4__02126b30((u8 *)FUN_overlay_4__021269d4());
    if (OV4_PV(0x02197ed4u)) {
        void *bg = OV4_PV(0x02197ed4u);
        FUN_020c2c4c(bg);
        FUN_020c2b68(bg);
        FUN_020ba8ac(bg);
        OV4_PV(0x02197ed4u) = (void *)0;
    }
    /* Clear Sub-BG1 text tilemap so old submenu text tiles never bleed back to Start Menu */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
    {
        void *pl = ARM9_PV(0x02108d04u);
        if (pl) {
            void (**vt)(void *) = *(void (***)(void *))pl;
            if (vt && vt[23]) vt[23](pl);
        }
    }
}
