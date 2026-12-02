// FUN_020b3bd8 - readable. matched: src/arm9/FUN_020b3bd8.c
/* Pack an actor's identity halfwords, appearance blocks and attribute bytes, and world position into a descriptor. */
#include <psz_ui_v6.h>

void ActorSpawnDesc_PackProfile(ActorSpawnDescOut *desc_out, ActorIdentitySrc *identity, ActorAppearSrc *appear, VecFx32 *spawn_pos)
{
    desc_out->head = identity->head;
    desc_out->tail_val = identity->tail_val;
    desc_out->part_a = appear->part_a;
    desc_out->part_b = appear->part_b;
    desc_out->signed_bytes[0] = appear->signed_bytes[0];
    desc_out->signed_bytes[1] = appear->signed_bytes[1];
    desc_out->signed_bytes[2] = appear->signed_bytes[2];
    desc_out->signed_bytes[3] = appear->signed_bytes[3];
    desc_out->unsigned_bytes[0] = appear->unsigned_bytes[0];
    desc_out->unsigned_bytes[1] = appear->unsigned_bytes[1];
    desc_out->unsigned_bytes[2] = appear->unsigned_bytes[2];
    desc_out->unsigned_bytes[3] = appear->unsigned_bytes[3];
    desc_out->unsigned_bytes[4] = appear->unsigned_bytes[4];
    desc_out->unsigned_bytes[5] = appear->unsigned_bytes[5];
    desc_out->unsigned_bytes[6] = appear->unsigned_bytes[6];
    desc_out->unsigned_bytes[7] = appear->unsigned_bytes[7];
    desc_out->tail_byte = appear->tail_byte;
    desc_out->pos = *spawn_pos;
}
