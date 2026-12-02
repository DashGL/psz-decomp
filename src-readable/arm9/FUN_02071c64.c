// FUN_02071c64 - readable. matched: src/arm9/FUN_02071c64.c
/* Map a decimal digit and popup kind to its HUD sprite glyph index. */
#include <psz_action_ui.h>

u16 DamagePopup_MapDigitGlyph(DamagePopupMgr *mgr, const u32 *popup_kind, int digit_val)
{
    switch (*popup_kind) {
    case 1:
    case 3:
        return digit_val + DAMAGE_GLYPH_BASE_CRIT;
    case 0:
        return digit_val + DAMAGE_GLYPH_BASE_NORMAL;
    case 8:
        return digit_val + DAMAGE_GLYPH_BASE_HEAL;
    case 9:
        return digit_val + DAMAGE_GLYPH_BASE_TECH;
    case 10:
        return digit_val + DAMAGE_GLYPH_BASE_SPECIAL;
    default:
        return digit_val;
    }
}
