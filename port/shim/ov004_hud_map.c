/* Native macOS port implementations for ov004 HUD[10] (Full Area Map)
 * and ARM9 Area Map UI class (0x020a1b10..0x020a2954).
 */
typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

extern u8 g_arm9_mem[];
extern u8 g_ov004_mem[];

#define ARM9_PTR(addr)  (g_arm9_mem + ((u32)(addr) - 0x02000000u))
#define ARM9_S32(addr)  (*(s32 *)ARM9_PTR(addr))
#define ARM9_PV(addr)   (*(void **)ARM9_PTR(addr))
#define OV4_PTR(addr)   (g_ov004_mem + ((u32)(addr) - 0x0211e640u))
#define OV4_U32(addr)   (*(u32 *)OV4_PTR(addr))
#define OV4_PV(addr)    (*(void **)OV4_PTR(addr))

typedef struct {
    u16 id;
    u16 angle;
    u16 b;
    u16 pad;
    s32 x;
    s32 y;
} MapDesc;

/* ARM9 externs */
extern void *DAT_02108c64;
extern void *DAT_02108d04;

extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern void *FUN_020c1fc8(void);
extern s32   FUN_020c247c(void *, const void *, s32);
extern s32   FUN_020c2608(void *, s32);
extern void  FUN_020c2624(void *, void *);
extern void *FUN_020c2680(void *, s32);
extern void *FUN_020c2b50(void *);
extern void  FUN_020c2b68(void *);
extern void  FUN_020c2bfc(void *, const void *, s32, s32, s32);
extern void  FUN_020c2c4c(void *);
extern s32   FUN_020c2c80(void *);
extern void  FUN_020c2d94(s32, s32, s32);
extern s32   FUN_020c2e38(void);
extern void  FUN_020c324c(void *, s32);
extern void  FUN_020c3388(void *, void *);
extern void *FUN_020c3564(void *);
extern void  FUN_020c3578(void *);
extern void  FUN_020c35d4(void *, const void *);
extern void  FUN_020c3788(void *, const void *, s32, s32, s32);
extern void  FUN_020c38f0(void *, s32);
extern void  FUN_020c193c(s32, s32, s32, s32, s32);
extern void *FUN_02072af0(void);
extern s32   FUN_02072c20(void *, s32, s32);
extern s32   FUN_020bbf6c(u32);
extern s32   FUN_020bc220(const void *);
extern s32   FUN_020bc238(void);
extern s32   FUN_020bc294(const void *);
extern void  FUN_02071d0c(void *);
extern void  FUN_02090b44(void *);
extern void  FUN_0208971c(void *, const void *);
extern void *FUN_02077f3c(void);
extern s32   FUN_02077fec(void *);
extern s32   FUN_02078038(void *);
extern void *FUN_02079114(void);
extern void  FUN_02079160(void *, const void *, s32, s32, s32, s32, s32, s32, s32);
extern void *FUN_0208bce4(void);
extern void  FUN_0208bcf0(void);
extern void  FUN_0208bd14(void *);
extern void  FUN_0208bdb8(void);
extern void *FUN_02031a74(void);
extern void *FUN_02032310(void *, void *);
extern void *FUN_02032350(void *, void *);
extern u8   *FUN_02032ca0(void *, s32);
extern s32   FUN_02032f3c(void *, s32, s32);
extern void  FUN_0206d188(void *, s32, s32, s32, s32, s32);
extern s32   FUN_0206d1a8(const void *, const void *);
extern void *FUN_0208f068(void);
extern void *FUN_0208efa8(void *, s32, s32, s32);
extern u8   *FUN_020b77e4(void);
extern u8   *FUN_020b7798(void *, s32);
extern s32   FUN_02085438(void);
extern s32   FUN_0208546c(void);
extern u8   *FUN_0208555c(s32);
extern u8   *FUN_020856f4(s32);
extern s32   FUN_02085750(void *);
extern s32   FUN_020857fc(void *, s32);
extern void  FUN_020a1e20(u32 *, u32, u32, u32, u32);
extern void  FUN_020a1e2c(void *);
extern void  FUN_020a1f50(void *);
extern void  FUN_020a23b4(void *, void *, s32, s32);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32, void *, u32);

