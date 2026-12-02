// FUN_02083654 - readable. matched: src/arm9/FUN_02083654.c
/* Construct an AreaScene object, bind its vtable, reset state fields, and construct both camera sub-objects. */
#include <psz_gameplay_v3.h>

AreaSceneObj *AreaScene_Ctor(AreaSceneObj *scene)
{
    Gp3_AreaSceneBaseCtor(scene);
    scene->vtable = g_AreaSceneVtbl;
    scene->state_id = AREA_SCENE_STATE_NONE;
    scene->active_flag = 0;
    Gp3_AreaSceneSubACtor(scene->cam_sub_a);
    Gp3_AreaSceneSubBCtor(scene->cam_sub_b);
    return scene;
}
