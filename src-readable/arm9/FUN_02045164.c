// FUN_02045164 - readable. matched: src/arm9/FUN_02045164.c
// Loads item/mag_param.narc (feeding stat table + 12x6x5 growth table) into resident BSS.

#include <psz_effect.h>

extern "C" {
extern char g_MagParamMountName[];
extern char g_MagParamNarcPath[];
extern s8 g_MagFeedStatTable[];
extern s8 g_MagGrowthTable[];

void MagParamDB_Load(void) {
    EffectArchiveSlot *archive = EffectNarc_Alloc();
    char *data;

    if (archive)
        archive = EffectNarc_Ctor(archive, g_MagParamMountName);
    if (archive) {
        if (EffectNarc_LoadSync(archive, g_MagParamNarcPath)) {
            data = EffectRel_ResolveChars(EffectNarc_GetFile(archive, 0));
            crt_memcpy(g_MagFeedStatTable, data, 148);
            crt_memcpy(g_MagGrowthTable, data + 148, 360);
        }
        if (archive)
            delete archive;
    }
}
}