/* ov004 externs */
extern void *FUN_overlay_4__02129ed4(void);
extern void  FUN_overlay_4__02129b94(void *, s32, s32);
extern void  FUN_overlay_4__02129bb4(void *);
extern void  FUN_overlay_4__02129eb8(void *);
extern void  FUN_overlay_4__02120488(s32, s32, s32, s32);

/* Forward declarations */
void  FUN_020a27ac(u8 *self);
void  FUN_020a1c64(u8 *self);
void  FUN_020a208c(u8 *self);
void  FUN_020a2368(u8 *self);
void  FUN_020a24f8(void *unused, MapDesc *d, s32 res);

/* 0x020b7728: Compute initial map vertical scroll row for current room */
s32 FUN_020b7728(u8 *mgr) {
    u8 *room;
    if (*(s32 *)(mgr + 8) != 0) return -1;
    if (*(s32 *)(mgr + 4) != -1) return -1;
    *(s32 *)(mgr + 4) = 1;
    room = FUN_02032ca0(DAT_02108c64, *(s32 *)(mgr + 12));
    if (!room) return -1;
    while ((s32)(s8)room[47] + 1 >= *(s32 *)(mgr + 4) + 5) {
        *(s32 *)(mgr + 4) += 1;
    }
    return *(s32 *)(mgr + 4);
}

/* 0x020323a0: Look up stage/sector subtitle string */
void *FUN_020323a0(u8 *qm, s32 *stage_info) {
    s32 a = stage_info[0];
    u32 idx;
    s32 cmp[5];
    void *tm;
    if (a <= 0 || a >= 8) return (void *)0;
    FUN_0206d188(cmp, 7, 3, 4, 0, 2);
    if (FUN_0206d1a8(stage_info, cmp)) {
        idx = 28u;
    } else {
        idx = (u32)(((a - 1) << 2) + stage_info[1]);
    }
    if (idx >= 29u) return (void *)0;
    tm = FUN_0208f068();
    if (!tm) return (void *)0;
    return FUN_0208efa8(tm, *(s32 *)(qm + 72), 1, (s32)idx);
}

/* 0x020a1b10: Area Map UI constructor */
void *FUN_020a1b10(u8 *self) {
    u32 cfg[8];
    const u32 *src = (const u32 *)ARM9_PTR(0x020f4d08u);
    int i;
    *(s32 *)(self + 40) = -1;
    *(s32 *)(self + 44) = 0;
    *(s32 *)(self + 48) = 0;
    *(s32 *)(self + 52) = 0;
    *(s32 *)(self + 56) = -1;
    FUN_020c3564(self + 60);
    for (i = 0; i < 5; i++) {
        *(s32 *)(self + i * 8 + 0) = 0;
        *(s32 *)(self + i * 8 + 4) = 0;
    }
    for (i = 0; i < 8; i++) cfg[i] = src[i];
    FUN_020c35d4(self + 60, cfg);
    return self;
}

/* 0x020a1b64: Area Map UI destructor */
void *FUN_020a1b64(u8 *self) {
    FUN_020c38f0(self + 60, 0);
    FUN_020c2624(FUN_020c1fc8(), self + 40);
    FUN_020c3578(self + 60);
    return self;
}

/* 0x020a1b88: Area Map UI open / load sprite sheet & header text */
void FUN_020a1b88(u8 *self) {
    int i;
    s32 row;
    *(s32 *)(self + 56) = -1;
    for (i = 0; i < 5; i++) {
        *(s32 *)(self + i * 8 + 0) = 2 << 12;
        *(s32 *)(self + i * 8 + 4) = 0x00107000 + i * (18 << 12);
    }
    *(s32 *)(self + 40) = FUN_020c247c(FUN_020c1fc8(), ARM9_PTR(0x020fbe2cu), 2);
    row = FUN_020b7728(FUN_020b77e4());
    if (row != -1) {
        ARM9_S32(0x020fbde4u) = row;
    }
    FUN_020c38f0(self + 60, 0);
    FUN_020a27ac(self);
}

