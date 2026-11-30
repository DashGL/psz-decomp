/* Native port implementations for ov004 HUD[5]: Equip (0x021231e4..0x02124ad4).
 *
 * Implements only the 12 missing functions in the range; existing banked
 * src/ov004/ functions are declared extern and not redefined.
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

/* ARM9 external callees (signatures verified against src/arm9/ and port/shim/) */
extern void  FUN_0203d010(void *);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern void *FUN_020c2b50(void *);
extern void *FUN_020c2b68(void *);
extern void  FUN_020c2c4c(void *);
extern void  FUN_020c2bfc(void *, const void *, u32, u32, u32);
extern int   FUN_020c2c80(void *);
extern int   FUN_020c2d94(int, int, int);
extern void  FUN_0208bcf0(void);
extern void *FUN_0208bce4(void);
extern void  FUN_0208bd14(void *);
extern void  FUN_0208bdb8(void);
extern void *FUN_020c1fc8(void);
extern s32   FUN_020c247c(void *, const void *, u32);
extern void  FUN_020c2624(void *, void *);
extern void  FUN_02088c88(void);
extern void  FUN_02088cac(void);
extern void *FUN_02088c7c(void);
extern void  FUN_02088dd8(void *, void *, u32, u32);
extern void *FUN_0203955c(void *);
extern void *FUN_02039534(void *, const void *);
extern void *FUN_020c3564(void *);
extern void  FUN_020c35ac(void *, int);
extern void  FUN_020c35d4(void *, const void *);
extern void  FUN_020c38f0(void *, u32);
extern int   FUN_020bbf6c(u32);
extern int   FUN_0203a1fc(void *);
extern void  FUN_020c193c(u32, u32, int, u32, int);
extern void *FUN_02072af0(void);
extern int   FUN_02072c20(void *, int, int);
extern void *FUN_02086e3c(void);
extern s32   FUN_020b077c(void *);
extern s32   FUN_020b07f4(void *);
extern s32   FUN_020b086c(void *);
extern s32   FUN_020b08e4(void *, u32);
extern void *FUN_020b00ac(void *, int);
extern u32   FUN_02098d84(void *);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32, void *, u32);

/* Existing banked src/ov004/ functions in HUD[5] Equip */
extern void  FUN_overlay_4__0212331c(void *);
extern void *FUN_overlay_4__0212335c(void *);
extern void  FUN_overlay_4__02123568(void *);
extern void  FUN_overlay_4__02124188(void *, s32 *, s32);
extern void  FUN_overlay_4__0212427c(void *, s32 *);
extern void  FUN_overlay_4__0212452c(void *);
extern int   FUN_overlay_4__02124a2c(void *, int);
extern void  FUN_overlay_4__02124a64(void *);
extern s32   FUN_overlay_4__02124a98(void *, int);

/* Forward declarations for functions defined in this file */
void  FUN_overlay_4__02123254(u32 a, u32 b, u32 c, u32 d);
void *FUN_overlay_4__0212340c(void);
void  FUN_overlay_4__02123434(u8 *self);
void  FUN_overlay_4__0212348c(u8 *self);
void  FUN_overlay_4__021234e4(u8 *self);
void *FUN_overlay_4__02123e78(void *dst, const void *src);

/* ============================================================================
 * 0x021231e4: HUD[5] Equip Enter
 * ============================================================================ */
void FUN_overlay_4__021231e4(void) {
    void *pl = ARM9_PV(0x02108d04u);
    if (pl) {
        *(u32 *)((u8 *)pl + 0x250) |= 1u;
        FUN_0203d010(pl);
    }
    FUN_overlay_4__02123254(0u, 0u, 3u, 5u);
    if (!OV4_PV(0x021952e8u)) {
        void *p = FUN_020ba894(4u);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x021952e8u) = p;
    }
    if (OV4_PV(0x021952e8u)) {
        FUN_020c2c4c(OV4_PV(0x021952e8u));
        FUN_020c2bfc(OV4_PV(0x021952e8u), OV4_PTR(0x0212e830u), 7u, 3u, 5u);
    }
    OV4_U32(0x021952ecu) = 0u;
}

/* ============================================================================
 * 0x02123254: Sub-BG3 Control Register Helper (REG_DB_BG3CNT = 0x0400100e)
 * ============================================================================ */
