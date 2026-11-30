/* ov006_ending.c — Full native implementation of GameState 13 (ov006: Ending & Staff Roll).
 *
 * Implements the 15 missing/gap functions of ov006.bin alongside the 29 already-matched
 * functions in src/ov006/, running the full in-engine Phantasy Star Zero ending sequence:
 *   - 15 ending illustrations (sprite/ending/bgm_end01..15) on Top Screen BG3
 *   - Live 3D player character (with equipped weapon & Mag), 3D flame, and 3D scroll
 *     (ending/model/flame.nsbmd + scroll.nsbmd) composited on Top Screen BG0
 *   - Dual-screen script runner (ending/ending_sclipt_sub.txt) and custom sprite font
 *     scrolling staff roll (sprite/ending/obs_font + ending/text/common_text.bin) on Sub Screen
 *   - Clean fade-out and transition into GS[12] (ov017 ending.zbb epilogue) upon completion
 *     (or when the player presses START after the opening fade-in).
 */
#include "port_host_api.h"

extern u8 g_arm9_mem[];
extern u8 g_ov006_mem[];

#define ARM9_PTR(va)  ((void *)(g_arm9_mem  + ((u32)(va) - 0x02000000u)))
#define OV006_PTR(va) ((void *)(g_ov006_mem + ((u32)(va) - 0x0211e640u)))

/* ---- External ARM9 / CRT / Engine functions ---- */
extern void *FUN_02001540(void *, int, unsigned int);
extern unsigned int FUN_02003fa8(unsigned int, unsigned int);
extern int   FUN_02005898(const char *);
extern void  FUN_0200c938(void *, int);
extern void *FUN_0200d16c(void);
extern void  FUN_0200d3a4(void *, int, int);
extern void  FUN_02015c1c(u32, u16 *, u32, u32, u32, u32, u32, u32);

extern void *FUN_02033b9c(void *);
extern void  FUN_02033be0(void *);
extern void *FUN_02033d60(void *, unsigned int, int, unsigned int);
extern void  FUN_02033db0(void *, void *);
extern void  FUN_02033f30(void *, u32, u32);
extern void  FUN_020345f0(int *, int *);
extern void  FUN_0203528c(void *, int);
extern void  FUN_02035408(u32 *, u32, u32, u32);
extern u16   FUN_02037adc(void *, void *, unsigned int);
extern u32   FUN_02037b88(void *, u32);
extern u16   FUN_02037bd0(void *, void *);
extern int   FUN_02037c5c(void *, u16);
extern int   FUN_02038404(void *, int);
extern void *FUN_02038b28(void *, void *, unsigned int, int, int, int, int);
extern void *FUN_02039534(void *, const void *);
extern void *FUN_0203955c(void *);
extern void *FUN_0203e6d8(void *);
extern void  FUN_0203e70c(void);
extern int   FUN_0203e72c(void *, void *, int);
extern void  FUN_0203efa4(u32, void *);

extern int   FUN_0204260c(void *, unsigned int, void *, void *);
extern void  FUN_02043e94(int *, int *);
extern void  FUN_020457f0(void);
extern void  FUN_02045854(void);
extern void  FUN_020459c8(void);
extern void  FUN_02045a38(void);
extern void  FUN_020461f8(void *, int);
extern void  FUN_0204641c(void);
extern void  FUN_0204644c(void);
extern void  FUN_0204a8fc(void *, void *, void *, void *);
extern void *FUN_0204ad84(void *, void *);
extern void  FUN_0204adbc(void *);
extern void  FUN_0204b450(void *, int);
extern int   FUN_0204c7e4(const void *);
extern void  FUN_0204f298(void);
extern void  FUN_0204f2d4(void);
extern int   FUN_0204f3b8(void);
extern void  FUN_0204f3d4(void);
extern void *FUN_0204f400(void *, int, void *);
extern void  FUN_0204f458(void *, void *);
extern void  FUN_0204fbec(void *, int);

extern void  FUN_0205aa80(void *);
extern void  FUN_0205ab90(void *, u32, u32);
extern void  FUN_0205abc8(void *, u32, u32);
extern void  FUN_0205aed0(const void *, const void *, void *);
extern void  FUN_0205b16c(void *);
extern void  FUN_0205e4ac(void *, u32, u32, u32, u32);

extern void  FUN_02066c68(u32);
extern u64   FUN_02067e0c(void);
extern int   FUN_0206e8c0(void);
extern void  FUN_02079308(int);

extern void  FUN_020841d0(void *, int);
extern void  FUN_0208447c(void);
extern void  FUN_020847c8(int, void *);
extern void *FUN_02086e3c(void);
extern int   FUN_020870e8(void *, void *);
extern s32   FUN_02087138(void *);
extern int   FUN_0208ef48(void *, const char *, u32);
extern u32   FUN_0208efa8(void *, int, int, int);
extern void  FUN_0208efd4(void *, int);
extern void *FUN_0208f068(void);

extern void  FUN_02090ba8(void);
extern void  FUN_02090bd4(void);
extern void *FUN_020b07b0(void *);
extern void *FUN_020b08a0(void *);
extern void *FUN_020ba374(const char *, int *, int);
extern void  FUN_020ba8c4(void *);
extern void *FUN_020ba918(u32);
extern u32   FUN_020bbf6c(int);

extern void  FUN_020c1908(u32, u32, int);
extern void  FUN_020c1988(int);
extern void  FUN_020c199c(int);
extern void *FUN_020c1fc8(void);
extern void  FUN_020c212c(void *, int);
extern int   FUN_020c2438(void *, const char *, const char *, u32);
extern void  FUN_020c2624(void *, int *);
extern void  FUN_020c26a0(void *, void *, const char *);
extern void  FUN_020c2974(void *, void *);
extern int   FUN_020c2d94(int, int, int);
extern int   FUN_020c2e14(int);
extern void  FUN_020c32b4(void *, u32);
extern void  FUN_020c4560(void *);

