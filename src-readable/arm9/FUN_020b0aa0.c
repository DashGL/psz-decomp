// FUN_020b0aa0 - readable. matched: src/arm9/FUN_020b0aa0.c
/* Create a skill effect's 3D render instance, bind its animations, and spawn its timed sub-effect for kind 4. */
#include "psz_game_v8.h"

void SkillFxActor_BindModel(G8SkillFxActor *fx)
{
    G8RenderSceneMgr *scene = g_G8RenderSceneMgr;
    void *model_bank = g_G8SkillModelBank;
    void *owner_actor = G8PartyActor_FindById(fx->owner_id);
    G8SkillRenderInst *inst;
    if (!scene || !model_bank || !owner_actor)
        return;
    fx->model_desc = G8SkillBank_GetModelDesc(model_bank, fx->model_slot_idx);
    if (!fx->model_desc)
        return;
    inst = G8Scene_CreateRenderInst(scene, fx->model_desc->model_id, 2, 0xffff);
    fx->render_inst = inst;
    if (!inst)
        return;
    inst->render_flags &= ~1u;
    if (fx->skill_kind == G8_SKILL_FX_KIND_4) {
        if (G8Actor_GetClassKind(owner_actor) != G8_SKILL_OWNER_STATE_4) {
            G8Scene_PlayAnimOnce(scene, fx->render_inst, fx->model_desc->anim_b_id);
            fx->alt_anim_flag = 1;
            return;
        }
        G8Scene_PlayAnimOnce(scene, fx->render_inst, fx->model_desc->anim_a_id);
        fx->sub_fx = G8SkillFx_SpawnSubFx(fx, 0x84, &fx->spawn_pos, FX32_ONE);
        if (fx->sub_fx) {
            fx->sub_fx->lifetime = G8_SKILL_SPAWN_LIFETIME;
            G8SubFx_SetCallback(fx->sub_fx, G8_AS_VOID_PTR(G8SkillFx_OnSubFxDone), fx, 0);
        }
        fx->alt_anim_flag = 0;
        return;
    }
    G8Scene_PlayAnimOnce(scene, fx->render_inst, fx->model_desc->anim_b_id);
    G8Scene_PlayAnimLoop(scene, fx->render_inst, fx->model_desc->anim_a_id, 0xffff);
}
