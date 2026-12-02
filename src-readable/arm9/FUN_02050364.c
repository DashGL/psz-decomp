// FUN_02050364 - readable. matched: src/arm9/FUN_02050364.c
/* Unregister all 3D animation, texture, and model handles in a StageObjectBank
 * and free its handle table. */
#include <psz_object.h>

extern void *data_02108c84[];
extern int FUN_02037d20(void *, u32);
extern void FUN_02033fcc(void *, u32);
extern int FUN_02037c5c(void *, u32);
extern int FUN_02037b88(void *, u32);

void StageObjectBank_UnregisterAssets(StageObjectBank *bank)
{
    StageObjectResHandles *entry = bank->handles;

    if (entry) {
        void *res_mgr = *data_02108c84;
        if (res_mgr) {
            u32 count = bank->count;
            u32 i;
            u32 j;

            for (i = 0; i < count; i++, entry++) {
                for (j = 0; j < 3; j++) {
                    if (FUN_02037d20(res_mgr, entry->anim[j]))
                        entry->anim[j] = STAGE_OBJ_HANDLE_NONE;
                }
                for (j = 0; j < 2; j++)
                    FUN_02033fcc(res_mgr, entry->mdl[j]);
                for (j = 0; j < 2; j++) {
                    if (FUN_02037c5c(res_mgr, entry->tex[j]))
                        entry->tex[j] = STAGE_OBJ_HANDLE_NONE;
                }
                for (j = 0; j < 2; j++) {
                    if (FUN_02037b88(res_mgr, entry->mdl[j]))
                        entry->mdl[j] = STAGE_OBJ_HANDLE_NONE;
                }
            }
        }
        if (bank->handles) {
            psz_delete_buf(bank->handles);
            bank->handles = 0;
        }
    }
    bank->count = 0;
}
