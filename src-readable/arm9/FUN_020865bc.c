// FUN_020865bc - readable. matched: src/arm9/FUN_020865bc.c
/* Copy all four fields of a 12-byte PartyMemberSyncRec and return the destination pointer. */
#include <psz_gameplay_v3.h>

PartyMemberSyncRec *PartyMemberSyncRec_Copy(PartyMemberSyncRec *dst, PartyMemberSyncRec *src)
{
    dst->field_a = src->field_a;
    dst->field_b = src->field_b;
    dst->field_c = src->field_c;
    dst->field_d = src->field_d;
    return dst;
}
