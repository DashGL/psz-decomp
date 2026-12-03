// FUN_0209ca8c - readable. matched: src/arm9/FUN_0209ca8c.c
/* Format a full item display name including optional weapon prefix and grind or stack-count suffix. */
#include <psz_ui_v7.h>

s32 ItemName_FormatFull(char *out_name, ItemNameRaw *item)
{
    char base_name[ITEM_NAME_BASE_CAP];
    char grind_buf[3];
    char stack_buf[3];

    if (!g_ItemTextBank)
        return 0;

    if (ItemName_LookupBase(base_name, item)) {
        s32 attr_val;

        out_name[0] = 0;
        switch (item->category) {
        case ITEM_CAT_WEAPON:
            if (item->sub_kind == ITEM_SUB_NO_PREFIX)
                break;
            attr_val = UIV7_EXTRACT_U5_AT13(item->word2);
            if (item->rarity_flags != 3 && attr_val > 0)
                TextBank_ReadEntry(g_ItemTextBank, out_name, ITEM_NAME_BASE_CAP, ITEM_NAME_PREFIX_TABLE_ID, attr_val - 1);
            /* fallthrough */
        case ITEM_CAT_ARMOR:
            PSZ_StrCatControl1(UIV7_AS_PTR(s8, out_name), UIV7_AS_PTR(const s8, base_name), ITEM_NAME_FULL_CAP);
            attr_val = UIV7_EXTRACT_U7_AT25(item->word1);
            if (attr_val > 0 && attr_val <= ITEM_NAME_MAX_GRIND) {
                char *fmt_str = UIV7_VOLATILE_CSTR(g_ItemGrindFmt);
                TextFmt_FormatNumber(grind_buf, attr_val);
                TextFmt_Printf(out_name, ITEM_NAME_FULL_CAP, fmt_str, out_name, grind_buf);
            }
            return 1;
        case ITEM_CAT_SPECIAL_STACK:
            if (item->sub_kind != 1)
                break;
            attr_val = UIV7_EXTRACT_U8_AT14(item->word1);
            {
                char *fmt_str = UIV7_VOLATILE_CSTR(g_ItemCountFmt);
                TextFmt_FormatNumber(stack_buf, attr_val);
                TextFmt_Printf(out_name, ITEM_NAME_FULL_CAP, fmt_str, base_name, stack_buf);
            }
            return 1;
        }
        PSZ_StrCatControl1(UIV7_AS_PTR(s8, out_name), UIV7_AS_PTR(const s8, base_name), ITEM_NAME_FULL_CAP);
        return 1;
    }
    return 0;
}
