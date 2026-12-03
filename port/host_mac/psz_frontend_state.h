/* Shared read-only Frontend UI state snapshot for Phantasy Star Zero Single-Screen mode.
 *
 * Populated inside the game module (port/shim/gamestate_entries.c) directly from live
 * ov000 (Title), ov014 (Select File / Mode Select), ov011 (Create Character), and
 * SaveManager RAM, and read by all host frontends (macOS/Windows/Linux SDL2, Web HTML5,
 * Android, and PS Vita) so the custom psz-godot-style single-screen UI stays 100% synced
 * with the authoritative decompiled game engine.
 *
 * Fixed 32-bit little-endian layout (no pointers) for zero-copy C & WebAssembly DataView access.
 */
#ifndef PSZ_FRONTEND_STATE_H
#define PSZ_FRONTEND_STATE_H

#ifdef PSZ_PORT_HOST_API_H
typedef s32 psz_i32_t;
typedef u32 psz_u32_t;
#else
#include <stdint.h>
typedef int32_t psz_i32_t;
typedef uint32_t psz_u32_t;
#endif

typedef struct {
    psz_i32_t occupied;      /* 1 if slot has a saved character */
    psz_i32_t class_id;      /* 0..13 (HUmar..RAcaseal) */
    psz_i32_t level;         /* 1..100 */
    psz_i32_t playtime_sec;  /* raw playtime word from save record */
    psz_i32_t meseta;        /* meseta (populated for active slot / preview) */
    char      name[16];      /* UTF-8/ASCII NUL-terminated character name */
} PszFrontendSlot;           /* 36 bytes */

typedef struct {
    psz_i32_t gs;            /* Live GameState: 0=Title, 1=City/Field, 3=ov014, 9=ov011, 12=Event, 14=Logos */
    psz_i32_t page_id;       /* ov014: 0=SelectFile, 1=DeleteConfirm, 2=SelectMode; ov011: 0=Race/Class, 1=Customize, 2=Name, 3=Confirm */
    psz_i32_t cursor;        /* Primary list cursor (ov014 row 0..4, ov011 Page 0 sel, Page 1 row 0..6, Page 3 choice) */
    psz_i32_t sub_cursor;    /* ov011 Page 0: in_cls (0=Race, 1=Human, 2=CAST, 3=Newman); ov014 Page 1: substate */
    psz_i32_t item_count;    /* Number of selectable items in current list */
    psz_i32_t active_slot;   /* SaveManager active character slot 0..2 (-1 if none) */
    psz_i32_t dressing_room; /* 1 if ov011 is in Dressing Room edit mode */
    psz_i32_t can_input;     /* 1 if current menu page is settled and accepting input */
    /* Live ov011 Character Creation / Dressing Room appearance (GS == 9) */
    psz_i32_t cc_class_id;   /* 0..13 (settings[36]) */
    psz_i32_t cc_head;       /* 0..2  (settings[37]) */
    psz_i32_t cc_hair_col;   /* 0..1  (settings[38]) */
    psz_i32_t cc_skin;       /* 0..1  (settings[39]) */
    psz_i32_t cc_costume;    /* 0..3  (settings[40]) */
    psz_i32_t cc_voice;      /* 0..7  (resolved voice index) */
    psz_i32_t cc_mag_col;    /* 0..3  (settings[44]) */
    psz_i32_t frame_tick;    /* Monotonic frame counter for blinking prompts */
    char      cc_name[16];   /* Live character name from ov011 */
    PszFrontendSlot slots[3]; /* 3 * 36 = 108 bytes */
    /* Live Gameplay HUD state (GS == 1: Story & Multi-Mode) — offsets 188..219 */
    psz_i32_t hud_id;        /* FUN_02072af0()[2]: 0=Field/City HUD, 1=Start Menu, 2..18=Submenus (-1=none) */
    psz_i32_t play_lv;       /* Live player level */
    psz_i32_t play_hp;       /* Live current HP */
    psz_i32_t play_max_hp;   /* Live max HP */
    psz_i32_t play_pp;       /* Live current PP */
    psz_i32_t play_max_pp;   /* Live max PP */
    psz_i32_t play_pb;       /* Live Photon Blast gauge (0..100) */
    psz_i32_t play_meseta;   /* Live Meseta */
} PszFrontendUiState;        /* 188 + 32 = 220 bytes */

/* Class ID 0..13 metadata (exact NTR-C24E retail ROM ordering) */
static const char *const k_psz_class_names[14] = {
    "HUmar", "HUmarl", "RAmar", "RAmarl", "FOmar", "FOmarl",
    "HUnewm", "HUnewearl", "FOnewm", "FOnewearl",
    "HUcast", "HUcaseal", "RAcast", "RAcaseal"
};

static const char *const k_psz_class_race[14] = {
    "Human", "Human", "Human", "Human", "Human", "Human",
    "Newman", "Newman", "Newman", "Newman",
    "CAST", "CAST", "CAST", "CAST"
};

static const char *const k_psz_class_arch[14] = {
    "Male Hunter", "Female Hunter", "Male Ranger", "Female Ranger", "Male Force", "Female Force",
    "Male Hunter", "Female Hunter", "Male Force", "Female Force",
    "Male Hunter", "Female Hunter", "Male Ranger", "Female Ranger"
};

/* ov011 Page 0 race selection order (0=Human, 1=CAST, 2=Newman) */
static const char *const k_psz_race_names[3] = {
    "Human", "CAST", "Newman"
};

static const char *const k_psz_race_desc[3] = {
    "Well-balanced pioneers adaptable to Hunter, Ranger, or Force.",
    "Artificial life forms with HP auto-recovery and tactical traps.",
    "Lunar specialists with PP auto-recovery and high Technique power."
};

