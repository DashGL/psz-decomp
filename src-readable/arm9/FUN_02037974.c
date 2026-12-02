// FUN_02037974 - readable. matched: src/arm9/FUN_02037974.c
/* Acquire a reference on a resource animation slot, resolving its payload on the first reference. */
#include <psz_stage_v4.h>

s32 ResAnimSlot_Acquire(ResAnimSlotV4 *slot, void *archive_ptr, u32 anim_res_id, u32 kind_val, u32 sub_idx)
{
    if (archive_ptr) {
        if (!slot->ref_count) {
            slot->anim_data = ResAnim_ResolveDataV4(archive_ptr, sub_idx);
            slot->archive = archive_ptr;
            slot->res_id = anim_res_id;
            slot->sub_index = sub_idx;
            slot->kind = kind_val;
            ++slot->ref_count;
            return 1;
        }
        ++slot->ref_count;
        return 1;
    }
    return 0;
}
