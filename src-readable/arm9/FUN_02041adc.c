// FUN_02041adc - readable. matched: src/arm9/FUN_02041adc.c
// Loads a room spawn-set .rel file into 16B-aligned memory and resolves its table pointer.

#include <psz_scene.h>

void SceneLandManager_LoadSetRel(SceneLandManager *mgr, const char *rel_path) {
    u32 size = 0;
    void *raw_buf = File_LoadAligned(rel_path, &size, SCENE_FILE_ALIGN);
    mgr->set_raw_buf = raw_buf;
    mgr->set_table = Rel_ResolveTable(raw_buf);
}
