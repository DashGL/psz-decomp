// FUN_02044ef8 - readable. matched: src/arm9/FUN_02044ef8.c
// Loads item/weapon_id.narc (27 .rel tables) into resident BSS weapon lookup tables and destroys the archive.

#include <psz_effect.h>

extern "C" {
extern char g_WeaponIdMountName[];
extern char g_WeaponIdNarcPath[];
extern int DAT_02108e94[];
extern char DAT_0210c390[][WEAPON_CAT_TABLE_BYTES];
extern char DAT_0210a818[];
extern char DAT_02109200[];
extern char DAT_02109344[];
extern char DAT_02109488[];
extern char DAT_02109cb0[];
extern char DAT_021095cc[];
extern char DAT_02109710[];
extern char DAT_02109b24[];
extern char DAT_021090bc[];
extern char DAT_02108d98[];
extern char DAT_02109854[];
extern char DAT_02109f38[];

void WeaponIdDB_Load(void) {
    int i;
    EffectArchiveSlot *archive;
    char *data;
    int j;

    archive = EffectNarc_Alloc();
    if (archive)
        archive = EffectNarc_Ctor(archive, g_WeaponIdMountName);
    if (!archive)
        return;
    if (EffectNarc_LoadSync(archive, g_WeaponIdNarcPath)) {
        for (i = 0, j = 0; j < WEAPON_CAT_TABLE_COUNT; j++, i++) {
            data = EffectRel_ResolveChars(EffectNarc_GetFile(archive, j));
            crt_memcpy(&DAT_02108e94[i], data, 4);
            crt_memcpy(DAT_0210c390[i], data + 4, WEAPON_CAT_TABLE_BYTES);
        }
        crt_memcpy(DAT_0210a818, Rel_ResolveTable(EffectNarc_GetFile(archive, 16)), 1320);
        crt_memcpy(DAT_02109200, Rel_ResolveTable(EffectNarc_GetFile(archive, 17)), 324);
        crt_memcpy(DAT_02109344, Rel_ResolveTable(EffectNarc_GetFile(archive, 18)), 324);
        crt_memcpy(DAT_02109488, Rel_ResolveTable(EffectNarc_GetFile(archive, 19)), 324);
        crt_memcpy(DAT_02109cb0, Rel_ResolveTable(EffectNarc_GetFile(archive, 20)), 648);
        crt_memcpy(DAT_021095cc, Rel_ResolveTable(EffectNarc_GetFile(archive, 21)), 324);
        crt_memcpy(DAT_02109710, Rel_ResolveTable(EffectNarc_GetFile(archive, 22)), 324);
        crt_memcpy(DAT_02109b24, Rel_ResolveTable(EffectNarc_GetFile(archive, 25)), 396);
        crt_memcpy(DAT_021090bc, Rel_ResolveTable(EffectNarc_GetFile(archive, 24)), 324);
        crt_memcpy(DAT_02108d98, Rel_ResolveTable(EffectNarc_GetFile(archive, 23)), 12);
        data = EffectRel_ResolveChars(EffectNarc_GetFile(archive, 26));
        crt_memcpy(DAT_02109854, data, 360);
        crt_memcpy(DAT_02109f38, data + 360, 1080);
    }
    if (archive)
        delete archive;
}
}
