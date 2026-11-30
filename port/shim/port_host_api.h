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

#endif
