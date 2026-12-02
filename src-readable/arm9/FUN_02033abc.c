// FUN_02033abc - readable. matched: src/arm9/FUN_02033abc.c
/* Allocate, initialize, and append an extended scene render object to the resource model slot host. */
#include <psz_stage_v4.h>

void *ResModelSlot_AllocSceneRenderEx(ResModelSlotHostV4 *host, void *arg_a, void *arg_b, void *arg_c)
{
    void *render_obj = psz_new(STAGE_SCENE_RENDER_EX_SIZE);
    if (render_obj)
        render_obj = SceneRenderObj_CreateExV4(render_obj, host->res_handle, host->model_data, host->model_id, arg_c, arg_a, arg_b);
    if (render_obj) {
        StageNodeList_AppendV4(host, render_obj);
        return render_obj;
    }
    return 0;
}
