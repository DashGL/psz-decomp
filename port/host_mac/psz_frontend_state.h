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
#else
#include <stdint.h>
typedef int32_t psz_i32_t;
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
} PszFrontendUiState;        /* 64 + 16 + 108 = 188 bytes */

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

#endif /* PSZ_FRONTEND_STATE_H */