/* 0x020a1bf4: Area Map UI per-frame update & draw */
void FUN_020a1bf4(u8 *self) {
    s32 r;
    if (!FUN_020c2608(FUN_020c1fc8(), *(s32 *)(self + 40))) return;
    FUN_020a1c64(self);
    FUN_020a208c(self);
    FUN_020a1f50(self);
    FUN_020a2368(self);
    FUN_020a1e2c(self);
    for (r = ARM9_S32(0x020fbde4u); r < ARM9_S32(0x020fbde4u) + 5; r++) {
        s32 idx = r - ARM9_S32(0x020fbde4u);
        FUN_02079160(FUN_02079114(), self + idx * 8, 0, 2, r, -1, -1, 8, 0);
    }
}

/* 0x020a1c64: Area Map touch close [X] and vertical scroll arrows */
void FUN_020a1c64(u8 *self) {
    u32 rects[3][4];
    u16 ids[3];
    s32 pos[3][2];
    MapDesc d;
    int i;
    const u16 *id_src = (const u16 *)(ARM9_PTR(0x020f4ca4u) + 12);
    const s32 *pos_src = (const s32 *)ARM9_PTR(0x020f4cf0u);

    FUN_020a1e20(rects[0], 216u, 0u, 40u, 24u);
    FUN_020a1e20(rects[1], 8u, 32u, 144u, 32u);
    FUN_020a1e20(rects[2], 8u, 144u, 144u, 32u);
    ids[0] = id_src[0];
    ids[1] = id_src[1];
    ids[2] = id_src[2];
    for (i = 0; i < 3; i++) {
        pos[i][0] = pos_src[i * 2 + 0];
        pos[i][1] = pos_src[i * 2 + 1];
    }
    FUN_02071d0c(&d);
    d.id = 0x0255u;

    if (!FUN_020c2e38()) {
        if (FUN_020bc220(rects[0]) && *(s32 *)(self + 48) == 0) {
            *(s32 *)(self + 48) = 1;
            FUN_020c193c(0, 1, 0, 0, -1);
        }
    }
    if (*(s32 *)(self + 48) > 0 && *(s32 *)(self + 48) < 9) {
        d.id = ids[0];
        FUN_0208971c(&d.x, pos[0]);
        FUN_020c324c(&d, *(s32 *)(self + 40));
        *(s32 *)(self + 48) += 1;
        if (*(s32 *)(self + 48) > 3) {
            FUN_02072c20(FUN_02072af0(), 0, 1);
        }
    }
    for (i = 1; i < 3; i++) {
        if (FUN_020bc220(rects[i]) && *(s32 *)(self + 44) == 0) {
            *(s32 *)(self + 44) = 1;
        }
        if (FUN_020bc294(rects[i]) && *(s32 *)(self + 44) == 1) {
            d.id = ids[i];
            FUN_0208971c(&d.x, pos[i]);
        }
        if (FUN_020bc238()) {
            *(s32 *)(self + 44) = 0;
            *(s32 *)(self + 52) = 0;
        }
    }
    if (d.id != 0x0255u && d.id != 4u) {
        if (d.id == 5u && ARM9_S32(0x020fbde4u) <= 1) {
            d.id = 0x0255u;
        } else if (d.id == 6u && ARM9_S32(0x020fbde4u) >= 6) {
            d.id = 0x0255u;
        }
        FUN_020c324c(&d, *(s32 *)(self + 40));
        if (*(s32 *)(self + 52) == 0) {
            if (d.id == 5u && ARM9_S32(0x020fbde4u) > 1) {
                ARM9_S32(0x020fbde4u) -= 1;
                FUN_020c193c(0, 2, 0, 0, -1);
            } else if (d.id == 6u && ARM9_S32(0x020fbde4u) < 6) {
                ARM9_S32(0x020fbde4u) += 1;
                FUN_020c193c(0, 2, 0, 0, -1);
            }
        }
        *(s32 *)(self + 52) += 1;
        if (*(s32 *)(self + 52) > 5) {
            *(s32 *)(self + 52) = 0;
        }
    }
}