/* ---- Already-matched src/ov006/ functions ---- */
extern char *FUN_overlay_6__0211e640(char *);
extern void  FUN_overlay_6__0211e690(void *);
extern void  FUN_overlay_6__0211e6e4(void *, const signed char *, int);
extern int   FUN_overlay_6__0211ecc8(void *, void *, const char *);
extern signed char *FUN_overlay_6__0211ed24(void *);
extern int   FUN_overlay_6__0211edcc(void *, const char *);
extern void  FUN_overlay_6__0211ef70(void *);
extern void  FUN_overlay_6__0211f000(void *);
extern void  FUN_overlay_6__0211f128(void *);
extern void  FUN_overlay_6__0211f1f8(void *);
extern void  FUN_overlay_6__0211f220(void *);
extern void  FUN_overlay_6__0211f24c(void *);
extern void  FUN_overlay_6__0211fdd0(void *);
extern void  FUN_overlay_6__0211ff70(void *);
extern void  FUN_overlay_6__021201a0(void *, int, int, int);
extern void  FUN_overlay_6__021232c0(void);

/* Forward declarations for internal ov006 functions */
int  FUN_overlay_6__0211e6d0(const u8 *line);
int  FUN_overlay_6__0211e904(int ch);
void FUN_overlay_6__0211e95c(u8 *line);
void FUN_overlay_6__0211e9b0(u8 *line, u32 font_handle);
void FUN_overlay_6__0211eb68(u8 *mgr);
void FUN_overlay_6__0211ec50(u8 *mgr);
int  FUN_overlay_6__0211ee00(void *parser, const char *tok);
void FUN_overlay_6__0211ee38(u8 *parser, u32 frame_lo, u32 frame_hi);
void FUN_overlay_6__0211ef54(u8 *parser);
void FUN_overlay_6__0211f1b0(u8 *parser);
int  FUN_overlay_6__0211f400(u8 *self);
void FUN_overlay_6__0211f9dc(u8 *self);
void FUN_overlay_6__0211fbc8(u8 *self);
void FUN_overlay_6__0211fc54(u8 *self);
void FUN_overlay_6__0211fdb4(void *self);
void FUN_overlay_6__021200a4(u8 *self, const char *bg_name);
void FUN_overlay_6__0212010c(u8 *self, const char *bg_name);
void FUN_overlay_6__02120190(void *self);
void FUN_overlay_6__0212033c(u8 *weapon, const u8 *equip_rec, void *player_mdl);
void *FUN_overlay_6__02120404(const char *path);

/* Track whether ov006 static ctor ran */
static int g_ov006_ctor_ran = 0;
/* Track active obs_font handle (usually 0, stored dynamically for safety) */
static u32 g_ov006_font_handle = 0;

/* 0x0211e6d0: Returns 1 if first glyph is a large ending logo (*0..*4 -> 0x49..0x4d) */
int FUN_overlay_6__0211e6d0(const u8 *line) {
    s32 g = *(const s32 *)(line + 4);
    return (g >= 0x49 && g < 0x4e) ? 1 : 0;
}

/* 0x0211e904: Map alignment/type tag character ('N','C','W','S','E') -> 1..5 */
int FUN_overlay_6__0211e904(int ch) {
    if (ch >= 0 && ch < 128) {
        const u8 *toupper_tbl = (const u8 *)ARM9_PTR(0x020eb9d8u);
        ch = (s8)toupper_tbl[ch];
    } else {
        ch = (s8)ch;
    }
    switch (ch) {
        case 'N': return 1;
        case 'C': return 2;
        case 'W': return 3;
        case 'S': return 4;
        case 'E': return 5;
        default:  return 0;
    }
}

/* 0x0211e95c: Advance one scrolling credit line upward by its fx32 speed */
void FUN_overlay_6__0211e95c(u8 *line) {
    /* +0x108 = y (fx32), +0x110 = speed (fx32), +0x114 = mode (s8), +0x118 = active, +0x11c = expired */
    s32 y = *(s32 *)(line + 0x108);
    s32 spd = *(s32 *)(line + 0x110);
    y -= spd;
    *(s32 *)(line + 0x108) = y;
    if (y < (s32)0xfffec000u) { /* -20.0 in fx32 */
        *(s32 *)(line + 0x118) = 0;
        *(s32 *)(line + 0x11c) = 1;
    }
    /* Mode 5 ('E' = final "END" line): stop scrolling once centered at y = 96.0 (0x60000) */
    if (*(s8 *)(line + 0x114) == 5) {
        if (*(s32 *)(line + 0x108) < 0x60000) {
            *(s32 *)(line + 0x108) += *(s32 *)(line + 0x110);
        }
    }
}

/* 0x0211e9b0: Draw up to 64 glyph sprites for one scrolling credit line */
void FUN_overlay_6__0211e9b0(u8 *line, u32 font_handle) {
    int i;
    u8 cmd[16];
    if (*(s32 *)(line + 0x118) == 0) return;

    *(u16 *)(cmd + 0) = 0;
    *(u16 *)(cmd + 2) = 0;
    *(u16 *)(cmd + 4) = 0;
    *(u16 *)(cmd + 6) = 0;

    for (i = 0; i < 64; i++) {
        s32 glyph = *(s32 *)(line + 4 + i * 4);
        if (glyph == -1) break;
        if (glyph < 0 || glyph >= 0x4e) continue;
        *(u16 *)(cmd + 0) = (u16)glyph;
        /* X = base_x + (i * 6) << 12; Y = base_y + (192 << 12) (sub-screen offset) */
        *(s32 *)(cmd + 8)  = *(s32 *)(line + 0x104) + ((i * 6) << 12);
        *(s32 *)(cmd + 12) = *(s32 *)(line + 0x108) + (3 << 18);
        FUN_020c32b4(cmd, font_handle);
    }
}

