// FUN_0206f558 - readable. matched: src/arm9/FUN_0206f558.c
/* Initialize a DamagePopupRequest with default unset kind, duration 30, and rise 25. */
#include <psz_field_ai.h>

DamagePopupRequest *DamagePopupReq_Init(DamagePopupRequest *req)
{
    req->kind = DAMAGE_POPUP_KIND_NONE;
    req->amount = 0;
    req->duration = DAMAGE_POPUP_DEFAULT_DURATION;
    req->scale_a = 0;
    req->scale_b = 0;
    req->rise_speed = DAMAGE_POPUP_DEFAULT_RISE;
    return req;
}
