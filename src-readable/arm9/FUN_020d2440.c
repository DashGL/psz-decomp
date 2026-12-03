// FUN_020d2440 - readable. matched: src/arm9/FUN_020d2440.c
/* NUL-terminate a decoded GStats response frame and dispatch by leading tag. */
#include "psz_upper_v8.h"

void Gstats_ProcessResponse(char *frame, s32 frame_len)
{
    frame[frame_len] = 0;
    if (Upper8_StrNCmp(frame, g_GstatsTagPauthr, GSTATS_TAG_PAUTHR_LEN) == 0)
        Gstats_HandlePauthr(frame, frame_len);
    else if (Upper8_StrNCmp(frame, g_GstatsTagGetpidr, GSTATS_TAG_GETPIDR_LEN) == 0)
        Gstats_HandleGetpidr(frame, frame_len);
    else if (Upper8_StrNCmp(frame, g_GstatsTagGetpidr, GSTATS_TAG_GETPIDR_LEN) == 0)
        Gstats_HandleGetpidr(frame, frame_len);
    else if (Upper8_StrNCmp(frame, g_GstatsTagGetpdr, GSTATS_TAG_GETPDR_LEN) == 0)
        Gstats_HandleGetpdr(frame, frame_len);
    else if (Upper8_StrNCmp(frame, g_GstatsTagSetpdr, GSTATS_TAG_SETPDR_LEN) == 0)
        Gstats_HandleSetpdr(frame, frame_len);
}