/* 0x0211ea48 / 0x0211eaa0: Override to avoid odd-Thumb raw dtor pointer DAT_overlay_6__0211e68d */
void *FUN_overlay_6__0211ea48(u8 *self) {
    int i;
    *(s32 *)(self + 0) = 0;
    *(s32 *)(self + 4) = 0;
    for (i = 0; i < 9; i++) {
        FUN_overlay_6__0211e640((char *)(self + 8 + i * 288));
    }
    *(s32 *)(self + 2600) = 0;
    *(s32 *)(self + 2604) = 12288;
    *(s32 *)(self + 2608) = -1;
    for (i = 0; i < 9; i++) {
        FUN_overlay_6__0211e690(self + 8 + i * 288);
    }
    return self;
}

void *FUN_overlay_6__0211eaa0(u8 *self) {
    /* Element destructor at 0x0211e68c is an empty `bx lr` */
    return self;
}

/* 0x0211eb68: Tick all 9 scrolling credit line slots and recycle expired rows from common_text.bin */
void FUN_overlay_6__0211eb68(u8 *mgr) {
    int i;
    if (*(s32 *)(mgr + 4) != 1) return;

    for (i = 0; i < 9; i++) {
        u8 *slot = mgr + 8 + i * 288;
        FUN_overlay_6__0211e95c(slot);
        /* +0x11c inside slot == +(8 + 0x11c) == +0x124 from (mgr + i*288) */
        if (*(s32 *)(slot + 0x11c) == 1) {
            FUN_overlay_6__0211e690(slot);
            if (*(s32 *)(mgr + 0) == 0) {
                int txt_handle = *(s32 *)(mgr + 0xa30);
                int row_idx = *(s32 *)(mgr + 0xa28);
                u32 text_ptr = FUN_0208efa8(FUN_0208f068(), txt_handle, 0, row_idx);
                if (text_ptr != 0) {
                    u32 mode_ptr = FUN_0208efa8(FUN_0208f068(), txt_handle, 1, row_idx);
                    if (mode_ptr != 0) {
                        int mode = FUN_overlay_6__0211e904(*(const s8 *)(unsigned long)mode_ptr);
                        s32 prev_y, new_y;
                        FUN_overlay_6__0211e6e4(slot, (const signed char *)(unsigned long)text_ptr, mode);
                        /* speed = 0x1092 (~1.035 px/frame) */
                        *(s32 *)(slot + 0x110) = 0x00001092;
                        if (i > 0) {
                            /* Previous slot's y: (mgr + 8 + (i-1)*288 + 0x108) == (mgr + i*288 - 0x10) */
                            prev_y = *(s32 *)(mgr + 8 + (i - 1) * 288 + 0x108);
                        } else {
                            /* Last slot's y: slot[8] at mgr + 8 + 8*288 + 0x108 == mgr + 0xa10 */
                            prev_y = *(s32 *)(mgr + 0xa10);
                        }
                        new_y = prev_y + (6 << 14); /* +24.0 px in fx32 */
                        if (FUN_overlay_6__0211e6d0(slot) == 1) {
                            new_y += (30 << 12);    /* +30.0 px extra spacing for large logo */
                        }
                        *(s32 *)(slot + 0x108) = new_y;
                        if (mode == 5) {
                            *(s32 *)(mgr + 0) = 1;  /* Reached final 'E' line */
                        }
                    }
                    *(s32 *)(mgr + 0xa28) = row_idx + 1;
                }
            }
        }
    }
}

/* 0x0211ec50: Draw all 9 scrolling credit lines */
void FUN_overlay_6__0211ec50(u8 *mgr) {
    int i;
    if (*(s32 *)(mgr + 4) != 1) return;
    for (i = 0; i < 9; i++) {
        FUN_overlay_6__0211e9b0(mgr + 8 + i * 288, g_ov006_font_handle);
    }
}

/* 0x0211ee00: Copy token into 64-byte stack buffer and look up opcode id 1..18 */
int FUN_overlay_6__0211ee00(void *parser, const char *tok) {
    char buf[64];
    int i;
    if (!tok) return 0;
    FUN_02001540(buf, 0, 64);
    for (i = 0; i < 63; i++) {
        if (tok[i] == '\0') break;
        buf[i] = tok[i];
    }
    return FUN_overlay_6__0211edcc(parser, buf);
}

/* 0x0211ef54: WAIT(frames) — set script next-wake frame counter */
void FUN_overlay_6__0211ef54(u8 *parser) {
    s32 delta = FUN_02005898((const char *)(parser + 0x60));
    u64 cur = (u64)(*(u32 *)(parser + 0x0c)) | ((u64)(*(u32 *)(parser + 0x10)) << 32);
    u64 next = cur + (u64)(s64)delta;
    *(u32 *)(parser + 0x14) = (u32)(next & 0xffffffffu);
    *(u32 *)(parser + 0x18) = (u32)(next >> 32);
}

/* 0x0211f1b0: SET_PLAYER_WEAPON(id) */
void FUN_overlay_6__0211f1b0(u8 *parser) {
    s32 val = FUN_02005898((const char *)(parser + 0x60));
    u8 *owner = *(u8 **)(parser + 0x2a0);
    if (owner) {
        void *player = *(void **)(owner + 0x2f0);
        if (player) FUN_02038404(player, val);
    }
    {
        u64 cur = (u64)(*(u32 *)(parser + 0x0c)) | ((u64)(*(u32 *)(parser + 0x10)) << 32);
        u64 next = cur + 30ULL;
        *(u32 *)(parser + 0x14) = (u32)(next & 0xffffffffu);
        *(u32 *)(parser + 0x18) = (u32)(next >> 32);
    }
    if (owner) {
        void *mag = *(void **)(owner + 0x370);
        if (mag) FUN_0204fbec(mag, val ? 1 : 0);
    }
}