/* 0x020a208c: Area Map doors, locks, and teleporter/exit icons */
void FUN_020a208c(u8 *self) {
    s32 res_a, res_b, count, i, j, n, row;
    MapDesc d;
    (void)self;
    if (*(s32 *)(FUN_020b77e4() + 8) != 0) return;
    res_a = FUN_02077fec(FUN_02077f3c());
    res_b = FUN_02078038(FUN_02077f3c());
    count = (s32)(s8)FUN_020b77e4()[0];
    FUN_02071d0c(&d);

    for (i = 0; i < count; i++) {
        u8 *rec = FUN_020b7798(FUN_020b77e4(), i);
        u8 *room = FUN_02032ca0(DAT_02108c64, *(s32 *)rec);
        if (!room) continue;
        FUN_02090b44(&d);
        n = (s32)(s8)rec[16];
        for (j = 0; j < n; j++) {
            s8 kind = (s8)rec[12 + j];
            s32 door_state, res;
            if (kind == -1) continue;
            d.angle = *(u16 *)(rec + 4 + j * 2);
            if (d.angle == 0u) {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4cd8u));
                door_state = FUN_02032f3c(DAT_02108c64, *(s32 *)rec, 0);
            } else if (d.angle == 0x4000u) {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4ce0u));
                d.x += 17 << 12;
                door_state = FUN_02032f3c(DAT_02108c64, *(s32 *)rec, 1);
            } else if (d.angle == 0x8000u) {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4cd8u));
                d.x -= 1 << 12;
                d.y += 17 << 12;
                door_state = FUN_02032f3c(DAT_02108c64, *(s32 *)rec, 2);
            } else {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4ce0u));
                d.y -= 1 << 12;
                door_state = FUN_02032f3c(DAT_02108c64, *(s32 *)rec, 3);
            }
            if (kind == 2) {
                if (door_state == 0) d.id = 42u;
                else if (door_state == 1) d.id = 44u;
                else d.id = 43u;
            } else {
                d.id = (door_state == 0) ? 76u : 77u;
            }
            d.x += (s32)(s8)room[46] * (18 << 12);
            row = (s32)(s8)room[47] - (ARM9_S32(0x020fbde4u) - 1);
            if (row < 0 || row >= 5) continue;
            d.y += row * (18 << 12);
            res = (kind == 2) ? res_b : res_a;
            if (d.angle != 0u) {
                FUN_020c3388(&d, FUN_020c2680(FUN_020c1fc8(), res));
            } else {
                FUN_020c324c(&d, res);
            }
        }
        if ((rec[17] & 8u) || (rec[17] & 4u)) {
            u16 ang = *(u16 *)(rec + 18);
            d.angle = ang;
            if (ang == 0u) {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4cd8u));
                d.y += 2 << 12;
            } else if (ang == 0xc000u) {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4ce0u));
                d.x += (17 << 12) + (2 << 12) - (1 << 12);
                d.y -= 1 << 12;
            } else if (ang == 0x8000u) {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4cd8u));
                d.x -= 1 << 12;
                d.y += (17 << 12) - (2 << 12);
            } else {
                FUN_0208971c(&d.x, ARM9_PTR(0x020f4ce0u));
                d.x -= 1 << 12;
            }
            row = (s32)(s8)room[47] - (ARM9_S32(0x020fbde4u) - 1);
            if (row >= 0 && row < 5) {
                d.x += (s32)(s8)room[46] * (18 << 12);
                d.y += row * (18 << 12);
                d.id = (rec[17] & 8u) ? 95u : 96u;
                FUN_020c3388(&d, FUN_020c2680(FUN_020c1fc8(), res_a));
            }
        }
    }
}

/* 0x020a2368: Area Map party/marker icon dispatcher */
void FUN_020a2368(u8 *self) {
    MapDesc d;
    s32 res_a, res_b;
    FUN_02071d0c(&d);
    FUN_02090b44(&d);
    res_a = FUN_02077fec(FUN_02077f3c());
    res_b = FUN_02078038(FUN_02077f3c());
    if (*(s32 *)(FUN_020b77e4() + 8) != 0) {
        FUN_020a23b4(self, &d, res_a, res_b);
    } else {
        FUN_020a24f8(self, &d, res_a);
    }
}

