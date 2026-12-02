// FUN_02041bcc - readable. matched: src/arm9/FUN_02041bcc.c
// Normalizes cutscene/demo area keys (modes 0..5) and stage 8 block 1 to canonical room descriptors.

#include <psz_scene.h>

void SceneLand_NormalizeAreaKey(AreaKey *out_key, const AreaKey *in_key) {
    s32 demo_mode;
    AreaKey_Copy(out_key, in_key);
    demo_mode = -1;
    if (AreaKey_GetDemoCutscene(in_key, &demo_mode)) {
        switch (demo_mode) {
        case 0:
            AreaKey_Init(out_key, 0, 0, 4, 4, 1);
            break;
        case 1:
            AreaKey_Init(out_key, 0, 0, 4, 4, 3);
            break;
        case 2:
            AreaKey_Init(out_key, 0, 0, 4, 4, 4);
            break;
        case 3:
            AreaKey_Init(out_key, 0, 0, 4, 4, 5);
            break;
        case 4:
            AreaKey_Init(out_key, 0, 0, 4, 4, 6);
            break;
        case 5:
            AreaKey_Init(out_key, 0, 0, 4, 4, 2);
            break;
        }
    } else if (in_key->fields[0] == 8 && in_key->fields[1] == 1)
        AreaKey_Init(out_key, 8, 1, 0, 1, 1);
}
