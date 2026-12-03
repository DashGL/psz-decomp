// FUN_020874b8 - readable. matched: src/arm9/FUN_020874b8.c
/* Advance the asynchronous save/verify I/O state machine, releasing transient buffers and chaining read/write steps. */
#include "psz_game_v9.h"

void SaveIoFsm_Step(G9SaveIoFsm *fsm)
{
    s32 io_err, heap_a, heap_b;
    switch (fsm->state) {
    case G9_SAVE_STATE_WRITE_A:
        if (G9SaveIo_IsFinished()) {
            io_err = G9SaveIo_GetError();
            if (fsm->io_buf) {
                psz_delete_array(fsm->io_buf);
                fsm->io_buf = 0;
            }
            fsm->state = G9_SAVE_STATE_ERROR;
            if (io_err == 0 && G9SaveFsm_StartWriteStep(fsm, 3))
                fsm->state = G9_SAVE_STATE_WRITE_B;
        }
        break;
    case G9_SAVE_STATE_WRITE_B:
        if (G9SaveIo_IsFinished()) {
            io_err = G9SaveIo_GetError();
            if (fsm->io_buf) {
                psz_delete_array(fsm->io_buf);
                fsm->io_buf = 0;
            }
            fsm->state = G9_SAVE_STATE_ERROR;
            if (io_err == 0) {
                if (fsm->mode_flag == 1)
                    fsm->state = G9_SAVE_STATE_COMPLETE;
                else if (G9SaveFsm_StartVerifyStep(fsm, 4))
                    fsm->state = G9_SAVE_STATE_VERIFY_A;
            }
        }
        break;
    case G9_SAVE_STATE_VERIFY_A:
        if (G9SaveIo_IsFinished()) {
            io_err = G9SaveIo_GetError();
            if (fsm->io_buf) {
                psz_delete_array(fsm->io_buf);
                fsm->io_buf = 0;
            }
            fsm->state = G9_SAVE_STATE_ERROR;
            if (io_err == 0 && G9SaveFsm_StartVerifyStep(fsm, 7))
                fsm->state = G9_SAVE_STATE_VERIFY_B;
        }
        break;
    case G9_SAVE_STATE_VERIFY_B:
        if (G9SaveIo_IsFinished()) {
            io_err = G9SaveIo_GetError();
            if (fsm->io_buf) {
                psz_delete_array(fsm->io_buf);
                fsm->io_buf = 0;
            }
            fsm->state = G9_SAVE_STATE_ERROR;
            if (io_err == 0) {
                if (fsm->mode_flag == 0)
                    fsm->state = G9_SAVE_STATE_COMPLETE;
                else if (G9SaveFsm_StartWriteStep(fsm, 2))
                    fsm->state = G9_SAVE_STATE_WRITE_A;
            }
        }
        break;
    case G9_SAVE_STATE_COMPLETE:
        heap_a = 0;
        heap_b = 0;
        G9Heap_QueryUsage(&heap_a, &heap_b, 0, 0);
        fsm->state = G9_SAVE_STATE_IDLE;
        break;
    case G9_SAVE_STATE_ERROR:
        break;
    }
}
