// FUN_0207a030 - readable. matched: src/arm9/FUN_0207a030.c
/* Refresh a technique cast state's ready flag based on player cast eligibility. */
#include <psz_menu_sys.h>

void TechCastState_RefreshFlag(TechCastState *cast_state)
{
    cast_state->status_flags = 0;
    if (TechPlayer_HasCastFlag(g_TechPlayerStatus))
        cast_state->status_flags |= TECH_CAST_FLAG_READY;
}