/* 0x0211ee38: Step the ending_sclipt_sub.txt command interpreter */
void FUN_overlay_6__0211ee38(u8 *parser, u32 frame_lo, u32 frame_hi) {
    u64 now = (u64)frame_lo | ((u64)frame_hi << 32);
    u64 wake;
    signed char *tok;
    int cmd;
    u8 *owner;

    *(u32 *)(parser + 0x0c) = frame_lo;
    *(u32 *)(parser + 0x10) = frame_hi;
    if (*(s32 *)(parser + 0x1c) == 1 || *(void **)(parser + 0x00) == (void *)0) {
        return;
    }
    wake = (u64)(*(u32 *)(parser + 0x14)) | ((u64)(*(u32 *)(parser + 0x18)) << 32);
    if (now < wake) return;

    tok = FUN_overlay_6__0211ed24(parser);
    cmd = FUN_overlay_6__0211ee00(parser, (const char *)tok);
    owner = *(u8 **)(parser + 0x2a0);

    switch (cmd) {
        case 1:  /* WAIT */
            FUN_overlay_6__0211ef54(parser);
            break;
        case 2:  /* FADE_OUT_MAIN */
            FUN_020c2d94(1, 2, 1);
            break;
        case 3:  /* FADE_IN_MAIN */
            FUN_020c2d94(1, 1, 1);
            break;
        case 4:  /* FADE_OUT_SUB */
            FUN_020c2d94(2, 2, 1);
            break;
        case 5:  /* FADE_IN_SUB */
            FUN_020c2d94(2, 1, 1);
            break;
        case 6:  /* SET_BG_MAIN */
            FUN_overlay_6__021200a4(owner, (const char *)(parser + 0x60));
            break;
        case 7:  /* SET_BG_SUB */
            FUN_overlay_6__0212010c(owner, (const char *)(parser + 0x60));
            break;
        case 8:  /* SET_TEXT_SUB */
            FUN_020c2d94(1, 1, 0);
            break;
        case 9:  /* PLAY_ENDING_BGM */
            FUN_overlay_6__02120190(owner);
            break;
        case 10: /* STOP_BGM */
            FUN_020c1988(0);
            break;
        case 11: /* SET_PLAYER_DISP */
            FUN_overlay_6__0211ef70(parser);
            break;
        case 12: /* SET_PLAYER_POS */
            FUN_overlay_6__0211f000(parser);
            break;
        case 13: /* SET_PLAYER_ROTATE_Y */
            FUN_overlay_6__0211f128(parser);
            break;
        case 14: /* SET_PLAYER_WEAPON */
            FUN_overlay_6__0211f1b0(parser);
            break;
        case 15: /* SET_PLAYER_ACTION */
            FUN_overlay_6__0211f1f8(parser);
            break;
        case 16: /* SET_PLAYER_MOTION_FRAME */
            FUN_overlay_6__0211f220(parser);
            break;
        case 17: /* START_END_STAFF_ROLL */
            FUN_overlay_6__0211f24c(parser);
            break;
        case 18: /* END */
            *(s32 *)(parser + 0x1c) = 1;
            break;
        default:
            break;
    }
}

/* 0x021200a4: SET_BG_MAIN(name) -> display ENDING_BG1..15 on Top Screen BG3 */
void FUN_overlay_6__021200a4(u8 *self, const char *bg_name) {
    const char **names = (const char **)OV006_PTR(0x02120514u);
    int i;
    if (!self || !bg_name) return;
    for (i = 0; i < 15; i++) {
        if (FUN_02003fa8((u32)(unsigned long)names[i], (u32)(unsigned long)bg_name)) {
            u8 *rec = self + 0xdcc + i * 56;
            FUN_02015c1c(3,
                         *(u16 **)(rec + 0x14),
                         *(u32 *)(rec + 0x10),
                         *(u32 *)(rec + 0x0c),
                         *(u32 *)(rec + 0x18),
                         *(u32 *)(rec + 0x1c),
                         0, 1);
        }
    }
}

/* 0x0212010c: SET_BG_SUB(name) -> display ENDING_BG1..15 on Sub Screen BG3 */
void FUN_overlay_6__0212010c(u8 *self, const char *bg_name) {
    const char **names = (const char **)OV006_PTR(0x02120514u);
    int i;
    if (!self || !bg_name) return;
    for (i = 0; i < 15; i++) {
        if (FUN_02003fa8((u32)(unsigned long)names[i], (u32)(unsigned long)bg_name)) {
            u8 *rec = self + 0xdcc + i * 56;
            FUN_02015c1c(7,
                         *(u16 **)(rec + 0x14),
                         *(u32 *)(rec + 0x10),
                         *(u32 *)(rec + 0x0c),
                         *(u32 *)(rec + 0x18),
                         *(u32 *)(rec + 0x1c),
                         4, 4);
        }
    }
}

/* 0x02120190: PLAY_ENDING_BGM */
void FUN_overlay_6__02120190(void *self) {
    (void)self;
    FUN_020c1908(0, 0, 5);
}

/* 0x02120404: Load file from ROM filesystem (16-byte aligned) */
void *FUN_overlay_6__02120404(const char *path) {
    int sz = 0;
    if (!path) return (void *)0;
    return FUN_020ba374(path, &sz, 16);
}

