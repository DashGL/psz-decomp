// FUN_020af794 - readable. matched: src/arm9/FUN_020af794.c
/* Allocate, construct, and initialize a type-B shop preview model from the supplied request. */
#include <psz_ui_v3.h>

void *ShopPreviewModelB_Create(void *request)
{
    void *model = psz_new(SHOP_PREVIEW_MODEL_B_BYTES);

    if (model)
        model = ShopPreviewModelB_Ctor(model);
    if (model)
        AuraFx_InitFromRequest(model, request, 0);
    return model;
}
