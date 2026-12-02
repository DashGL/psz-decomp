// FUN_02050250 - readable. matched: src/arm9/FUN_02050250.c
/* Register all 3D models, textures (bound to models), and animations for each
 * StageObjectRecord in bank->prm_tbl into the global 3D resource manager. */
#include <psz_object.h>

extern void *DAT_02108c84;
extern u32 FUN_02037adc(void *, void *, int);
extern u32 FUN_02037bd0(void *, void *);
extern void FUN_02033f30(void *, u32, u32);
extern u32 FUN_02037c88(void *, void *, int, int);

void StageObjectBank_RegisterAssets(StageObjectBank *bank)
{
    void *res_mgr;
    u32 count;
    StageObjectResHandles *out;

    if (!bank->prm_tbl)
        return;
    res_mgr = DAT_02108c84;
    if (!res_mgr)
        return;
    count = bank->prm_tbl->count;
    bank->count = count;
    if (!count)
        return;
    bank->handles = psz_new_array(count * sizeof(StageObjectResHandles));
    out = bank->handles;
    if (!out)
        return;
    {
        StageObjectRecord *rec = bank->prm_tbl->records;
        u32 i;

        for (i = 0; i < count; i++, out++) {
            u32 j;

            for (j = 0; j < 2; j++) {
                void *res = StageObjectBank_GetModelFile(bank, rec->mdl_indices[j]);
                if (res)
                    out->mdl[j] = FUN_02037adc(res_mgr, res, 0);
                else
                    out->mdl[j] = STAGE_OBJ_HANDLE_NONE;
            }
            for (j = 0; j < 2; j++) {
                void *res = StageObjectBank_GetTextureFile(bank, rec->tex_indices[j]);
                if (res) {
                    out->tex[j] = FUN_02037bd0(res_mgr, res);
                    FUN_02033f30(res_mgr, out->mdl[j], out->tex[j]);
                } else
                    out->tex[j] = STAGE_OBJ_HANDLE_NONE;
            }
            for (j = 0; j < 3; j++) {
                void *res = StageObjectBank_GetModelFile(bank, rec->anim_indices[j]);
                if (res) {
                    if (rec->anim_flags & 1)
                        out->anim[j] = FUN_02037c88(res_mgr, res, 4, 0);
                    else if (rec->anim_flags & 2)
                        out->anim[j] = FUN_02037c88(res_mgr, res, 0, 0);
                } else
                    out->anim[j] = STAGE_OBJ_HANDLE_NONE;
            }
            rec++;
        }
    }
}