/* 0x0212033c: Attach equipped weapon 3D model to player hand bone */
void FUN_overlay_6__0212033c(u8 *weapon, const u8 *equip_rec, void *player_mdl) {
    s32 out_pos[3];
    s32 tmp_rot[9];
    s32 mtx43_a[12];
    s32 mtx43_b[12];
    s32 rot33[9];
    s32 mtx43_c[12];
    s32 shift[3];
    int bone_a, bone_b;
    int i;

    if (!weapon || !player_mdl) return;
    FUN_020461f8(shift, equip_rec[3]);
    FUN_0205b16c(mtx43_c);
    FUN_0205aa80(rot33);

    bone_a = FUN_0204c7e4(equip_rec);
    bone_b = (bone_a == 2) ? 2 : 0;

    FUN_0204260c(player_mdl, (u32)bone_a, mtx43_c, mtx43_a);
    FUN_0204260c(player_mdl, (u32)bone_b, mtx43_b, rot33);

    if (bone_b == 2) {
        const s16 *sc_a = (const s16 *)ARM9_PTR(0x020ef83cu);
        const s16 *sc_b = (const s16 *)ARM9_PTR(0x020f083cu);
        FUN_0205aa80(tmp_rot);
        FUN_0205ab90(tmp_rot, (u32)(s32)sc_a[0], (u32)(s32)sc_a[1]);
        FUN_0205aed0(tmp_rot, rot33, rot33);
        FUN_0205aa80(tmp_rot);
        FUN_0205abc8(tmp_rot, (u32)(s32)sc_b[0], (u32)(s32)sc_b[1]);
        FUN_0205aed0(tmp_rot, rot33, rot33);
    }

    FUN_0204a8fc(out_pos, mtx43_c, rot33, shift);
    for (i = 0; i < 3; i++) *(s32 *)(weapon + 0x5c + i * 4) = out_pos[i];
    for (i = 0; i < 9; i++) *(s32 *)(weapon + 0x70 + i * 4) = rot33[i];
}

/* 0x0211fdb4: Dispatch active EndingManager state callback (FUN_overlay_6__0211fdd0 or 0211ff70) */
void FUN_overlay_6__0211fdb4(void *self) {
    typedef void (*ActionFn)(void *);
    ActionFn fn = *(ActionFn *)self;
    if (fn) fn(self);
}

