// FUN_02046474 - readable. matched: src/arm9/FUN_02046474.c
/* Decrement the weapon archive refcount and schedule archive teardown when it drops to zero. */
#include <psz_stage_v4.h>

void WeaponArchive_ReleaseRef(void)
{
    if (--g_WeaponArchiveBankV4.ref_count <= 0) {
        EventTimer_ScheduleV4(1, g_WeaponArchiveCloseCbThumbV4, g_WeaponArchiveBankV4.zarc_handle, 0);
        g_WeaponArchiveBankV4.zarc_handle = 0;
    }
}
