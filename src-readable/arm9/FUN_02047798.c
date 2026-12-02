// FUN_02047798 - readable. matched: src/arm9/FUN_02047798.c
/* Copy a technique collider descriptor's header word and 8-word payload block. */
#include <psz_stage_ext.h>

TechColliderDesc *TechCollider_CopyDesc(TechColliderDesc *dst_desc, const TechColliderDesc *src_desc)
{
    dst_desc->header = src_desc->header;
    dst_desc->body = src_desc->body;
    return dst_desc;
}
