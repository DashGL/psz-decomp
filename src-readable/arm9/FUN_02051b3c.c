// FUN_02051b3c - readable. matched: src/arm9/FUN_02051b3c.c
/* Collect up to 32 (entry_id, active_flag) pairs matching a group kind for an animation set. */
#include <psz_gameplay_v4.h>

s32 AnimGroup_CollectEntriesByKind(AnimGroupTable *table, s32 set_idx, s32 kind, AnimMatchedPair *out_pairs)
{
    s32 matched = 0;

    if (set_idx >= 0 && set_idx < *table->header_count) {
        AnimSetHeader *hdr = &table->headers[set_idx];
        s32 group_cnt = hdr->group_count;

        if (group_cnt > 0) {
            AnimGroupRec *grp = &table->groups[hdr->first_group];
            AnimGroupRec *grp_end = grp + group_cnt;

            for (; grp < grp_end; grp++) {
                s32 entry_cnt = grp->entry_count;

                if (entry_cnt > 0 && grp->kind == kind) {
                    AnimEntryRec *ent = &table->entries[grp->first_entry];
                    AnimEntryRec *ent_end = ent + entry_cnt;

                    for (; ent < ent_end; ent++) {
                        out_pairs[matched].entry_id = ent->entry_id;
                        out_pairs[matched].is_flagged = GP4_BIT_BOOL(ent->flags, ANIM_ENTRY_FLAG_ACTIVE);
                        if (++matched >= ANIM_COLLECT_MAX_RESULTS)
                            return matched;
                    }
                }
            }
        }
    }
    return matched;
}
