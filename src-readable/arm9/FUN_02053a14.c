// FUN_02053a14 - readable. matched: src/arm9/FUN_02053a14.c
/* Parse up to 16 trailing 802.11 TLV elements from a scanned WMBssDesc beacon descriptor. */
#include "psz_nitro_arm_v5.h"

WMOtherElements WM_GetOtherElements(const WMBssDescHdr *bss_desc)
{
    WMOtherElements elements;
    const u8 *cursor;
    u8 max_bytes;
    s32 idx = 0;
    u8 consumed;
    if (bss_desc->game_info_length) {
        elements.count = 0;
        return elements;
    }
    elements.count = N5_U8(bss_desc->other_element_count);
    if (elements.count == 0)
        return elements;
    if (elements.count > WM_OTHER_ELEMENTS_MAX)
        elements.count = WM_OTHER_ELEMENTS_MAX;
    consumed = 0;
    cursor = WM_BSS_DESC_TAIL(bss_desc);
    max_bytes = N5_U8((bss_desc->length << 1) - WM_BSS_DESC_FIXED_BYTES);
    for (idx = 0; idx < elements.count; idx++) {
        u8 step;
        elements.element[idx].id = cursor[0];
        elements.element[idx].length = cursor[1];
        elements.element[idx].body = cursor + 2;
        step = N5_U8(elements.element[idx].length + 2);
        consumed = N5_U8(consumed + step);
        if (consumed > max_bytes) {
            elements.count = 0;
            return elements;
        }
        cursor += step;
    }
    return elements;
}
