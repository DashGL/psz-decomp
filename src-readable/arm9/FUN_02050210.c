// FUN_02050210 - readable. matched: src/arm9/FUN_02050210.c
/* Unload a StageObjectBank: unregister 3D assets, free prm.rel, and delete both NARCs. */
#include <psz_object.h>

typedef struct NarcVObj {
    void (**vtable)(struct NarcVObj *);
} NarcVObj;

void StageObjectBank_Unload(StageObjectBank *bank)
{
    NarcVObj *child;

    StageObjectBank_UnregisterAssets(bank);
    bank->prm_tbl = 0;
    if (bank->prm_raw_buf) {
        psz_delete_array(bank->prm_raw_buf);
        bank->prm_raw_buf = 0;
    }
    child = (NarcVObj *)bank->tex_narc;
    if (child) {
        if (child) {
            void (**vt)(NarcVObj *) = child->vtable;
            vt[1](child);
        }
        bank->tex_narc = 0;
    }
    child = (NarcVObj *)bank->mdl_narc;
    if (child) {
        if (child) {
            void (**vt)(NarcVObj *) = child->vtable;
            vt[1](child);
        }
        bank->mdl_narc = 0;
    }
}
