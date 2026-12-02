// FUN_0204b3ac - readable. matched: src/arm9/FUN_0204b3ac.c
/* Bind a destroy callback and two user arguments onto an aura effect node. */
#include <psz_stage_v3.h>

void AuraFxBase_SetDestroyCb(AuraFxBaseV3 *node, AuraFxDestroyCb cb, void *user_ptr, u32 user_val)
{
    node->destroy_cb = cb;
    node->destroy_arg0 = user_ptr;
    node->destroy_arg1 = user_val;
}
