// FUN_0200e5f8 - readable. matched: src/arm9/FUN_0200e5f8.c
/* Update the sound capture effect volume fader and stop capture when fade-out completes. */
#include <psz_sdk_arm_v3.h>

void NNSi_SndCaptureMain(void)
{
    NnsV3SndCaptureWork *work = &g_NnsSndCaptureWork;
    s32 volume;

    if (!work->active_flag)
        return;
    if (work->format)
        return;
    NNSi_SndFaderUpdate(work->fader);
    if (work->fade_out_flag && NNSi_SndFaderIsFinished(work->fader)) {
        NNS_SndCaptureStopEffect();
        return;
    }
    volume = NNSi_SndFaderGet(work->fader) >> 8;
    if (volume == work->cur_volume)
        return;
    SND_SetCaptureVolume(work->capture_bit, volume, 0);
    work->cur_volume = volume;
}
