// FUN_0200fea8 - readable. matched: src/arm9/FUN_0200fea8.c
/* Look up a sequence in the active sound archive and start playback with its default player and bank settings. */
#include <psz_sdk_arm.h>

s32 NNS_SndArcPlayerStartSeq(NnsSndHandle *snd_handle, s32 seq_no)
{
    NnsSndArcSeqInfo *seq_info = NNS_SndArcGetSeqInfo(seq_no);

    if (!seq_info)
        return 0;
    return NNSi_SndArcPlayerStartSeqEx(snd_handle, seq_info->player_no, seq_info->bank_no,
        seq_info->player_prio, seq_info, seq_no);
}
