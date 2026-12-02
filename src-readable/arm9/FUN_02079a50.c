// FUN_02079a50 - readable. matched: src/arm9/FUN_02079a50.c
/* Tear down a quest entity, releasing its handle manager slot, subobject, and base object. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

QuestEntityObj *QuestEntity_Dtor(QuestEntityObj *entity)
{
    void *handle_mgr;

    entity->vtable = g_QuestEntityVtable;
    g_FieldGameState->quest_entity_active = 0;
    if (GP5_ENUM_BOOL(g_FieldGameState->mode_flags & 128))
        QuestEntity_CleanupSpecial(entity);
    QuestEntity_CleanupVisuals(entity);
    handle_mgr = FieldHandleMgr_GetInstance();
    if (handle_mgr)
        FieldHandleMgr_Release(handle_mgr, entity->field_handle);
    QuestEntitySubObj *sub = entity->sub_obj;
    if (sub) {
        delete sub;
        entity->sub_obj = 0;
    }
    FieldObj_DestroyBase(entity);
    return entity;
}

#ifdef __cplusplus
}
#endif