/* 0x020a24f8: Area Map party member dots on regular field grid */
void FUN_020a24f8(void *unused, MapDesc *d, s32 res) {
    s32 drawn[4] = { 0, 0, 0, 0 };
    s32 local, i, j;
    const u16 *icon_tbl = (const u16 *)ARM9_PTR(0x020f4cb6u);
    const s8  *ofs_tbl  = (const s8  *)ARM9_PTR(0x020f4cbeu);
    (void)unused;
    if (!FUN_02085438()) return;
    local = FUN_0208546c();
    for (i = 0; i < 4; i++) {
        u8 *actor = FUN_0208555c(i);
        s32 pid;
        u8 *st;
        s32 room_idx, total, slot_idx;
        if (!actor) continue;
        pid = *(s32 *)(actor + 252);
        if (pid == local || drawn[pid]) continue;
        st = FUN_020856f4(pid);
        if (!st) continue;
        room_idx = (s32)(s8)st[2];
        total = FUN_02085750(st);
        slot_idx = 0;
        for (j = 0; j < 4; j++) {
            u8 *a2;
            u8 *room;
            s32 p2;
            u8 *st2;
            s32 row;
            if (!FUN_020857fc(st, j)) continue;
            if (j == local) {
                total -= 1;
                continue;
            }
            a2 = FUN_0208555c(j);
            if (!a2) continue;
            room = FUN_02032ca0(DAT_02108c64, room_idx);
            if (!room) continue;
            p2 = *(s32 *)(a2 + 252);
            if (drawn[p2]) continue;
            st2 = FUN_020856f4(p2);
            if (!st2 || (s8)st2[0] != 1) continue;
            d->id = icon_tbl[p2];
            FUN_0208971c(&d->x, ARM9_PTR(0x020f4ce8u));
            d->x += (s32)(s8)room[46] * (18 << 12) + (s32)ofs_tbl[slot_idx * 2] * (7 << 12);
            row = (s32)(s8)room[47] - (ARM9_S32(0x020fbde4u) - 1);
            if (row >= 0 && row < 5) {
                d->y += row * (18 << 12) + (s32)ofs_tbl[slot_idx * 2 + 1] * (7 << 12);
                FUN_020c324c(d, res);
            }
            drawn[p2] = 1;
            slot_idx++;
            if (slot_idx >= total) break;
        }
    }
}

/* 0x020a27ac: Area Map area title, sector subtitle, and coordinate text */
void FUN_020a27ac(u8 *self) {
    s32 info[5];
    u8 *st = (u8 *)DAT_02108c64;
    void *txt;
    u8 *room;
    int i;
    if (!st) return;
    for (i = 0; i < 5; i++) info[i] = *(s32 *)(st + 36 + i * 4);
    if (info[3] == 4) {
        txt = FUN_02032350(FUN_02031a74(), info);
        if (txt) FUN_020c3788(self + 60, txt, 0, 0, 2);
    } else {
        txt = FUN_02032310(FUN_02031a74(), info);
        if (txt) FUN_020c3788(self + 60, txt, 0, 0, 2);
    }
    if (info[0] == 8) {
        *(s32 *)(self + 56) = (s32)(s8)st[21];
    } else if (info[3] != 4) {
        txt = FUN_020323a0(FUN_02031a74(), info);
        if (txt) FUN_020c3788(self + 60, txt, 0, 12, 2);
    }
    room = FUN_02032ca0(st, (s32)(s8)st[22]);
    if (!room) return;
    {
        const void *const *col_strs = (const void *const *)ARM9_PTR(0x020fbde8u);
        const void *const *row_strs = (const void *const *)ARM9_PTR(0x020fbe04u);
        const void *const *base_tbl = (const void *const *)ARM9_PTR(0x020fbde4u);
        for (i = 0; i < 3; i++) {
            const void *s = (const void *)0;
            if (i == 0) {
                if (*(s32 *)(FUN_020b77e4() + 8) != 0) {
                    s = base_tbl[4]; /* offset +16 from 0x020fbde4 */
                } else {
                    s = col_strs[(s32)(s8)room[46]];
                }
            } else if (i == 1) {
                s = ARM9_PTR(0x020fbe48u);
            } else {
                if (*(s32 *)(FUN_020b77e4() + 8) != 0) {
                    s = base_tbl[10]; /* offset +40 from 0x020fbde4 */
                } else {
                    s = row_strs[(s32)(s8)room[47]];
                }
            }
            if (s) FUN_020c3788(self + 60, s, i * 12, 108, 2);
        }
    }
}

