// FUN_020ba440 - readable. matched: src/arm9/FUN_020ba440.c
/* Validate DSIF/NOF0 headers, apply in-place pointer relocations, and return the root table. */
#include <psz_engine_v4.h>

void *RelFile_RelocateInPlace(RelFileHeader *hdr)
{
    RelDataHeader *data_hdr;
    RelNof0Header *nof0_hdr;
    s32 entry_count;

    if (!hdr)
        return 0;
    if (hdr->magic != REL_MAGIC_DSIF)
        return 0;
    data_hdr = ENG4_TO_PTR(ENG4_PTR_ADD_BYTES(hdr, hdr->data_offset));
    nof0_hdr = ENG4_TO_PTR(ENG4_PTR_ADD_BYTES(hdr, hdr->reloc_offset));
    if (nof0_hdr->magic != REL_MAGIC_NOF0)
        return 0;
    entry_count = nof0_hdr->entry_count;
    {
        u32 *entry_ptr = nof0_hdr->entries;
        s32 idx;

        for (idx = 0; idx < entry_count; idx++) {
            u32 rel_off = *entry_ptr;

            entry_ptr++;
            ENG4_RELOC_ADD_BASE(data_hdr, rel_off);
        }
    }
    return ENG4_PTR_ADD_BYTES(data_hdr, data_hdr->root_offset);
}
