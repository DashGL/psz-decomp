// FUN_02090538 - readable. matched: src/arm9/FUN_02090538.c
/* Attempt to consume quick-slot field item 9 for the actor, set its used flag, and broadcast the event. */
#include <psz_ui_v6.h>

s32 FieldItemUse_TryActivateSlot(FieldItemActor *actor)
{
    s32 scene_desc[5];
    FieldItemPayload payload;

    if (actor) {
        UiV6_SceneQueryState(scene_desc, g_FieldActiveSceneCtx);
        if (!UiV6_SceneCheckMode(scene_desc, 0)) {
            s32 actor_id = actor->actor_id;
            if (UiV6_QuickItemCanUse(actor_id, FIELD_QUICK_ITEM_ID)) {
                UiV6_QuickItemBuildPayload(&payload, FIELD_QUICK_ITEM_ID, 1);
                g_FieldQuickUseItemKey[0] = payload.key;
                g_FieldQuickUseItemExtra[0] = payload.extra;
                if (UiV6_QuickItemCommitUse(g_FieldQuickUseItemKey, 1)) {
                    actor->action_flags |= FIELD_ACTOR_FLAG_ITEM_USED;
                    UiV6_QuickItemBroadcast(g_FieldNetSyncCtx, actor_id, g_FieldQuickUseItemKey, 1);
                    return 1;
                }
            }
        }
    }
    return 0;
}
