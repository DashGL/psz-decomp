// FUN_0207d844 - readable. matched: src/arm9/FUN_0207d844.c
/* Update a kind-29/30 aura effect and bind its draw callback once a model is attached. */
#include <psz_menu_sys.h>

int TechAura29_Update(TechAura29 *aura)
{
    int finished = TechAuraBase_Update(aura);
    if (!finished && !aura->callback_bound) {
        TechModelObj *model = Tech_ReadModelVolatile(aura);
        if (model && Tech_ReadModelVolatile(aura)) {
            TechModel_SetCallback(model, TechAura29_OnDrawCallback);
            TechModel_SetUserData(aura->base.model_obj, aura);
            aura->callback_bound = 1;
        }
    }
    return finished;
}
