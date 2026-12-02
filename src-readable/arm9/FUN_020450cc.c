// FUN_020450cc - readable. matched: src/arm9/FUN_020450cc.c
// Loads item/effect_id.narc (index, metadata, and class tables for 149 effects) into resident BSS.

#include <psz_effect.h>

extern "C" {
extern char g_EffectIdMountName[];
extern char g_EffectIdNarcPath[];
extern EffectIndexRow g_EffectIndexTable[];
extern EffectMetaEntry g_EffectMetaTable[];
extern u8 g_EffectClassTable[];

void EffectIdDB_Load(void) {
    EffectArchiveSlot *archive = EffectNarc_Alloc();
    void *data;

    if (archive)
        archive = EffectNarc_Ctor(archive, g_EffectIdMountName);
    if (archive) {
        if (EffectNarc_LoadSync(archive, g_EffectIdNarcPath)) {
            data = Rel_ResolveTable(EffectNarc_GetFile(archive, 1));
            crt_memcpy(g_EffectIndexTable, data, 0x826);
            data = Rel_ResolveTable(EffectNarc_GetFile(archive, 2));
            crt_memcpy(g_EffectMetaTable, data, 0x4a8);
            data = Rel_ResolveTable(EffectNarc_GetFile(archive, 0));
            crt_memcpy(g_EffectClassTable, data, 0x600);
        }
        if (archive)
            delete archive;
    }
}
}
