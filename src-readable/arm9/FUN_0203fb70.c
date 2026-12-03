// FUN_0203fb70 - readable. matched: src/arm9/FUN_0203fb70.c
/* Load enemy asset pack resources (models, textures, animations, and sub-models) from an archive. */
#define FB_SELF_0203FB70
#include "psz_arm9_final_b.h"

void EnemyAssetPack_LoadResources(void *ctx, FbAssetPack *pack)
{
    FbPackHeader *header = FB_PACK_HEADER(FbAssetHeader_Parse(FbArchive_GetEntryByIdx(pack->archive, 0)));
    void *manager;
    int group_idx, item_idx, slot_idx;

    pack->header = header;
    manager = g_FbPlayerMgrPtr;

    for (group_idx = 0; group_idx < 7; group_idx++) {
        FbPackGroupTable *group_tbl = &header->groups[group_idx];
        char *records = group_tbl->records;
        int count = group_tbl->count;

        FB_PACK_GROUP_SLOT(pack, group_idx) = FbHeap_AllocBytes(FB_U32(count) << 2);
        for (item_idx = 0; item_idx < count; item_idx++) {
            FbPackHandlePair *entry = &FB_PACK_GROUP_SLOT(pack, group_idx)[item_idx];
            u32 resource;

            entry->primary_handle = 65535;
            entry->secondary_handle = 0;
            resource = FbArchive_GetEntryByIdx(pack->archive, FB_S8_AT(records, 0));
            if (group_idx == 0)
                entry->primary_handle = FbResMgr_LoadModel(manager, resource, 0);
            else if (group_idx == 1)
                entry->primary_handle = FbResMgr_LoadTexture(manager, resource);
            else if (group_idx == 2)
                entry->primary_handle = FbResMgr_LoadAnim(manager, resource, 0, 0);
            else if (group_idx == 3)
                entry->primary_handle = FbResMgr_LoadAnim(manager, resource, 1, 0);
            else if (group_idx == 4)
                entry->primary_handle = FbResMgr_LoadAnim(manager, resource, 2, 0);
            else if (group_idx == 5)
                entry->primary_handle = FbResMgr_LoadAnim(manager, resource, 3, 0);
            else if (group_idx == 6)
                entry->primary_handle = FbResMgr_LoadAnim(manager, resource, 4, 0);
            records += 4;
        }
    }

    {
        char *records;
        FbPackHandlePair *pairs;
        int count;

        pairs = pack->groups[0];
        records = header->groups[0].records;
        count = header->groups[0].count;
        for (item_idx = 0; item_idx < count; item_idx++, records += 4, pairs++) {
            int tex_idx = FB_S8_AT(records, 1);

            if (tex_idx >= 0)
                FbResMgr_BindTexture(manager, pairs->primary_handle, pack->groups[1][tex_idx].primary_handle);
        }
    }

    pack->sub_entries = FbArray_NewWithCtor(header->sub_count, 20, 0, FbSubModel_Ctor, 0);
    for (item_idx = 0; item_idx < header->sub_count; item_idx++) {
        s8 *spec = FB_PACK_SPEC_AT(header, item_idx);
        FbPackSubEntry *entry = &pack->sub_entries[item_idx];
        void *archive;
        u32 entries[7];
        u16 tex_desc[8];

        entry->has_custom_tex = 0;
        archive = pack->archive;
        for (slot_idx = 0; slot_idx < 7; slot_idx++)
            entries[slot_idx] = 0;
        entries[0] = FbArchive_GetEntryByIdx(archive, spec[0]);
        entries[1] = FbArchive_GetEntryByIdx(archive, spec[1]);
        entries[2] = FbArchive_GetEntryByIdx(archive, spec[2]);
        entries[3] = FbArchive_GetEntryByIdx(archive, spec[3]);
        entries[4] = FbArchive_GetEntryByIdx(archive, spec[4]);
        entries[5] = FbArchive_GetEntryByIdx(archive, spec[5]);
        entries[6] = FbArchive_GetEntryByIdx(archive, spec[6]);
        entry = &pack->sub_entries[item_idx];
        FbSubModel_Load(entry, entries, 0);
        if (spec[7] >= 14 && spec[7] < 149) {
            u16 tex_handle;

            FbTexDesc_Init(tex_desc);
            FbTexDesc_LoadById(tex_desc, spec[7]);
            tex_handle = tex_desc[1];
            entry->tex_handle = tex_handle;
            FbResMgr_BindTexture(manager, entry->model_handle, tex_handle);
            pack->sub_entries[item_idx].has_custom_tex = 1;
        }
    }
}
