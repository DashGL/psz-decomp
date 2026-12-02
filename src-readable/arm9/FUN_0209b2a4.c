// FUN_0209b2a4 - readable. matched: src/arm9/FUN_0209b2a4.c
/* Downcast a StageTrap secondary base pointer to the full derived object when active bit 0x100 is set. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
StageTrapDerivedCpp *StageTrapObj_CastIfActive(StageTrapBase2Cpp *base_obj)
{
    StageTrapDerivedCpp *derived_obj = 0;

    if (base_obj) {
        s32 is_active = NET_EXT_FLAG_BIT(base_obj->trap_flags, STAGE_TRAP_ACTIVE_FLAG);

        if (is_active)
            derived_obj = STAGE_TRAP_DOWNCAST(base_obj);
    }
    return derived_obj;
}
}
#endif
