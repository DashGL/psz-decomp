// FUN_02050624 - readable. matched: src/arm9/FUN_02050624.c
// Loads the current stage's object bank ("%02d/o%02d%c") into bank 0 and caches 5 special object model handles.

#include <psz_object.h>

#define STAGE_OBJ_SPECIAL_COUNT 5
#define STAGE_OBJ_PATH_BUF_SIZE 64

typedef struct StageIdPair {
    u32 stage_num;
    u32 block_id;
} StageIdPair;

typedef struct AreaMgrStageRef {
    u8 _pad00[0x38];
    StageIdPair active_stage;
} AreaMgrStageRef;

extern AreaMgrStageRef *DAT_02108c64;
extern const char DAT_020f93a0[];
extern const int DAT_020ed6d4[];
extern int FUN_0206d0f8(const StageIdPair *pair);
extern int FUN_0206d248(s8 *out_letter, u32 block_id);

void StageObjectManager_LoadStageBank(StageObjectManager *mgr) {
    char path[STAGE_OBJ_PATH_BUF_SIZE];
    StageIdPair pair;
    StageObjectRef ref;
    s8 letter;
    u32 stage_num;
    StageObjectResHandles *handles;
    int i;
    volatile StageIdPair *active = &DAT_02108c64->active_stage; /* note: volatile forces two word loads before branch (measured) */

    pair.stage_num = active->stage_num;
    pair.block_id = active->block_id;
    if (!FUN_0206d0f8(&pair)) {
        stage_num = pair.stage_num;
        letter = 0;
        if (FUN_0206d248(&letter, pair.block_id)) {
            int letter_ch = letter;
            crt_snprintf(path, STAGE_OBJ_PATH_BUF_SIZE, DAT_020f93a0, stage_num, stage_num, letter_ch);
            StageObjectBank_Load(&mgr->banks[0], path, 0);
            for (i = 0; i < STAGE_OBJ_SPECIAL_COUNT; i++) {
                StageObjectManager_ResolveRef(&ref, mgr, DAT_020ed6d4[i], 0);
                handles = StageObjectManager_GetHandles(mgr, &ref);
                if (handles)
                    mgr->special_handles[i] = handles->mdl[0];
            }
        }
    }
}