/* 0x0211f400: EndingManager::Init */
int FUN_overlay_6__0211f400(u8 *self) {
    int i;
    const char **bg_paths = (const char **)OV006_PTR(0x02120550u);
    const u32 *assets = (const u32 *)OV006_PTR(0x021204a4u);
    const u32 *state_tbl = (const u32 *)OV006_PTR(0x02123418u);
    u8 *mgr3d;

    *(s32 *)(self + 0x40) = 0;
    *(s32 *)(self + 0x08) = 0;
    *(s32 *)(self + 0x14) = 0;
    *(s32 *)(self + 0x18) = 0;
    *(s32 *)(self + 0x1c) = 0;
    *(s32 *)(self + 0x20) = 0;
    *(s32 *)(self + 0x24) = 0;
    *(s32 *)(self + 0x28) = 0;
    *(s32 *)(self + 0x2c) = 0;
    *(s32 *)(self + 0x30) = 0;
    *(s32 *)(self + 0x34) = 0;
    *(s32 *)(self + 0x44) = -1;
    *(s32 *)(self + 0x2ec) = 0;
    *(s32 *)(self + 0x2f0) = 0;
    *(s32 *)(self + 0x370) = 0;
    *(s32 *)(self + 0x374) = 0;
    *(s32 *)(self + 0x2fc) = 0;
    *(s32 *)(self + 0x300) = 0;
    *(s32 *)(self + 0x38) = 0;
    *(s32 *)(self + 0x3c) = 0;

    /* Clear 3D flame & scroll resource handles at +0x1114..+0x1130 */
    *(u32 *)(self + 0x1114) = 0;
    *(u32 *)(self + 0x1118) = 0;
    *(u16 *)(self + 0x111c) = 0xffffu;
    *(u16 *)(self + 0x111e) = 0xffffu;
    *(u32 *)(self + 0x1120) = 0;
    *(u32 *)(self + 0x1124) = 0;
    *(u32 *)(self + 0x1128) = 0;
    *(u16 *)(self + 0x112c) = 0xffffu;
    *(u16 *)(self + 0x112e) = 0xffffu;
    *(u32 *)(self + 0x1130) = 0;

    /* Initial state callback = FUN_overlay_6__0211fdd0 (at 0x02123420..0x02123424) */
    *(u32 *)(self + 0x00) = state_tbl[2];
    *(u32 *)(self + 0x04) = state_tbl[3];
    *(s32 *)(self + 0x10) = 0;
    *(u8  *)(self + 0x0c) = 0;

    /* Configure Main (BG0 3D priority 0, BG0+BG3 enabled — no Top Screen OBJ so sub-screen
     * scrolling font never bleeds across Y=192 into Top Screen OAM) & Sub (OBJ enabled) */
    *(volatile u16 *)0x04000008 &= (u16)~3u;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffffe0ffu) | 0x0900u;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffffe0ffu) | 0x1000u;

    /* Load all 15 ending illustrations (sprite/ending/bgm_end01..15) */
    for (i = 0; i < 15; i++) {
        FUN_020c26a0(FUN_020c1fc8(), self + 0xdcc + i * 56, bg_paths[i]);
    }

    /* Load sprite/ending/obs_font onto Sub Screen OBJ (engine 2) */
    {
        const char *font_path = (const char *)(unsigned long)assets[3];
        int handle = FUN_020c2438(FUN_020c1fc8(), font_path, font_path, 2);
        *(s32 *)(self + 0x14) = handle;
        if (handle == -1) return 0;
        g_ov006_font_handle = (u32)handle;
    }

    /* Load ending/text/common_text.bin into text manager */
    {
        void *txt_mgr = FUN_0208f068();
        if (txt_mgr) {
            const char *txt_path = (const char *)(unsigned long)assets[4];
            int h = FUN_0208ef48(txt_mgr, txt_path, 10);
            *(s32 *)(self + 0x40) = h;
            *(s32 *)(self + 0xdc8) = h; /* mgr(0x398) + 0xa30 = 0xdc8 */
            if (h == -1) return 0;
        }
    }

    /* Load ending/ending_sclipt_sub.txt into script parser at self + 0x48 */
    {
        const char *script_path = (const char *)(unsigned long)assets[9];
        if (!FUN_overlay_6__0211ecc8(self + 0x48, self, script_path)) {
            return 0;
        }
    }

    /* Initialize 3D scene from 6-word config at 0x021204cc */
    {
        u32 cfg[6];
        const u32 *src = (const u32 *)OV006_PTR(0x021204ccu);
        for (i = 0; i < 6; i++) cfg[i] = src[i];
        FUN_02033b9c(cfg);
    }

    mgr3d = *(u8 **)ARM9_PTR(0x02108c84u);
    if (mgr3d && *(void **)(mgr3d + 0x50)) {
        FUN_020841d0(*(void **)(mgr3d + 0x50), 4);
    }

    /* Initialize 3D player texture buffers (2 x 0x19000 bytes in ov006 .bss at 0x02124920) */
    FUN_0203e6d8((void *)0);
    for (i = 0; i < 2; i++) {
        u8 *tex_buf = (u8 *)OV006_PTR(0x02124920u) + (u32)i * (25u << 12);
        FUN_0203efa4((u32)i, tex_buf);
    }
    FUN_0204f298();
    FUN_020459c8();
    FUN_020457f0();
    FUN_0204641c();

    /* Initialize embedded player appearance & equip records at self + 0x304 */
    FUN_020c4560(self + 0x304);
    FUN_020c4560(self + 0x314);
    {
        u8 *rec = self + 0x324;
        for (i = 0; i < 10; i++) rec[i] = 0;
        *(u32 *)(rec + 0x14) = 0;
        *(u16 *)(rec + 0x18) = 0x0100u;
        *(u16 *)(rec + 0x1a) = 0x0080u;
        *(u16 *)(rec + 0x1c) = 0;
        *(u16 *)(rec + 0x1e) = 0;
        *(u16 *)(rec + 0x20) = 0;
        *(u16 *)(rec + 0x22) = 0;
        rec[0x28] = 0;
        rec[0x36] = 1;
        for (i = 0; i < 5; i++) self[0x34d + i] = 0;
        for (i = 0; i < 8; i++) self[0x352 + i] = 0;
        for (i = 0; i < 11; i++) self[0x35b + i] = 0;
    }

    FUN_0203955c(self + 0x378);
    FUN_0203955c(self + 0x388);

    /* Populate player appearance & equipped weapon/mag from active save slot */
    if (FUN_02087138(FUN_02086e3c()) != 1) {
        return 0;
    }
    if (FUN_020870e8(FUN_02086e3c(), self + 0x304) == 1) {
        void *eq0 = FUN_020b07b0(FUN_02086e3c());
        void *eq1 = FUN_020b08a0(FUN_02086e3c());
        if (eq0) FUN_02039534(self + 0x378, eq0);
        if (eq1) FUN_02039534(self + 0x388, eq1);
    }

    /* Load equipped weapon model (if present) */
    if (self[0x389] != 0xffu) {
        void *wpn = FUN_0204ad84(self + 0x388, ARM9_PTR(0x020f9220u));
        *(void **)(self + 0x374) = wpn;
        if (wpn) FUN_0204b450(wpn, 5);
    }

    /* Load equipped Mag model (if valid ID 1..16) */
    if (self[0x379] > 0 && self[0x379] <= 0x10) {
        void *mag = FUN_0204f400((void *)(unsigned long)FUN_0204f3b8(), 0, self + 0x378);
        *(void **)(self + 0x370) = mag;
    } else {
        self[0x379] = 0;
    }

    /* Register player texture sets 0 and 1 */
    {
        void *tex_mgr = *(void **)ARM9_PTR(0x02108d08u);
        FUN_0203e72c(tex_mgr, self + 0x304, 0);
        FUN_0203e72c(tex_mgr, self + 0x304, 1);
    }

    /* Construct Player3D[0] (slide poses) and Player3D[1] (final scroll pose) */
    {
        u8 *p0 = (u8 *)FUN_020ba918(0xf0);
        if (p0) p0 = (u8 *)FUN_02038b28(p0, self + 0x304, 0, 0, 0, 0, 2);
        *(u8 **)(self + 0x2f4) = p0;

        u8 *p1 = (u8 *)FUN_020ba918(0xf0);
        if (p1) p1 = (u8 *)FUN_02038b28(p1, self + 0x304, 1, 1, 0, 0, 2);
        *(u8 **)(self + 0x2f8) = p1;

        if (p0 && p1) {
            *(u32 *)(p0 + 0xd4) = 0;
            *(u32 *)(p0 + 0xd8) = 0;
            *(u32 *)(p1 + 0xd4) = 0;
            *(u32 *)(p1 + 0xd8) = 0;
            if (*(u8 **)(p0 + 0x8c)) *(u32 *)(*(u8 **)(p0 + 0x8c) + 0x18) &= ~1u;
            if (*(u8 **)(p1 + 0x8c)) *(u32 *)(*(u8 **)(p1 + 0x8c) + 0x18) &= ~1u;
        }
        *(u8 **)(self + 0x2f0) = p0;
    }

    /* Load weapon equip parameters & hide player initially */
    {
        u8 eq_hdr[4];
        for (i = 0; i < 4; i++) eq_hdr[i] = self[0x378 + i];
        FUN_020847c8(0, eq_hdr);
    }
    FUN_overlay_6__021201a0(self, 0, 0, 0);

    /* Load 3D flame (ending/model/flame.nsbmd + .nsbtx) and scroll (ending/model/scroll.nsbmd + .nsbtx) */
    if (mgr3d) {
        /* Flame -> self + 0x1114..0x1120 */
        void *f_mdl = FUN_overlay_6__02120404((const char *)(unsigned long)assets[1]);
        void *f_tex = FUN_overlay_6__02120404((const char *)(unsigned long)assets[6]);
        *(void **)(self + 0x1114) = f_mdl;
        *(void **)(self + 0x1118) = f_tex;
        if (f_mdl && f_tex) {
            u16 h_m = FUN_02037adc(mgr3d, f_mdl, 0);
            u16 h_t = FUN_02037bd0(mgr3d, f_tex);
            *(u16 *)(self + 0x111c) = h_m;
            *(u16 *)(self + 0x111e) = h_t;
            u8 *obj = (u8 *)FUN_02033d60(mgr3d, h_m, 11, 0xffffu);
            *(u8 **)(self + 0x1120) = obj;
            if (obj) {
                s32 rot[3], mtx[9];
                FUN_02033f30(mgr3d, h_m, h_t);
                *(u32 *)(obj + 0x18) &= ~1u;
                FUN_0200c938(rot, 12);
                FUN_020345f0(mtx, rot);
                FUN_02043e94((int *)obj, mtx);
            }
        }

        /* Scroll -> self + 0x1124..0x1130 */
        void *s_mdl = FUN_overlay_6__02120404((const char *)(unsigned long)assets[0]);
        void *s_tex = FUN_overlay_6__02120404((const char *)(unsigned long)assets[7]);
        *(void **)(self + 0x1124) = s_mdl;
        *(void **)(self + 0x1128) = s_tex;
        if (s_mdl && s_tex) {
            u16 h_m = FUN_02037adc(mgr3d, s_mdl, 0);
            u16 h_t = FUN_02037bd0(mgr3d, s_tex);
            *(u16 *)(self + 0x112c) = h_m;
            *(u16 *)(self + 0x112e) = h_t;
            u8 *obj = (u8 *)FUN_02033d60(mgr3d, h_m, 1, 0xffffu);
            *(u8 **)(self + 0x1130) = obj;
            if (obj) {
                s32 rot[3], mtx[9];
                FUN_02033f30(mgr3d, h_m, h_t);
                *(u32 *)(obj + 0x18) &= ~1u;
                FUN_0200c938(rot, 12);
                FUN_020345f0(mtx, rot);
                FUN_02043e94((int *)obj, mtx);
            }
        }
    }

    /* Setup blending, GX swap mode, timer, and fade-in */
    FUN_0205e4ac((void *)0x04000050, 1, 40, 0, 0);
    *(volatile u32 *)0x04000540 = 2u;

    {
        u64 now_ms = (FUN_02067e0c() << 6) / 0x82eaULL;
        *(u64 *)(self + 0x30) = now_ms;
        *(u64 *)(self + 0x28) = now_ms;
    }
    *(u64 *)(self + 0x18) = 22ULL;

    FUN_02090ba8();
    FUN_020c2d94(0, 1, 1);
    return 1;
}

