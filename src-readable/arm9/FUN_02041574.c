// FUN_02041574 - readable. matched: src/arm9/FUN_02041574.c
// Loads a room's land NARC (/lnd/{md,ta,pr,cl}), spawn-set .rel, field effects, and skybox backdrop.

#include <psz_scene.h>

extern const char *g_SceneMountNames[];
extern const char g_LndParamEntry[];
extern const char g_LndCollisionEntry[];

void SceneLandManager_LoadRoom(SceneLandManager *mgr, const AreaKey *area_key) {
    AreaKey norm_key;
    NARCArchive *arc = psz_new(sizeof(*arc));
    SceneLandParam *param;

    if (arc)
        arc = NARC_Ctor(arc, g_SceneMountNames[1], 0);
    mgr->land_narc = arc;
    if (arc) {
        SceneLand_NormalizeAreaKey(&norm_key, area_key);
        SceneLandManager_LoadLandFiles(mgr, &norm_key);
        SceneLandManager_RegisterLand(mgr);
        mgr->land_param = Rel_ResolveTable(NARC_GetFileByName(mgr->land_narc, g_LndParamEntry));
        mgr->land_collision = Rel_ResolveTable(NARC_GetFileByName(mgr->land_narc, g_LndCollisionEntry));
        SceneLandManager_LoadSpawnSet(mgr, area_key);
        param = mgr->land_param;
        if (param)
            FieldEffectMgr_Request(FieldEffectMgr_GetInstance(), param->field_effect_id);
        SceneLandManager_LoadBackdrop(mgr, mgr->land_param);
    }
}
