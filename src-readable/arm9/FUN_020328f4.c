// FUN_020328f4 - readable. matched: src/arm9/FUN_020328f4.c
/* Build the dungeon/tower/quest room graph inside AreaMapData for area_key. */
#include <psz_scene.h>

void AreaManager_BuildMapLayout(AreaManagerState *mgr, const AreaKey *area_key, int seed_arg)
{
    if (mgr->map_data) {
        int area_type = area_key->fields[0];
        int area_mode = area_key->fields[1];

        if (!AreaKey_IsEmpty(area_key)) {
            if (area_key->fields[0] == AREA_TYPE_TOWER) {
                AreaMapData_BuildTower(mgr->map_data, area_mode, seed_arg);
                return;
            }
            if (area_mode == AREA_MODE_QUEST) {
                QuestProgressRecord *prog = QuestManager_GetProgress(QuestManager_GetInstance());
                if (prog) {
                    QuestNodeRecord *node = QuestProgress_GetNode(prog, seed_arg);
                    if (node)
                        AreaMapData_BuildQuest(mgr->map_data, area_type, node->target_id);
                }
                return;
            }
            if (area_mode == AREA_MODE_FIELD) {
                AreaMapData_BuildField(mgr->map_data, area_type);
                return;
            }
            AreaMapData_BuildDefault(mgr->map_data, area_key);
        }
    }
}