void FUN_overlay_4__02123254(u32 a, u32 b, u32 c, u32 d) {
    volatile u16 *reg = (volatile u16 *)0x0400100eu;
    u16 cur = (u16)(*reg & 0x43u);
    *reg = (u16)(cur | (a << 14) | (b << 7) | (c << 8) | (d << 2));
}

/* ============================================================================
 * 0x02123278: HUD[5] Equip Update
 * ============================================================================ */
void FUN_overlay_4__02123278(void) {
    if (OV4_U32(0x021952ecu) == 0u) {
        if (FUN_020c2c80(OV4_PV(0x021952e8u)) != 0) {
            FUN_0208bcf0();
            FUN_overlay_4__02123434((u8 *)FUN_overlay_4__0212340c());
            FUN_020c2d94(2, 1, 0);
            OV4_U32(0x021952ecu) = 1u;
        }
        return;
    }
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
    FUN_overlay_4__02123568(FUN_overlay_4__0212340c());
}

/* ============================================================================
 * 0x021232c4: HUD[5] Equip Exit
 * ============================================================================ */
void FUN_overlay_4__021232c4(void) {
    FUN_overlay_4__021234e4((u8 *)FUN_overlay_4__0212340c());
    FUN_0208bdb8();
    {
        void *bg = OV4_PV(0x021952e8u);
        if (bg) {
            FUN_020c2c4c(bg);
            FUN_020c2b68(bg);
            FUN_020ba8ac(bg);
            OV4_PV(0x021952e8u) = (void *)0;
        }
    }
    /* Clear Sub-BG1 text tilemap so text never bleeds back to Start Menu */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
    FUN_overlay_4__02123254(0u, 1u, 16u, 5u);
    {
        void *pl = ARM9_PV(0x02108d04u);
        if (pl) {
            void (**vt)(void *) = *(void (***)(void *))pl;
            if (vt && vt[23]) vt[23](pl);
        }
    }
}

/* ============================================================================
 * 0x0212340c: Equip Menu Singleton Getter / Allocator (0x021952f0)
 * ============================================================================ */
void *FUN_overlay_4__0212340c(void) {
    if (!OV4_PV(0x021952f0u)) {
        void *p = FUN_020ba894(0xfcu);
        if (p) p = FUN_overlay_4__0212335c(p);
        OV4_PV(0x021952f0u) = p;
    }
    return OV4_PV(0x021952f0u);
}

/* ============================================================================
 * 0x02123434: Equip Menu Init
 * ============================================================================ */
void FUN_overlay_4__02123434(u8 *self) {
    int i;
    *(s32 *)(self + 0x00) = FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212e8b0u), 2u);
    FUN_02088c88();
    FUN_overlay_4__0212348c(self);
    FUN_0203955c(OV4_PTR(0x021952f4u));
    OV4_S32(0x0212e848u) = -1;
    for (i = 0; i < 80; i++) {
        FUN_overlay_4__0212331c(OV4_PTR(0x02195304u) + i * 0x28);
    }
    *(s32 *)(self + 0xd0) = 0;
}

/* ============================================================================
 * 0x0212348c: Equip TextBox Init (self + 0xc8)
 * ============================================================================ */
void FUN_overlay_4__0212348c(u8 *self) {
    void *p = FUN_020ba894(0x3cu);
    if (p) p = FUN_020c3564(p);
    *(void **)(self + 0xc8) = p;
    if (p) {
        u32 cfg[8];
        const u32 *src = (const u32 *)OV4_PTR(0x0212d888u);
        int i;
        FUN_020c35ac(p, 1);
        for (i = 0; i < 8; i++) cfg[i] = src[i];
        FUN_020c35d4(p, cfg);
        FUN_020c38f0(p, 0u);
    }
}

/* ============================================================================
 * 0x021234e4: Equip Menu Teardown / Cleanup
 * ============================================================================ */
void FUN_overlay_4__021234e4(u8 *self) {
    FUN_02088cac();
    FUN_020c2624(FUN_020c1fc8(), self);
    {
        void *tb = *(void **)(self + 0xc8);
        if (tb) {
            void (**vt)(void *) = *(void (***)(void *))tb;
            if (vt && vt[1]) vt[1](tb);
            *(void **)(self + 0xc8) = (void *)0;
        }
    }
    {
        void *inst = OV4_PV(0x021952f0u);
        if (inst) {
            FUN_020ba8ac(inst);
            OV4_PV(0x021952f0u) = (void *)0;
        }
    }
}

