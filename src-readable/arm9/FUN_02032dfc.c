// FUN_02032dfc - readable. matched: src/arm9/FUN_02032dfc.c
/* Copy the five words of AreaManagerState::curr_key into out_key. */
#include <psz_scene.h>

void AreaManager_GetCurrentKey(AreaKey *out_key, const AreaManagerState *mgr)
{
    out_key->fields[0] = mgr->curr_key.fields[0];
    out_key->fields[1] = mgr->curr_key.fields[1];
    out_key->fields[2] = mgr->curr_key.fields[2];
    out_key->fields[3] = mgr->curr_key.fields[3];
    out_key->fields[4] = mgr->curr_key.fields[4];
}