/* 0x020a290c / 0x020a2930 / 0x020a2954: Area Map singleton lifecycle */
void FUN_020a290c(void) {
    void *p = ARM9_PV(0x0211a65cu);
    if (p) {
        FUN_020a1b64((u8 *)p);
        FUN_020ba8ac(p);
        ARM9_PV(0x0211a65cu) = (void *)0;
    }
}

void FUN_020a2930(void) {
    if (!ARM9_PV(0x0211a65cu)) {
        void *p = FUN_020ba894(120u);
        if (p) p = FUN_020a1b10((u8 *)p);
        ARM9_PV(0x0211a65cu) = p;
    }
}

void *FUN_020a2954(void) {
    return ARM9_PV(0x0211a65cu);
}

/* =========================================================================
 * ov004 HUD[10]: Full Area Map Enter / Update / Exit
 *   Enter  = 0x02127d54
 *   Update = 0x02127dac
 *   Exit   = 0x02127e4c
 * ========================================================================= */
void FUN_overlay_4__02127d54(void) {
    u8 *st = OV4_PTR(0x02197ef8u);
    if (DAT_02108d04) {
        void (**vt)(void *) = *(void (***)(void *))DAT_02108d04;
        if (vt && vt[23]) vt[23](DAT_02108d04);
    }
    /* Clear Sub-BG1 tilemap so stale HUD[0] party/target text never bleeds onto map */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
    *(u32 *)(st + 0) = 0u;
    *(u32 *)(st + 8) = 0u;
    if (!*(void **)(st + 4)) {
        void *bg = FUN_020ba894(4u);
        if (bg) bg = FUN_020c2b50(bg);
        *(void **)(st + 4) = bg;
    }
    FUN_020c2c4c(*(void **)(st + 4));
    FUN_020c2bfc(*(void **)(st + 4), OV4_PTR(0x0212ea10u), 7, 3, 5);
}

void FUN_overlay_4__02127dac(void) {
    u8 *st = OV4_PTR(0x02197ef8u);
    if (*(u32 *)(st + 0) == 0u) {
        if (!FUN_020c2c80(*(void **)(st + 4))) return;
        *(u32 *)(st + 0) = 1u;
        FUN_020a2930();
        FUN_020a1b88((u8 *)FUN_020a2954());
        FUN_0208bcf0();
        FUN_overlay_4__02129b94(FUN_overlay_4__02129ed4(), 205, 109);
        FUN_020c2d94(2, 1, 0);
    }
    FUN_overlay_4__02129bb4(FUN_overlay_4__02129ed4());
    FUN_020a1bf4((u8 *)FUN_020a2954());
    FUN_overlay_4__02120488(205, 109, 26, 44);
    {
        void *p = FUN_0208bce4();
        if (p) FUN_0208bd14(p);
    }
    if (!FUN_020c2e38()) {
        if (FUN_020bbf6c(8u)) {
            FUN_02072c20(FUN_02072af0(), 0, 1);
            FUN_020c193c(0, 1, 0, 0, -1);
        }
    }
}

void FUN_overlay_4__02127e4c(void) {
    u8 *st = OV4_PTR(0x02197ef8u);
    void *bg;
    FUN_020a290c();
    FUN_0208bdb8();
    FUN_overlay_4__02129eb8(FUN_overlay_4__02129ed4());
    bg = *(void **)(st + 4);
    FUN_020c2c4c(bg);
    bg = *(void **)(st + 4);
    if (bg) {
        FUN_020c2b68(bg);
        FUN_020ba8ac(bg);
        *(void **)(st + 4) = (void *)0;
    }
}
