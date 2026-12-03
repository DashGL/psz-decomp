// FUN_020bc7e0 - readable. matched: src/arm9/FUN_020bc7e0.c
/* Construct a 2D UI layout object from a descriptor: init buffers, apply bounds transform, and resolve items. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

UpperLayoutObj *LayoutObj_Ctor(UpperLayoutObj *dst_obj, UpperLayoutDesc *src_desc)
{
    UpperLayoutTransform xf;
    s32 rem_items;
    dst_obj->primary_len = src_desc->primary_len;
    dst_obj->secondary_len = src_desc->secondary_len;
    Layout_InitPrimary(dst_obj->primary_buf, src_desc->primary_src, src_desc->primary_len);
    Layout_InitSecondary(dst_obj->secondary_buf, src_desc->secondary_src, src_desc->secondary_len);
    dst_obj->extra_handle = 0;
    dst_obj->attr_a = src_desc->attr_a;
    dst_obj->attr_b = src_desc->attr_b;
    dst_obj->attr_c = src_desc->attr_c;
    Layout_BuildTransform(&xf, UpperLayoutPair(src_desc->min_x, src_desc->min_y),
                          UpperLayoutPair(src_desc->max_x, src_desc->max_y));
    Layout_ApplyTransform(dst_obj->primary_buf, &xf);
    rem_items = src_desc->item_count;
    if (rem_items) {
        UpperLayoutPair *item_ptr = src_desc->items;
        while (rem_items) {
            s32 item_kind = item_ptr->first;
            rem_items--;
            if (item_kind == 0)
                dst_obj->extra_handle = Layout_CreateExtraHandle(item_ptr->second);
            item_ptr++;
        }
    }
    return dst_obj;
}

#ifdef __cplusplus
}
#endif