static const char *const k_psz_race_perk[3] = {
    "6 Classes  |  Material Cap: 100  |  Balanced Stats & Techniques",
    "4 Classes  |  Material Cap: 80   |  HP Regen & Traps, No Techs",
    "4 Classes  |  Material Cap: 80   |  PP Regen & High EVP / MST"
};

static const int k_psz_race_class_cnt[3] = { 6, 4, 4 };
static const int k_psz_race_classes[3][6] = {
    { 0, 1, 2, 3, 4, 5 },       /* Human */
    { 10, 11, 12, 13, -1, -1 }, /* CAST */
    { 6, 7, 8, 9, -1, -1 }      /* Newman */
};

static inline const char *psz_class_name_safe(int cid) {
    return (cid >= 0 && cid < 14) ? k_psz_class_names[cid] : "Hunter";
}

static inline const char *psz_class_race_safe(int cid) {
    return (cid >= 0 && cid < 14) ? k_psz_class_race[cid] : "Human";
}

static inline const char *psz_class_arch_safe(int cid) {
    return (cid >= 0 && cid < 14) ? k_psz_class_arch[cid] : "Hunter";
}

/* Single-Screen Controlled Scene Modes (shared across Desktop SDL2, Web HTML5, Android, Vita) */
enum {
    PSZ_SCENE_NORMAL     = 0, /* Standard widescreen 3D + centered 2D + anti-magenta wing clamp */
    PSZ_SCENE_SPLASH     = 1, /* GS14 SEGA/Sonic Team/CRIWARE: pure white edge-to-edge splash backdrop */
    PSZ_SCENE_TITLE      = 2, /* GS0 Title: full-bleed celestial night sky + live 3D clouds & pillar */
    PSZ_SCENE_STUDIO_3D  = 3, /* GS3/GS9 3D showcase: full-bleed icy-blue PSZ studio + right-shifted 3D char */
    PSZ_SCENE_STUDIO_ART = 4, /* GS9 p0 Race/Class: full-bleed icy-blue PSZ studio + right-framed race art */
    PSZ_SCENE_VN         = 5  /* GS12 Story Events / VN Cutscenes: widescreen letterbox + full-bleed VN bg */
};

static inline int psz_is_ds_magenta_key(psz_u32_t argb) {
    psz_u32_t r = (argb >> 16) & 0xffu;
    psz_u32_t g = (argb >> 8) & 0xffu;
    psz_u32_t b = argb & 0xffu;
    return (r >= 210u && g <= 40u && b >= 180u);
}

static inline int psz_select_single_scene_mode(int single_mode, int single_swapped,
                                               int gs, int page_id) {
    if (!single_mode || single_swapped) return PSZ_SCENE_NORMAL;
    if (gs == 14) return PSZ_SCENE_SPLASH;
    if (gs == 0)  return PSZ_SCENE_TITLE;
    if (gs == 12) return PSZ_SCENE_VN;
    if (gs == 3 && (page_id == 0 || page_id == 1 || page_id == 2)) return PSZ_SCENE_STUDIO_3D;
    if (gs == 9) {
        if (page_id == 0) return PSZ_SCENE_STUDIO_ART;
        if (page_id == 1 || page_id == 3) return PSZ_SCENE_STUDIO_3D;
    }
    return PSZ_SCENE_NORMAL;
}

static inline float psz_scene_3d_shift_x(int scene_mode) {
    return (scene_mode == PSZ_SCENE_STUDIO_3D) ? 0.19f : 0.0f;
}

/* Procedural icy-blue PSZ studio backdrop pixel (ARGB8888) matching psz-godot-port sky studio */
static inline psz_u32_t psz_studio_bg_pixel(int hx, int hy, int w, int h, int starry) {
    int t = (h > 1) ? ((hy * 255) / (h - 1)) : 0;
    int r, g, b;
    if (starry) {
        /* Deep celestial twilight gradient for Title (GS0) */
        r = 6 + (t * 22) / 255;
        g = 12 + (t * 40) / 255;
        b = 32 + (t * 72) / 255;
        if (t > 185) {
            int ht = t - 185;
            r += (ht * 24) / 70;
            g += (ht * 42) / 70;
            b += (ht * 48) / 70;
        }
    } else {
        /* Crisp pale icy-blue studio sky (psz_menu_backdrop.png palette) + soft right showcase spotlight */
        r = 128 + (t * 92) / 255;
        g = 178 + (t * 64) / 255;
        b = 224 + (t * 28) / 255;
        /* Soft studio pedestal horizon in lower 22% */
        if (t > 198) {
            int ft = t - 198;
            r -= (ft * 28) / 57;
            g -= (ft * 20) / 57;
            b -= (ft * 8) / 57;
        }
        /* Subtle warm-bright studio spotlight centered on right character showcase (x ~ 71%, y ~ 48%) */
        int cx = (w * 71) / 100;
        int cy = (h * 48) / 100;
        int dx = (hx - cx) * 256 / (w > 0 ? w : 1);
        int dy = (hy - cy) * 256 / (h > 0 ? h : 1);
        int d2 = dx * dx + dy * dy;
        if (d2 < 6400) {
            int boost = ((6400 - d2) * 26) / 6400;
            r += boost; g += boost; b += boost;
        }
        /* Subtle PSZ horizontal scanline texture */
        if ((hy & 3) == 0) { r -= 4; g -= 3; b -= 2; }
    }
    if (r < 0) r = 0; else if (r > 255) r = 255;
    if (g < 0) g = 0; else if (g > 255) g = 255;
    if (b < 0) b = 0; else if (b > 255) b = 255;
    return 0xff000000u | ((psz_u32_t)r << 16) | ((psz_u32_t)g << 8) | (psz_u32_t)b;
}

#endif /* PSZ_FRONTEND_STATE_H */
