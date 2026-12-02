// FUN_02050148 - readable. matched: src/arm9/FUN_02050148.c
/* Load a StageObjectBank: open object/%s_mdl.narc, object/%s_tex.narc, and
 * object/%s_prm.rel, then register all 3D models/textures/animations. */
#include <psz_object.h>

#define g_ObjMdlMountNames G_020F9314
#define g_ObjTexMountNames G_020F9320
#define kObjMdlPathFmt     G_020F9364
#define kObjTexPathFmt     G_020F9378
#define kObjPrmPathFmt     G_020F938C
extern const char *G_020F9314[3];
extern const char *G_020F9320[3];
extern const char G_020F9364[];
extern const char G_020F9378[];
extern const char G_020F938C[];

void StageObjectBank_Load(StageObjectBank *bank, const char *asset_name, int bank_type)
{
    char path[64];
    u32 prm_size;
    NARCArchive *arc;

    if (bank_type < 0 || bank_type >= STAGE_OBJ_BANK_COUNT)
        return;
    arc = psz_new(sizeof(NARCArchive));
    if (arc)
        arc = NARC_Ctor(arc, g_ObjMdlMountNames[bank_type], 0);
    bank->mdl_narc = arc;
    arc = psz_new(sizeof(NARCArchive));
    if (arc)
        arc = NARC_Ctor(arc, g_ObjTexMountNames[bank_type], 0);
    bank->tex_narc = arc;
    if (bank->mdl_narc) {
        crt_snprintf(path, sizeof(path), kObjMdlPathFmt, asset_name);
        NARC_LoadSync(bank->mdl_narc, path, 0);
    }
    if (bank->tex_narc) {
        crt_snprintf(path, sizeof(path), kObjTexPathFmt, asset_name);
        NARC_LoadSync(bank->tex_narc, path, 0);
    }
    prm_size = 0;
    crt_snprintf(path, sizeof(path), kObjPrmPathFmt, asset_name);
    bank->prm_raw_buf = File_LoadAligned(path, &prm_size, 16);
    bank->prm_tbl = Rel_ResolveTable(bank->prm_raw_buf);
    StageObjectBank_RegisterAssets(bank);
}
