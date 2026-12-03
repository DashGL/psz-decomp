// FUN_020910bc - readable. matched: src/arm9/FUN_020910bc.c
/* Map a logical BGM track ID (0..37) to its playback category (stream, jingle, or sequence) and start playback. */
#include "psz_game_v8.h"

void BgmRouter_PlayTrack(G8BgmRequest *req, int fade_in, int play_flags)
{
    int track_idx = 0;
    int play_cat = 0;
    switch (req->track_id) {
    case 0: track_idx = 0; break;
    case 1: track_idx = 1; break;
    case 2: track_idx = 2; break;
    case 3: track_idx = 28; break;
    case 4: track_idx = 3; break;
    case 5: track_idx = 4; break;
    case 6: track_idx = 5; break;
    case 7: track_idx = 6; break;
    case 8: track_idx = 7; break;
    case 9: track_idx = 8; break;
    case 10: track_idx = 9; break;
    case 11: track_idx = 10; break;
    case 12: track_idx = 11; break;
    case 13: track_idx = 12; break;
    case 14: track_idx = 13; break;
    case 15: track_idx = 14; break;
    case 16: track_idx = 29; break;
    case 17: track_idx = 21; break;
    case 18: track_idx = 22; break;
    case 19: track_idx = 23; break;
    case 20: track_idx = 24; break;
    case 21: play_cat = 2; track_idx = 0; break;
    case 22: play_cat = 2; track_idx = 1; break;
    case 23: play_cat = 2; track_idx = 2; break;
    case 24: play_cat = 2; track_idx = 3; break;
    case 25: play_cat = 2; track_idx = 4; break;
    case 26: play_cat = 2; track_idx = 5; break;
    case 27: play_cat = 2; track_idx = 6; break;
    case 28: play_cat = 2; track_idx = 7; break;
    case 29: track_idx = 27; break;
    case 30: track_idx = 15; break;
    case 31: track_idx = 16; break;
    case 32: track_idx = 17; break;
    case 33: track_idx = 18; break;
    case 34: track_idx = 19; break;
    case 35: track_idx = 20; break;
    case 36: play_cat = 1; track_idx = 1; break;
    case 37: play_cat = 1; track_idx = 0; break;
    }
    if (play_cat == 2) {
        G8Sound_LoadArchive(G8_AS_VOID_PTR(g_G8BgmStreamNames[track_idx]), 5);
        G8StreamPlayer_SetDesc(G8StreamPlayer_Get(), g_G8BgmStreamDescs[track_idx]);
        G8StreamPlayer_Play(G8StreamPlayer_Get(), fade_in, play_flags);
    } else if (play_cat == 1) {
        G8Sound_LoadArchive(g_G8BgmJingleBank, 5);
        G8Sound_PlayJingle(track_idx, 0, 5);
    } else {
        G8Sound_LoadArchive(g_G8BgmSeqBank, 5);
        G8Sound_PrepareSeq(track_idx, 5);
        G8Sound_StartSeq(track_idx, 5);
    }
}
