// FUN_02041ca0 - readable. matched: src/arm9/FUN_02041ca0.c
/* Construct an extended render model (variant A), allocating per-node matrix buffers when available. */
#include <psz_game_v6.h>

G6RenderModelEx *RenderModelEx_CtorA(G6RenderModelEx *model, void *res_data, u32 load_arg,
                                u32 user_param, u16 res_id, u32 extra_arg)
{
    G6Mat43Raw bounds_m43;
    G6Mat33Raw bounds_m33;
    s32 slot_idx;

    RenderModel_BaseCtor(model, res_data, load_arg, res_id, extra_arg);
    model->vtable = g_RenderModelExVtbl;
    model->anim_scale = G6_FX32_ONE;
    model->anim_state = 0;
    model->node_count = 0;
    model->anim_flags = 0;
    model->state_a = 0;
    model->state_b = 0;
    model->mtx43_buf = 0;
    model->mtx33_buf = 0;
    model->state_c = 0;
    model->user_param = user_param;
    model->state_d = 0;
    model->state_e = 0;
    model->state_f = 0;
    MTX_Identity33_(&model->basis_mtx);
    if (ModelRes_TryInitBounds(model->render_obj, &bounds_m43, &bounds_m33, 0) == 1) {
        model->node_count = model->model_res->node_count;
        model->mtx43_buf = psz_alloc_align(G6_MTX43_BYTE_STRIDE * model->node_count, G6_MTX_BUF_ALIGN);
        model->mtx33_buf = psz_alloc_align(G6_MTX33_BYTE_STRIDE * model->node_count, G6_MTX_BUF_ALIGN);
        model->render_flags |= 2u;
    }
    for (slot_idx = 0; slot_idx < G6_RENDER_ANIM_SLOT_COUNT; slot_idx++)
        model->anim_slots[slot_idx] = 0;
    return model;
}