/* 0x0211f9dc: EndingManager::Exit */
void FUN_overlay_6__0211f9dc(u8 *self) {
    int i;
    u8 *mgr3d = *(u8 **)ARM9_PTR(0x02108c84u);

    FUN_020c199c(0);
    FUN_02090bd4();
    FUN_020c212c(FUN_020c1fc8(), 1);
    FUN_020c212c(FUN_020c1fc8(), 2);

    if (*(void **)(self + 0x1120)) {
        FUN_02033db0(mgr3d, *(void **)(self + 0x1120));
        if (mgr3d) {
            FUN_02037c5c(mgr3d, *(u16 *)(self + 0x111e));
            FUN_02037b88(mgr3d, *(u16 *)(self + 0x111c));
        }
    }
    if (*(void **)(self + 0x1130)) {
        FUN_02033db0(mgr3d, *(void **)(self + 0x1130));
        if (mgr3d) {
            FUN_02037c5c(mgr3d, *(u16 *)(self + 0x112e));
            FUN_02037b88(mgr3d, *(u16 *)(self + 0x112c));
        }
    }

    if (*(void **)(self + 0x1114)) { FUN_020ba8c4(*(void **)(self + 0x1114)); *(void **)(self + 0x1114) = 0; }
    if (*(void **)(self + 0x1118)) { FUN_020ba8c4(*(void **)(self + 0x1118)); *(void **)(self + 0x1118) = 0; }
    if (*(void **)(self + 0x1124)) { FUN_020ba8c4(*(void **)(self + 0x1124)); *(void **)(self + 0x1124) = 0; }
    if (*(void **)(self + 0x1128)) { FUN_020ba8c4(*(void **)(self + 0x1128)); *(void **)(self + 0x1128) = 0; }

    FUN_0204f458((void *)(unsigned long)FUN_0204f3b8(), *(void **)(self + 0x370));
    FUN_0204adbc(*(void **)(self + 0x374));
    FUN_0204644c();
    FUN_02045854();
    FUN_02045a38();
    FUN_0208447c();
    FUN_0204f2d4();

    for (i = 0; i < 2; i++) {
        void **pp = (void **)(self + 0x2f4 + i * 4);
        if (*pp) {
            void (**vt)(void *) = *(void (***)(void *))(*pp);
            if (vt && vt[1]) vt[1](*pp);
            *pp = (void *)0;
        }
    }

    if (*(void **)ARM9_PTR(0x0211a1f4u)) {
        FUN_0206e8c0();
    }
    {
        void *cam = *(void **)ARM9_PTR(0x02108cf4u);
        if (cam) {
            FUN_0203528c(cam, 0);
            FUN_0203528c(cam, 1);
        }
    }
    FUN_0203e70c();
    if (mgr3d) FUN_02033be0(mgr3d);

    FUN_020c2624(FUN_020c1fc8(), (int *)(self + 0x14));
    {
        void *txt_mgr = FUN_0208f068();
        if (txt_mgr) FUN_0208efd4(txt_mgr, *(s32 *)(self + 0x40));
    }
    for (i = 0; i < 15; i++) {
        FUN_020c2974(FUN_020c1fc8(), self + 0xdcc + i * 56);
    }

    *(volatile u16 *)0x04000050 = 0;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffffe0ffu) | 0x1b00u;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffffe0ffu) | 0x1b00u;
}

