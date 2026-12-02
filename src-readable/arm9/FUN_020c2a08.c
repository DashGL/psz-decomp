// FUN_020c2a08 - readable. matched: src/arm9/FUN_020c2a08.c
/* Free the owned data buffer inside a 2D slot payload, then delete the payload wrapper. */
#include <psz_engine_v4.h>

G2dSlotOwner *G2dSlotOwner_Delete(G2dSlotOwner *owner)
{
    if (owner->payload->data_buf) {
        psz_delete_array(owner->payload->data_buf);
        owner->payload->data_buf = 0;
    }
    if (owner->payload) {
        psz_delete(owner->payload);
        owner->payload = 0;
    }
    return owner;
}
