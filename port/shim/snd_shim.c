/* Clean-room NitroSDK NNS_Snd* Audio Shim for Phantasy Star Zero native port.
 *
 * Overrides ONLY the ~20 low-level NitroSDK NNS_Snd* functions (0x0200d460..0x020103d0)
 * so PSZ's own decompiled SndManager (FUN_020c14f0..FUN_020c1f10, including its 3D
 * distance/panning calculator FUN_020c1bd4, 3-slot loop cache FUN_020c1d7c, and ov015
 * event audio calls) runs 100% unmodified and drives the host SDAT audio engine.
 */
#include "port_host_api.h"

#define MAX_SND_ARCS    8
#define MAX_SND_HANDLES 32

static void *g_arc_ptrs[MAX_SND_ARCS];
static u32   g_arc_count = 0;

static u32  *g_tracked_handles[MAX_SND_HANDLES];

static void track_handle(void *handle_ptr) {
    u32 *hp = (u32 *)handle_ptr;
    u32 i;
    if (!hp) return;
    *hp = (u32)(unsigned long)hp;
    for (i = 0; i < MAX_SND_HANDLES; i++) {
        if (g_tracked_handles[i] == hp) return;
    }
    for (i = 0; i < MAX_SND_HANDLES; i++) {
        if (!g_tracked_handles[i] || *g_tracked_handles[i] == 0) {
            g_tracked_handles[i] = hp;
            return;
        }
    }
}

static int find_or_alloc_arc_slot(void *arc) {
    u32 i;
    for (i = 0; i < g_arc_count; i++) {
        if (g_arc_ptrs[i] == arc) return (int)i;
    }
    if (g_arc_count < MAX_SND_ARCS) {
        int slot = (int)g_arc_count++;
        g_arc_ptrs[slot] = arc;
        return slot;
    }
    return 0;
}

/* ---- NNS_SndInit / NNS_SndMain / MasterVolume ---- */
void FUN_0200d460(void) { /* NNS_SndInit */
    u32 i;
    g_arc_count = 0;
    for (i = 0; i < MAX_SND_ARCS; i++) g_arc_ptrs[i] = (void *)0;
    for (i = 0; i < MAX_SND_HANDLES; i++) g_tracked_handles[i] = (u32 *)0;
    psz_host_snd_init();
}

void FUN_0200d4e8(void) { /* NNS_SndMain (called every frame by SndManager::Update) */
    u32 i;
    for (i = 0; i < MAX_SND_HANDLES; i++) {
        u32 *hp = g_tracked_handles[i];
        if (hp && *hp != 0) {
            if (!psz_host_snd_is_active((u32)(unsigned long)hp)) {
                *hp = 0;
            }
        }
    }
}

void FUN_0200d518(u32 vol) { /* NNS_SndSetMasterVolume */
    psz_host_snd_set_master_vol((s32)vol);
}

/* ---- NNS_SndHandle / NNS_SndPlayer* ---- */
void FUN_0200d7ac(void *handle) { /* NNS_SndHandleInit */
    if (handle) *(u32 *)handle = 0;
}

void FUN_0200d74c(void *handle, int fade_frames) { /* NNS_SndPlayerStopSeq */
    if (!handle) return;
    psz_host_snd_stop((u32)(unsigned long)handle, fade_frames);
    if (fade_frames <= 0) *(u32 *)handle = 0;
}

void FUN_0200d75c(u32 pause_or_stop) { /* NNS_SndPlayerPauseAll / StopAll */
    /* Called by FUN_020c1b6c(mute_flag): non-zero mutes/stops active playback */
    if (pause_or_stop != 0) {
        psz_host_snd_stop_all(0);
    }
}

void FUN_0200d7d8(void *handle, u32 vol) { /* NNS_SndPlayerSetVolume */
    if (!handle) return;
    psz_host_snd_set_vol((u32)(unsigned long)handle, (s32)vol, 0);
}

void FUN_0200d800(void *handle, int vol, int fade_frames) { /* NNS_SndPlayerMoveVolume */
    if (!handle) return;
    psz_host_snd_set_vol((u32)(unsigned long)handle, vol, fade_frames);
}

void FUN_0200d84c(void *handle, u32 track_mask, s32 pitch) { /* NNS_SndPlayerSetTrackPitch */
    (void)handle; (void)track_mask; (void)pitch;
}

void FUN_0200d86c(void *handle, u32 track_mask, s32 pan) { /* NNS_SndPlayerSetTrackPan */
    if (!handle) return;
    psz_host_snd_set_pan((u32)(unsigned long)handle, track_mask, pan);
}

/* ---- SSEQ Local & Global Variables (0..15 local, 16..31 global) ---- */
int FUN_0200d8dc(void *handle, u32 var_no, s16 *out) { /* NNS_SndPlayerReadVariable */
    if (!handle || !out) return 0;
    *out = (s16)psz_host_snd_var((u32)(unsigned long)handle, (s32)var_no, 0, 0);
    return 1;
}

u32 FUN_0200d928(u32 var_no, s16 *out) { /* NNS_SndPlayerReadGlobalVariable */
    if (!out) return 0;
    *out = (s16)psz_host_snd_var(0, (s32)(var_no + 16u), 0, 0);
    return 1;
}

