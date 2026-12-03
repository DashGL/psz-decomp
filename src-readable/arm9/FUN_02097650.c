// FUN_02097650 - readable. matched: src/arm9/FUN_02097650.c
/* Test whether a field actor exceeds the distance threshold and lies outside the active camera's view frustum. */
#include "psz_game_v10.h"

int FieldActor_IsOutsideCameraFrustum(G10CullActor *actor)
{
    VecFx32 point, player, eye, delta, direction, diff, src, target, copy;
    int len_a, len_b, thresh1, thresh2, first, near_val, cos_val, second, limit, squared, thresh;
    VecFx32 *diff_ptr;

    if (!(G10_CullInitFlags[1] & 1)) {
        G10_CullThreshUnk[1] = 0xc000;
        G10_CullInitFlags[1] |= 1;
    }
    if (G10_ActorIsVisibleKind(actor->actor_id, 1)) {
        point = actor->pos;
        G10_ActorGetWorldPos(G10_LocalPlayerGetId(), &player);
        G10_Vec3Sub(&diff, &point, &player);
        diff_ptr = G10_VEC_PTR_BARRIER(diff);
        squared = G10_FX_MUL_ROUND(diff_ptr->z, diff_ptr->z) +
                  (G10_FX_MUL_ROUND(diff_ptr->x, diff_ptr->x) +
                   G10_FX_MUL_ROUND(diff_ptr->y, diff_ptr->y));
        if (actor->actor_kind != 4) {
            G10_FxMulOut(&thresh1, G10_CullThreshDefault, G10_CullThreshDefault);
            thresh = thresh1;
        } else {
            G10_FxMulOut(&thresh2, G10_CullThreshDat, G10_CullThreshDat);
            thresh = thresh2;
        }
        {
            int far_enough = !(squared <= thresh);
            if (G10_NOT_ZERO(far_enough)) {
                if (G10_CamMgrUnk) {
                    G10CameraObj *camera = G10_CamMgrUnk->cameras[G10_CamMgrUnk->active_idx];
                    if (camera) {
                        G10CamFrustumParams *frustum = G10_CAM_FRUSTUM_PARAMS(camera);
                        src = camera->eye;
                        vec3_copy(&eye, &src);
                        G10_Vec3Sub(&delta, &point, &eye);
                        copy = camera->target;
                        vec3_copy(&target, &copy);
                        G10_Vec3Sub(&direction, &target, &eye);
                        if (frustum) {
                            int dot = VEC_DotProduct(&delta, &direction);
                            int in_view;
                            len_a = VEC_Mag(&delta);
                            len_b = VEC_Mag(&direction);
                            near_val = frustum->near_plane;
                            in_view = 0;
                            G10_FxMulOut(&first, &near_val, &len_b);
                            {
                                int behind_near = !(dot > first);
                                if (G10_NOT_ZERO(behind_near)) {
                                    cos_val = frustum->cos_fov;
                                    G10_FxMulOut(&second, &cos_val, &len_b);
                                    G10_FxMulOut(&limit, &second, &len_a);
                                    {
                                        int inside_cone = !(dot < limit);
                                        if (G10_NOT_ZERO(inside_cone))
                                            in_view = 1;
                                    }
                                }
                            }
                            if (in_view)
                                return 0;
                        }
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
