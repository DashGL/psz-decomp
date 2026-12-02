// FUN_020af774 - readable. matched: src/arm9/FUN_020af774.c
/* Look up and apply the shop preview icon animation to variant A's model controller. */
#include <psz_ui_v2.h>

void ShopPreviewModelA_RefreshAnim(ShopPreviewModel *preview)
{
    if (preview && preview->model_ctrl) {
        u32 icon_id = ShopUi_LookupIconId(preview->icon_index);

        TechModel_ApplyIconId(preview->model_ctrl, icon_id);
    }
}