/* ============================================================================
 * 0x02123854: State 2 — Equipped Slots Selection Update
 * ============================================================================ */
void FUN_overlay_4__02123854(u8 *self) {
    FUN_overlay_4__0212452c(self);
    FUN_overlay_4__02124188(self, (s32 *)(self + 0xdc), *(s32 *)(self + 0xf4));
    FUN_overlay_4__0212427c(self, (s32 *)(self + 0xdc));
    {
        s32 cur = *(s32 *)(self + 0xdc);
        u8 *ent = self + 4 + cur * 0x1c;
        u32 is_unit;
        void *mgr;
        s32 ctx;

        FUN_02039534(OV4_PTR(0x021952f4u), ent);
        OV4_S32(0x0212e848u) = *(s32 *)(self + cur * 0x1c + 0x18);
        is_unit = (ent[0] == 2u) ? 1u : 0u;
        mgr = FUN_02088c7c();
        ctx = FUN_overlay_4__02124a98(self, cur);
        FUN_02088dd8(mgr, ent, is_unit, (u32)ctx);
    }
    if (FUN_020bbf6c(0x800u)) {
        s32 cur = *(s32 *)(self + 0xdc);
        if (FUN_0203a1fc(self + 4 + cur * 0x1c) == 0) {
            FUN_overlay_4__02124a2c(self, 5);
        }
    }
    if (FUN_020bbf6c(1u)) {
        if (*(s32 *)(self + 0xf8) == 0) {
            *(s32 *)(self + 0xd0) = 3;
        }
    }
    if (FUN_020bbf6c(2u)) {
        *(s32 *)(self + 0xf8) = 1;
        FUN_020c193c(0u, 1u, 0, 0u, -1);
        FUN_02072c20(FUN_02072af0(), 1, 1);
    }
}

/* ============================================================================
 * 0x02123974: State 3 — Build & Shell-Sort Candidate Equipment List
 * ============================================================================ */