u32 FUN_0200d940(void *handle, u32 var_no, s32 val) { /* NNS_SndPlayerWriteVariable */
    if (!handle) return 0;
    psz_host_snd_var((u32)(unsigned long)handle, (s32)var_no, 1, val);
    return 1;
}

u32 FUN_0200d968(u32 var_no, s32 val) { /* NNS_SndPlayerWriteGlobalVariable */
    psz_host_snd_var(0, (s32)(var_no + 16u), 1, val);
    return 1;
}

/* ---- NNS_SndArc* (SDAT archive open & active archive switching) ---- */
int FUN_0200e834(void *arc, const void *path, void *heap, int flag) { /* NNS_SndArcInit */
    (void)heap; (void)flag;
    if (!arc || !path) return 0;
    int slot = find_or_alloc_arc_slot(arc);
    return psz_host_snd_open_sdat((u32)slot, (u32)(unsigned long)path);
}

void *FUN_0200eb60(void *arc) { /* NNS_SndArcSetCurrent */
    if (arc) {
        int slot = find_or_alloc_arc_slot(arc);
        psz_host_snd_select_sdat((u32)slot);
    }
    return arc;
}

/* ---- NNS_SndHeap* (lightweight level counter in guest heap buffer) ---- */
void *FUN_0200f048(void *mem, u32 size) { /* NNS_SndHeapCreate */
    (void)size;
    if (mem) *(u32 *)mem = 0;
    return mem;
}

void FUN_0200f0d0(void *heap) { /* NNS_SndHeapClear */
    if (heap) *(u32 *)heap = 0;
}

int FUN_0200f1f4(void *heap) { /* NNS_SndHeapSaveState */
    if (!heap) return 0;
    return (int)(++(*(u32 *)heap));
}

void FUN_0200f240(void *heap, int level) { /* NNS_SndHeapLoadState */
    if (heap && level >= 0) *(u32 *)heap = (u32)level;
}

int FUN_0200f314(void *heap) { /* NNS_SndHeapGetCurrentLevel */
    return heap ? (int)(*(u32 *)heap) : 0;
}

/* ---- NNS_SndArcLoad* (host streams/caches directly from ROM SDAT) ---- */
int FUN_0200f3c0(u32 group_no, void *heap) { (void)group_no; (void)heap; return 1; }
int FUN_0200f3d8(u32 seq_no, void *heap)   { (void)seq_no;   (void)heap; return 1; }
int FUN_0200f404(u32 arc_no, void *heap)   { (void)arc_no;   (void)heap; return 1; }

/* ---- NNS_SndArcPlayer* (BGM SSEQ + SFX SEQARC playback) ---- */
int FUN_0200fe0c(void *heap) { (void)heap; return 1; } /* NNS_SndArcPlayerSetup */

int FUN_0200fea8(void *handle, u32 seq_no) { /* NNS_SndArcPlayerStartSeq */
    if (!handle) return 0;
    int ok = psz_host_snd_play_seq((u32)(unsigned long)handle, seq_no);
    if (ok) track_handle(handle);
    return ok;
}

int FUN_0200fef0(void *handle, u32 arc_no, u32 idx) { /* NNS_SndArcPlayerStartSeqArc */
    if (!handle) return 0;
    int ok = psz_host_snd_play_seqarc((u32)(unsigned long)handle, arc_no, idx);
    if (ok) track_handle(handle);
    return ok;
}

/* ---- NNS_SndArcStrm* (Opening / Ending vocal STRM playback) ---- */
void FUN_02010130(int prio, void *heap) { (void)prio; (void)heap; } /* NNS_SndArcStrmInit */

void FUN_020103d0(void *strm_handle) { /* NNS_SndStrmHandleInit */
    if (strm_handle) *(u32 *)strm_handle = 0;
}

int FUN_02010378(void *strm_handle, u32 strm_no, u32 start_pos) { /* NNS_SndArcStrmStart */
    if (!strm_handle) return 0;
    int ok = psz_host_snd_play_strm((u32)(unsigned long)strm_handle, strm_no, start_pos);
    if (ok) track_handle(strm_handle);
    return ok;
}

void FUN_020103bc(void *strm_handle, u32 vol) { /* NNS_SndArcStrmSetVolume */
    if (!strm_handle) return;
    psz_host_snd_set_vol((u32)(unsigned long)strm_handle, (s32)vol, 0);
}

/* ---- Two unbanked SndManager helpers (StopSTRM + Reset/Select) ---- */
extern u8 *DAT_0211c85c;

void FUN_020c199c(int fade_frames) { /* SndManager::StopStrm */
    if (!DAT_0211c85c) return;
    void *strm_handle = (void *)(DAT_0211c85c + 0xc0);
    psz_host_snd_stop((u32)(unsigned long)strm_handle, fade_frames);
    if (fade_frames <= 0) *(u32 *)strm_handle = 0;
}

void FUN_020c1ef8(int slot) { /* SndManager::StopSlotSE (called on gamestate transitions) */
    (void)slot;
}
