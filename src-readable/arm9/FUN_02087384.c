// FUN_02087384 - readable. matched: src/arm9/FUN_02087384.c
/* Initialize a save buffer object's header/footer states and embedded payload section. */
#include <psz_gameplay_v4.h>

SaveBufferObj *SaveBuffer_Init(SaveBufferObj *buf_obj)
{
    buf_obj->header_state = 0;
    Gp4_SaveBufPayloadInit(buf_obj->payload);
    buf_obj->footer_state = 0;
    return buf_obj;
}