void FUN_overlay_4__02123974(u8 *self) {
    const u32 *null_mfp = (const u32 *)ARM9_PTR(0x020ebb98u);
    const u32 *mfp_tbl = (const u32 *)OV4_PTR(0x0212e848u);
    u8 *cand_base = OV4_PTR(0x02195304u);
    int i;

    FUN_020c193c(0u, 0u, 0, 0u, -1);
    FUN_020c38f0(*(void **)(self + 0xc8), 0u);
    *(s32 *)(self + 0xcc) = 1;
    FUN_overlay_4__02124a64(self);
    *(s32 *)(self + 0xe0) = 0;
    for (i = 0; i < 80; i++) {
        FUN_overlay_4__0212331c(cand_base + i * 0x28);
    }

    {
        s32 cur = *(s32 *)(self + 0xdc);
        u32 kind = *(u32 *)(self + cur * 0x1c + 0x14);
        switch (kind) {
        case 0u: {
            /* Weapons (category 0, subtype != 0x11) */
            s32 count = 0;
            for (i = 0; i < 80; i++) {
                u32 item_w[4];
                const u8 *item = (const u8 *)item_w;
                const u32 *src;
                if (i == FUN_020b077c(FUN_02086e3c())) continue;
                src = (const u32 *)FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, i);
                item_w[0] = src[0];
                item_w[1] = src[1];
                item_w[2] = src[2];
                item_w[3] = src[3];
                if (item[0] == 0u && item[1] != 0x11u) {
                    u8 *dst = cand_base + count * 0x28;
                    FUN_02039534(dst, item);
                    *(s32 *)(dst + 0x10) = i;
                    *(u32 *)(dst + 0x14) = mfp_tbl[0x24 / 4];
                    *(u32 *)(dst + 0x18) = mfp_tbl[0x28 / 4];
                    *(u32 *)(dst + 0x1c) = mfp_tbl[0x2c / 4];
                    *(u32 *)(dst + 0x20) = mfp_tbl[0x30 / 4];
                    count++;
                }
            }
            {
                u8 *dst = cand_base + count * 0x28;
                FUN_02039534(dst, OV4_PTR(0x021952f4u));
                *(s32 *)(dst + 0x10) = FUN_020b077c(FUN_02086e3c());
                *(u32 *)(dst + 0x14) = null_mfp[0];
                *(u32 *)(dst + 0x18) = null_mfp[1];
                *(u32 *)(dst + 0x1c) = mfp_tbl[0x34 / 4];
                *(u32 *)(dst + 0x20) = mfp_tbl[0x38 / 4];
                *(s32 *)(dst + 0x24) = 1;
                *(s32 *)(self + 0xf4) = count + 1;
            }
            break;
        }
        case 1u: {
            /* Armor (category 1) */
            s32 count = 0;
            for (i = 0; i < 80; i++) {
                u32 item_w[4];
                const u8 *item = (const u8 *)item_w;
                const u32 *src;
                if (i == FUN_020b07f4(FUN_02086e3c())) continue;
                src = (const u32 *)FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, i);
                item_w[0] = src[0];
                item_w[1] = src[1];
                item_w[2] = src[2];
                item_w[3] = src[3];
                if (item[0] == 1u) {
                    u8 *dst = cand_base + count * 0x28;
                    FUN_02039534(dst, item);
                    *(s32 *)(dst + 0x10) = i;
                    *(u32 *)(dst + 0x14) = mfp_tbl[0x3c / 4];
                    *(u32 *)(dst + 0x18) = mfp_tbl[0x40 / 4];
                    *(u32 *)(dst + 0x1c) = mfp_tbl[0x44 / 4];
                    *(u32 *)(dst + 0x20) = mfp_tbl[0x48 / 4];
                    count++;
                }
            }
            {
                u8 *dst = cand_base + count * 0x28;
                FUN_02039534(dst, OV4_PTR(0x021952f4u));
                *(s32 *)(dst + 0x10) = FUN_020b07f4(FUN_02086e3c());
                *(u32 *)(dst + 0x14) = null_mfp[0];
                *(u32 *)(dst + 0x18) = null_mfp[1];
                *(u32 *)(dst + 0x1c) = mfp_tbl[0x1c / 4];
                *(u32 *)(dst + 0x20) = mfp_tbl[0x20 / 4];
                *(s32 *)(dst + 0x24) = 1;
                *(s32 *)(self + 0xf4) = count + 1;
            }
            break;
        }
        case 2u:
        case 3u:
        case 4u:
        case 5u: {
            /* Unit slots 0..3 (category 2) */
            if (FUN_020b07f4(FUN_02086e3c()) == -1) {
                *(s32 *)(self + 0xd0) = 0;
            } else {
                s32 count = 0;
                for (i = 0; i < 80; i++) {
                    int equipped = 0;
                    u32 slot;
                    for (slot = 0; slot < 4u; slot++) {
                        if (i == FUN_020b08e4(FUN_02086e3c(), slot)) {
                            equipped = 1;
                            break;
                        }
                    }
                    if (equipped) continue;
                    {
                        u32 item_w[4];
                        const u8 *item = (const u8 *)item_w;
                        const u32 *src = (const u32 *)FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, i);
                        item_w[0] = src[0];
                        item_w[1] = src[1];
                        item_w[2] = src[2];
                        item_w[3] = src[3];
                        if (item[0] == 2u) {
                            u8 *dst = cand_base + count * 0x28;
                            FUN_02039534(dst, item);
                            *(s32 *)(dst + 0x10) = i;
                            *(u32 *)(dst + 0x14) = null_mfp[0];
                            *(u32 *)(dst + 0x18) = null_mfp[1];
                            *(u32 *)(dst + 0x1c) = null_mfp[0];
                            *(u32 *)(dst + 0x20) = null_mfp[1];
                            count++;
                        }
                    }
                }
                {
                    s32 slot_cur = *(s32 *)(self + 0xdc);
                    u32 unit_slot = (*(u32 *)(self + slot_cur * 0x1c + 0x14) - 2u) & 0xffu;
                    u8 *dst = cand_base + count * 0x28;
                    FUN_02039534(dst, OV4_PTR(0x021952f4u));
                    *(s32 *)(dst + 0x10) = FUN_020b08e4(FUN_02086e3c(), unit_slot);
                    *(u32 *)(dst + 0x14) = null_mfp[0];
                    *(u32 *)(dst + 0x18) = null_mfp[1];
                    *(u32 *)(dst + 0x1c) = null_mfp[0];
                    *(u32 *)(dst + 0x20) = null_mfp[1];
                    *(s32 *)(dst + 0x24) = 1;
                    *(s32 *)(self + 0xf4) = count + 1;
                }
            }
            break;
        }
        case 6u: {
            /* Mag (category 0, subtype == 0x11) */
            s32 count = 0;
            for (i = 0; i < 80; i++) {
                u32 item_w[4];
                const u8 *item = (const u8 *)item_w;
                const u32 *src;
                if (i == FUN_020b086c(FUN_02086e3c())) continue;
                src = (const u32 *)FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, i);
                item_w[0] = src[0];
                item_w[1] = src[1];
                item_w[2] = src[2];
                item_w[3] = src[3];
                if (item[0] == 0u && item[1] == 0x11u) {
                    u8 *dst = cand_base + count * 0x28;
                    FUN_02039534(dst, item);
                    *(s32 *)(dst + 0x10) = i;
                    *(u32 *)(dst + 0x14) = mfp_tbl[0x04 / 4];
                    *(u32 *)(dst + 0x18) = mfp_tbl[0x08 / 4];
                    *(u32 *)(dst + 0x1c) = mfp_tbl[0x0c / 4];
                    *(u32 *)(dst + 0x20) = mfp_tbl[0x10 / 4];
                    count++;
                }
            }
            {
                u8 *dst = cand_base + count * 0x28;
                FUN_02039534(dst, OV4_PTR(0x021952f4u));
                *(s32 *)(dst + 0x10) = FUN_020b086c(FUN_02086e3c());
                *(u32 *)(dst + 0x14) = null_mfp[0];
                *(u32 *)(dst + 0x18) = null_mfp[1];
                *(u32 *)(dst + 0x1c) = mfp_tbl[0x14 / 4];
                *(u32 *)(dst + 0x20) = mfp_tbl[0x18 / 4];
                *(s32 *)(dst + 0x24) = 1;
                *(s32 *)(self + 0xf4) = count + 1;
            }
            break;
        }
        default:
            break;
        }
    }

    /* Shell-sort candidate entries [0 .. count-1] (excluding trailing Unequip entry) */
    {
        s32 n = *(s32 *)(self + 0xf4) - 1;
        s32 gap = 1;
        s32 limit = n / 3;
        while (gap < limit) {
            gap = gap * 3 + 1;
        }
        while (gap > 0) {
            s32 idx;
            for (idx = gap; idx < n; idx++) {
                s32 j;
                for (j = idx - gap; j >= 0; j -= gap) {
                    u8 *ea = cand_base + j * 0x28;
                    u8 *eb = cand_base + (j + gap) * 0x28;
                    u8 ka_buf[4], kb_buf[4];
                    u32 ka, kb;
                    ka_buf[0] = ea[0]; ka_buf[1] = ea[1]; ka_buf[2] = ea[2]; ka_buf[3] = ea[3];
                    kb_buf[0] = eb[0]; kb_buf[1] = eb[1]; kb_buf[2] = eb[2]; kb_buf[3] = eb[3];
                    ka = FUN_02098d84(ka_buf);
                    kb = FUN_02098d84(kb_buf);
                    if (ka < kb) break;
                    if (ka == kb && *(s32 *)(ea + 0x10) <= *(s32 *)(eb + 0x10)) break;
                    {
                        u32 tmp[10];
                        int k;
                        for (k = 0; k < 10; k++) tmp[k] = ((const u32 *)ea)[k];
                        FUN_overlay_4__02123e78(ea, eb);
                        FUN_overlay_4__02123e78(eb, tmp);
                    }
                }
            }
            gap = gap / 3;
        }
    }

    *(s32 *)(self + 0xd0) = 4;
}

/* ============================================================================
 * 0x02123e78: Copy 0x28-byte Candidate Equipment Entry
 * ============================================================================ */
void *FUN_overlay_4__02123e78(void *dst, const void *src) {
    u32 *d = (u32 *)dst;
    const u32 *s = (const u32 *)src;
    int i;
    for (i = 0; i < 10; i++) {
        d[i] = s[i];
    }
    return dst;
}

/* ============================================================================
 * 0x02124108: State 5 — Enter Item Detail Sub-View
 * ============================================================================ */
void FUN_overlay_4__02124108(u8 *self) {
    FUN_020c193c(0u, 0u, 0, 0u, -1);
    FUN_020c38f0(*(void **)(self + 0xc8), 0u);
    *(s32 *)(self + 0xcc) = 1;
    *(s32 *)(self + 0xd0) = 6;
}
