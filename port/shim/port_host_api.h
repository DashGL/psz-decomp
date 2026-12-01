#ifndef PSZ_PORT_HOST_API_H
#define PSZ_PORT_HOST_API_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;

#define PSZ_HOST_IMPORT(name) \
    __attribute__((import_module("env"), import_name(#name)))

PSZ_HOST_IMPORT(psz_host_log) void psz_host_log(u32 msg_ptr);
PSZ_HOST_IMPORT(psz_host_log_hex) void psz_host_log_hex(u32 tag_ptr, u32 a, u32 b);
PSZ_HOST_IMPORT(psz_host_stub_hit) void psz_host_stub_hit(u32 name_ptr);
PSZ_HOST_IMPORT(psz_host_vblank_wait) void psz_host_vblank_wait(void);
PSZ_HOST_IMPORT(psz_host_get_ticks_lo) u32 psz_host_get_ticks_lo(void);
PSZ_HOST_IMPORT(psz_host_get_ticks_hi) u32 psz_host_get_ticks_hi(void);
PSZ_HOST_IMPORT(psz_host_fs_open) s32 psz_host_fs_open(u32 path_ptr);
PSZ_HOST_IMPORT(psz_host_fs_open_by_id) s32 psz_host_fs_open_by_id(u32 file_id);
PSZ_HOST_IMPORT(psz_host_fs_close) s32 psz_host_fs_close(s32 handle);
PSZ_HOST_IMPORT(psz_host_fs_read) s32 psz_host_fs_read(s32 handle, u32 dst_ptr, u32 len);
PSZ_HOST_IMPORT(psz_host_fs_seek) s32 psz_host_fs_seek(s32 handle, s32 off, u32 mode);
PSZ_HOST_IMPORT(psz_host_fs_size) u32 psz_host_fs_size(s32 handle);
PSZ_HOST_IMPORT(psz_host_fs_tell) u32 psz_host_fs_tell(s32 handle);
PSZ_HOST_IMPORT(psz_host_overlay_load) s32 psz_host_overlay_load(u32 ov_id);
PSZ_HOST_IMPORT(psz_host_save_read) s32 psz_host_save_read(u32 off, u32 dst_ptr, u32 len);
PSZ_HOST_IMPORT(psz_host_save_write) s32 psz_host_save_write(u32 off, u32 src_ptr, u32 len);
PSZ_HOST_IMPORT(psz_host_touch_read) u32 psz_host_touch_read(u32 out_x_y_touch_valid_ptr);
PSZ_HOST_IMPORT(psz_host_gx_fifo) void psz_host_gx_fifo(u32 src_ptr, u32 byte_len);
PSZ_HOST_IMPORT(psz_host_debug_flags) u32 psz_host_debug_flags(void);

/* Online Multi-Play (Mode 2 WM -> WebSocket relay) */
PSZ_HOST_IMPORT(psz_host_net_host) s32 psz_host_net_host(u32 beacon_ptr, u32 beacon_len);
PSZ_HOST_IMPORT(psz_host_net_scan) s32 psz_host_net_scan(void);
PSZ_HOST_IMPORT(psz_host_net_join) s32 psz_host_net_join(u32 room_idx);
PSZ_HOST_IMPORT(psz_host_net_disconnect) void psz_host_net_disconnect(void);
PSZ_HOST_IMPORT(psz_host_net_set_entry) void psz_host_net_set_entry(u32 allow);
PSZ_HOST_IMPORT(psz_host_net_send) s32 psz_host_net_send(u32 buf_ptr, u32 len);
PSZ_HOST_IMPORT(psz_host_net_poll) s32 psz_host_net_poll(u32 out_ptr, u32 max_len);

#define PSZ_NET_EV_NONE         0
#define PSZ_NET_EV_ROOMS        1
#define PSZ_NET_EV_HOSTED       2
#define PSZ_NET_EV_JOINED       3
#define PSZ_NET_EV_PEER_JOIN    4
#define PSZ_NET_EV_PEER_LEAVE   5
#define PSZ_NET_EV_DATA         6
#define PSZ_NET_EV_DISCONNECTED 7

/* DS Audio Engine (NitroSDK NNS_Snd -> SDAT/SSEQ/SWAR/STRM mixer) */
PSZ_HOST_IMPORT(psz_host_snd_init) void psz_host_snd_init(void);
PSZ_HOST_IMPORT(psz_host_snd_open_sdat) s32 psz_host_snd_open_sdat(u32 slot, u32 path_ptr);
PSZ_HOST_IMPORT(psz_host_snd_select_sdat) void psz_host_snd_select_sdat(u32 slot);
PSZ_HOST_IMPORT(psz_host_snd_play_seq) s32 psz_host_snd_play_seq(u32 handle, u32 seq_no);
PSZ_HOST_IMPORT(psz_host_snd_play_seqarc) s32 psz_host_snd_play_seqarc(u32 handle, u32 arc_no, u32 idx);
PSZ_HOST_IMPORT(psz_host_snd_play_strm) s32 psz_host_snd_play_strm(u32 handle, u32 strm_no, u32 start_pos);
PSZ_HOST_IMPORT(psz_host_snd_stop) void psz_host_snd_stop(u32 handle, s32 fade_frames);
PSZ_HOST_IMPORT(psz_host_snd_stop_all) void psz_host_snd_stop_all(s32 fade_frames);
PSZ_HOST_IMPORT(psz_host_snd_set_vol) void psz_host_snd_set_vol(u32 handle, s32 vol, s32 fade_frames);
PSZ_HOST_IMPORT(psz_host_snd_set_pan) void psz_host_snd_set_pan(u32 handle, u32 track_mask, s32 pan);
PSZ_HOST_IMPORT(psz_host_snd_set_master_vol) void psz_host_snd_set_master_vol(s32 vol);
PSZ_HOST_IMPORT(psz_host_snd_is_active) s32 psz_host_snd_is_active(u32 handle);
PSZ_HOST_IMPORT(psz_host_snd_var) s32 psz_host_snd_var(u32 handle, s32 var_no, s32 write_flag, s32 val);

/* 60 FPS Mode query (returns 60 when 60 FPS 3D interpolation is enabled, else 30) */
PSZ_HOST_IMPORT(psz_host_fps_mode) u32 psz_host_fps_mode(void);

#endif
