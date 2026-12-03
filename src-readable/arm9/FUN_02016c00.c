// FUN_02016c00 - readable. matched: src/arm9/FUN_02016c00.c
/* Map a character code to its glyph index inside a font CMAP block (direct, table, or binary scan). */
#include <psz_sdk_arm_v3.h>

u32 NNSi_G2dFontFindGlyphIndex(NnsV3G2dFontCMap *cmap, u32 char_code)
{
    u32 glyph_idx = NNS_V3_G2D_FONT_GLYPH_INVALID;
    u32 method = cmap->mapping_method;

    switch (method) {
    case NNS_V3_G2D_FONT_CMAP_DIRECT:
        glyph_idx = SDK_V3_U16((char_code - cmap->code_begin) + cmap->map_info[0]);
        break;
    case NNS_V3_G2D_FONT_CMAP_TABLE:
        glyph_idx = cmap->map_info[char_code - cmap->code_begin];
        break;
    case NNS_V3_G2D_FONT_CMAP_SCAN: {
        NnsV3G2dFontCMapScanEntry *lo = NNS_V3_CMAP_SCAN_ENTRIES(cmap);
        NnsV3G2dFontCMapScanEntry *hi = lo + (cmap->map_info[0] - 1u);
        while (lo <= hi) {
            NnsV3G2dFontCMapScanEntry *mid = NNS_V3_CMAP_SCAN_MID(lo, hi);
            u32 key = mid->code;
            if (key < char_code)
                lo = mid + 1;
            else if (char_code < key)
                hi = mid - 1;
            else {
                glyph_idx = mid->glyph_index;
                break;
            }
        }
        break;
    }
    }
    return glyph_idx;
}
