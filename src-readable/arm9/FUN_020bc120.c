// FUN_020bc120 - readable. matched: src/arm9/FUN_020bc120.c
/* Repeatedly request and wait for touch panel sampling until the touch FIFO is no longer busy. */
#include <psz_engine_ext.h>

void Touch_FlushFifo(void)
{
    TP_RequestSampling();
    TP_WaitBusy(TOUCH_FIFO_CHANNEL_MASK);
    while (TP_CheckBusy(TOUCH_FIFO_CHANNEL_MASK)) {
        TP_RequestSampling();
        TP_WaitBusy(TOUCH_FIFO_CHANNEL_MASK);
    }
}