/* 0x0211fc54: EndingManager::Step */
void FUN_overlay_6__0211fc54(u8 *self) {
    u64 frame = (u64)(*(u32 *)(self + 0x38)) | ((u64)(*(u32 *)(self + 0x3c)) << 32);

    /* Allow player to skip credits with START (bit 3 = 0x0008) after opening 2 seconds (frame >= 120) */
    if (*(s32 *)(self + 0x08) == 0 && frame >= 120ULL && FUN_020bbf6c(8) != 0) {
        psz_host_log((u32)(unsigned long)"[GameState 13: ov006 Ending/Credits] START pressed -> fading out to ending.zbb");
        *(s32 *)(self + 0x08) = 1;
        FUN_020c2d94(0, 2, 1);
    }

    /* When done flag == 1 and global fade finishes -> transition to GS[12] (ov017 ending.zbb) */
    if (*(s32 *)(self + 0x08) == 1 && FUN_020c2e14(0) != 0) {
        FUN_0200d3a4(FUN_0200d16c(), 12, 0);
    }

    /* Update Mag & Weapon bone attachments on active 3D player model */
    {
        u8 *player = *(u8 **)(self + 0x2f0);
        if (player && *(void **)(player + 0x8c)) {
            void *mdl = *(void **)(player + 0x8c);
            u8 *mag = *(u8 **)(self + 0x370);
            if (mag) {
                s32 mtx43[12], mtx33[9], pos[3];
                u8 *part0 = *(u8 **)(mag + 0x14);
                u8 *part1 = *(u8 **)(mag + 0x18);
                int i;
                if (part0 && *(u32 *)(part0 + 0x30)) {
                    FUN_0204260c(mdl, 8, mtx43, mtx33);
                    FUN_02035408((u32 *)pos, (u32)mtx43[9], (u32)mtx43[10], (u32)mtx43[11]);
                    for (i = 0; i < 3; i++) *(s32 *)(part0 + 0x5c + i * 4) = pos[i];
                    for (i = 0; i < 9; i++) *(s32 *)(part0 + 0x70 + i * 4) = mtx33[i];
                }
                if (part1 && *(u32 *)(part1 + 0x30)) {
                    FUN_0204260c(mdl, 5, mtx43, mtx33);
                    FUN_02035408((u32 *)pos, (u32)mtx43[9], (u32)mtx43[10], (u32)mtx43[11]);
                    for (i = 0; i < 3; i++) *(s32 *)(part1 + 0x5c + i * 4) = pos[i];
                    for (i = 0; i < 9; i++) *(s32 *)(part1 + 0x70 + i * 4) = mtx33[i];
                }
            }
            if (*(u8 **)(self + 0x374)) {
                FUN_overlay_6__0212033c(*(u8 **)(self + 0x374), self + 0x388, mdl);
            }
        }
    }

    /* Trigger async motion banks for Player3D[0] (weapon set) and Player3D[1] (ending pose) */
    if (*(s32 *)(self + 0x2fc) == 0 && *(void **)(self + 0x2f4)) {
        *(s32 *)(self + 0x2fc) = FUN_02038404(*(void **)(self + 0x2f4), (int)self[0x379]);
    }
    if (*(s32 *)(self + 0x300) == 0 && *(void **)(self + 0x2f8)) {
        s8 body_flag = *(s8 *)(self + 0x325);
        *(s32 *)(self + 0x300) = FUN_02038404(*(void **)(self + 0x2f8), body_flag ? 0x37 : 0x36);
    }

    /* Advance top-screen slide choreography & sub-screen script + scrolling staff roll */
    if (FUN_020c2e14(1) != 0) {
        FUN_overlay_6__0211fdb4(self);
    }
    if (FUN_020c2e14(2) != 0) {
        FUN_overlay_6__0211ee38(self + 0x48, *(u32 *)(self + 0x38), *(u32 *)(self + 0x3c));
    }
    FUN_overlay_6__0211eb68(self + 0x398);
}

/* 0x0211fbc8: EndingManager::Update */
void FUN_overlay_6__0211fbc8(u8 *self) {
    u64 now_ms = (FUN_02067e0c() << 6) / 0x82eaULL;
    u64 elapsed = now_ms - *(u64 *)(self + 0x30);
    u64 dt = elapsed - *(u64 *)(self + 0x28);
    *(u64 *)(self + 0x28) = elapsed;
    if (dt <= 23ULL) {
        u64 wait_ms = 23ULL - dt;
        FUN_02066c68((u32)wait_ms);
        *(u64 *)(self + 0x28) += wait_ms;
    }

    FUN_overlay_6__0211fc54(self);
    FUN_0204f3b8();
    FUN_0204f3d4();
    FUN_overlay_6__0211ec50(self + 0x398);

    {
        u64 f = (u64)(*(u32 *)(self + 0x38)) | ((u64)(*(u32 *)(self + 0x3c)) << 32);
        f++;
        *(u32 *)(self + 0x38) = (u32)(f & 0xffffffffu);
        *(u32 *)(self + 0x3c) = (u32)(f >> 32);
    }
}

/* ---- GameState 13 (ov006) Vtable Entries ---- */
void FUN_overlay_6__0211f2d4(void) {
    u8 *self = (u8 *)OV006_PTR(0x021237ecu);
    if (!g_ov006_ctor_ran) {
        FUN_overlay_6__021232c0();
        g_ov006_ctor_ran = 1;
    }
    psz_host_log((u32)(unsigned long)"[GameState 13: ov006 Ending/Credits] ENTER");
    if (FUN_overlay_6__0211f400(self) == 0) {
        psz_host_log((u32)(unsigned long)"[GameState 13: ov006 Ending/Credits] Init failed -> fallback to ending.zbb");
        FUN_02079308(0);
    }
}

void FUN_overlay_6__0211f2fc(void) {
    FUN_overlay_6__0211fbc8((u8 *)OV006_PTR(0x021237ecu));
}

void FUN_overlay_6__0211f2ec(void) {
    psz_host_log((u32)(unsigned long)"[GameState 13: ov006 Ending/Credits] EXIT");
    FUN_overlay_6__0211f9dc((u8 *)OV006_PTR(0x021237ecu));
}
