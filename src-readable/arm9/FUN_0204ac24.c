// FUN_0204ac24 - readable. matched: src/arm9/FUN_0204ac24.c
/* Populate a four-word technique hit request buffer and submit it. */
#include <psz_stage_v3.h>

void TechHit_SubmitParams(u32 owner_id, u32 tech_id, u32 target_pos, u32 power)
{
    TechHitReqV3 hit_req;
    AuraFxConfig_ResetV3(&hit_req);
    hit_req.owner_id = owner_id;
    hit_req.tech_id = tech_id;
    hit_req.target_pos = target_pos;
    hit_req.power = power;
    TechHit_SubmitV3(&hit_req);
}
