// FUN_020a57a0 - readable. matched: src/arm9/FUN_020a57a0.c
/* Copy all fields of a 20-byte HUD dialog entry and return the destination pointer. */
#include <psz_hud_sys.h>

HudDialogEntry *HudDialogEntry_Copy(HudDialogEntry *dst_entry, const HudDialogEntry *src_entry)
{
    dst_entry->field_a = src_entry->field_a;
    dst_entry->field_b = src_entry->field_b;
    dst_entry->field_c = src_entry->field_c;
    dst_entry->field_d = src_entry->field_d;
    dst_entry->word_a = src_entry->word_a;
    dst_entry->word_b = src_entry->word_b;
    dst_entry->signed_a = src_entry->signed_a;
    dst_entry->unsigned_b = src_entry->unsigned_b;
    dst_entry->signed_c = src_entry->signed_c;
    dst_entry->signed_d = src_entry->signed_d;
    dst_entry->word_c = src_entry->word_c;
    return dst_entry;
}
