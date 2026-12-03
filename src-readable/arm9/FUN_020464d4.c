// FUN_020464d4 - readable. matched: src/arm9/FUN_020464d4.c
/* Resolve texture and optional palette VRAM offsets from a model slot's texture dictionary by key name. */
#include "psz_game_v9.h"

static inline s32 g9_tex_dict_find(G9TexDictRecord *rec, void *key)
{
    return rec ? G9Dict_FindIndex(rec->tex_dict, key) : -1;
}

static inline u32 *g9_tex_dict_entry(G9TexDictRecord *rec, s32 idx)
{
    return rec ? G9_AS_U32_PTR(G9Dict_GetEntry(rec->tex_dict, idx)) : 0;
}

static inline u16 *g9_pal_dict_entry(G9TexDictRecord *rec, s32 idx)
{
    if (rec && rec->pal_dict_ofs)
        return G9_AS_U16_PTR(G9Dict_GetEntry(G9_PAL_DICT_PTR(rec), idx));
    return 0;
}

s32 TexDict_ResolveVramOffsets(u32 *out_tex_vram, u32 *out_pal_vram, s32 res_idx, void *key, s32 use_alt_bank)
{
    s32 found_idx = -1;
    G9TexDictRecord *tex_rec = 0;
    u16 res_desc[8];
    void *model_mgr;
    G9ResDesc_Init(res_desc);
    G9ResDesc_LoadByIndex(res_desc, res_idx);
    model_mgr = g_G9ModelMgr;
    if (model_mgr) {
        G9ModelSlotEntry *slot = G9_AS_MODEL_SLOT_ENTRY(G9ModelMgr_GetSlotRecord(model_mgr, res_desc[1]));
        if (slot)
            tex_rec = G9_AS_TEX_DICT_REC(slot->tex_record);
    }
    if (tex_rec) {
        u32 *tex_entry;
        found_idx = g9_tex_dict_find(tex_rec, key);
        tex_entry = g9_tex_dict_entry(tex_rec, found_idx);
        if (tex_entry) {
            if (use_alt_bank || ((*tex_entry & G9_TEX_ALT_BANK_BIT) >> 31))
                *out_tex_vram = tex_rec->alt_vram_base;
            else
                *out_tex_vram = tex_rec->primary_vram_base;
            *out_tex_vram = (G9_AS_U16(*out_tex_vram) & G9_VRAM_ADDR_MASK) + *tex_entry;
        }
        if (tex_rec->dict_flags & G9_TEX_HAS_PALETTE_BIT) {
            u16 *pal_entry;
            *out_pal_vram = tex_rec->pal_vram_base;
            pal_entry = g9_pal_dict_entry(tex_rec, found_idx);
            if (pal_entry)
                *out_pal_vram = (G9_AS_U16(*out_pal_vram) & G9_VRAM_ADDR_MASK) + *pal_entry;
        }
    }
    return found_idx;
}
