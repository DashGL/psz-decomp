/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 19C readable layer (0x020b5460..0x020cfbf0):
 *   - Upper Game / Combat / AI / Collision / Input / Audio / 2D / Save (0x020b5460..0x020c6ce8)
 *   - GameSpy Common / DArray / HashTable / Socket / Base64 / Avail (0x020c6e38..0x020c7d98)
 *   - GameSpy Core Runtime (0x020c7ef4..0x020c8824)
 *   - GameSpy GP / GPI Presence, Buffers, Callbacks, Info, Ops, Peers & Profiles (0x020c890c..0x020cfbf0)
 */
#ifndef PSZ_UPPER_V7_H
#define PSZ_UPPER_V7_H

/* Override psz_core.h void return type on OverlaySlot_Dtor without editing shared headers. */
#define FUN_020c34a0 _upper7_orig_FUN_020c34a0
#include <psz_core.h>
#undef FUN_020c34a0

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER7_TO_U8(val)                   ((u8)(val))
#define UPPER7_TO_S8(val)                   ((s8)(val))
#define UPPER7_TO_U16(val)                  ((u16)(val))
#define UPPER7_TO_S32(val)                  ((s32)(val))
#define UPPER7_TO_U32(val)                  ((u32)(val))
#define UPPER7_TO_S64(val)                  ((s64)(val))
#define UPPER7_TO_VOIDPTR(val)              ((void *)(val))
#define UPPER7_TO_CHAR_PTR(val)             ((char *)(val))
#define UPPER7_TO_U8_PTR(val)               ((u8 *)(val))
#define UPPER7_TO_CONST_CHAR_PTR(val)       ((const char *)(val))
#define UPPER7_FN_TO_VOIDPTR(fn)            ((void *)(fn))
#define UPPER7_FN_TO_U32(fn)                ((u32)(fn))
#define UPPER7_FN_TO_S32(fn)                ((s32)(fn))
#define UPPER7_SET_VTABLE(obj, vtbl)        (*(u32 *)(obj) = (u32)(vtbl))
#define UPPER7_SET_VTABLE_PTR(obj, vtbl)    (*(void **)(obj) = (void *)(vtbl))
#define UPPER7_BOOL_SELECT(cond)            ((cond) ? 1 : 0)
#define UPPER7_SELECT(cond, a, b)           ((cond) ? (a) : (b))
#define UPPER7_NOT_ZERO_BOOL(val)           (!!(val))
#define UPPER7_BYTESWAP32(x) \
    ((((x) << 24) & 0xff000000u) | ((((x) << 8) & 0x00ff0000u) | \
     ((u8)((x) >> 24) | (((x) >> 8) & 0x0000ff00u))))
#define UPPER7_BE32_FROM_BYTES(b) \
    ((((b)[3] << 24) & 0xff000000u) | (((b)[4] << 16) & 0x00ff0000u) | \
     (((b)[5] << 8) & 0x0000ff00u) | ((b)[6] & 0x000000ffu))
#define UPPER7_FX_LERP_S32(a, b, inv, t) \
    ((s32)(((s64)(u32)(a) * (inv) + (s64)(u32)(b) * (t)) >> 12))
#define UPPER7_FX_MUL_ROUND(a, b)           ((s32)(((s64)(a) * (b) + 0x800) >> 12))
#define UPPER7_PACK_S64(hi, lo)             (((s64)(hi) << 32) | ((s64)(lo) & 0xffffffffLL))
#define UPPER7_VOLATILE_LOAD_U16(ref)       (*(volatile u16 *)&(ref))
#define UPPER7_HW_EXTKEYIN_ADDR             0x027fffa8u
#define UPPER7_IS_LID_CLOSED_VOL() \
    (((*(volatile u16 *)UPPER7_HW_EXTKEYIN_ADDR & 0x8000) >> 15) == 1)
#define UPPER7_IS_LID_CLOSED() \
    (((*(u16 *)UPPER7_HW_EXTKEYIN_ADDR & 0x8000) >> 15) == 1)
#define UPPER7_PTR_DIFF(hi, lo)             ((s32)((hi) - (lo)))
#define UPPER7_U32_DIFF(hi, lo)             ((s32)((u32)(hi) - (u32)(lo)))
#define UPPER7_WRAP_U32_SUM(a, b)           ((s32)((u32)(a) + (u32)(b)))
#define UPPER7_NEG_U32(x)                   ((s32)(0u - (u32)(x)))
#define UPPER7_GP_DISCONN_SUBSTR(off)       (DAT_020fcda4 + (off))
#define UPPER7_COLLISION_FILTER(a_mask, b_entry, b_mask_var) \
    (((b_mask_var) = (b_entry)->body->layer_masks), \
     (((a_mask)[0] & (b_mask_var)[1]) | ((b_mask_var)[0] & (a_mask)[1])))
#define UPPER7_COPY_B16(dst, src)           (*(GsCoreTag16 *)(dst) = *(const GsCoreTag16 *)(src))
#define UPPER7_COPY_VEC2(dst, src)          (*(UpperVec2 *)(dst) = *(const UpperVec2 *)(src))
#define UPPER7_COPY_B14(src_ptr)            (*(const UpperItemDropRaw14 *)(src_ptr))
#define UPPER7_COPY_B6(src_ref)             (*(const UpperItemDropSlice6 *)&(src_ref))
#define UPPER7_COPY_BLOCK32(dst_ptr, src)   (*(UpperColBlock32 *)(dst_ptr) = (src))
#define UPPER7_VEC3_AT(vec, idx)            (((s32 *)&(vec))[idx])
#define UPPER7_PTR_ARRAY_AT(base, idx)      (((void **)(base))[idx])
#define UPPER7_U32_ARRAY_AT(base, idx)      (((u32 *)(base))[idx])
#define UPPER7_AUDIO_REC_AT(base, idx)      ((u8 *)(base) + 0x94 * (idx))
#define UPPER7_S16_ADD(lhs, rhs)            ((lhs) = (lhs) + (rhs))
enum { UPPER7_ENUM_FALSE = 0, UPPER7_ENUM_TRUE = 1 };
#define UPPER7_CHECK_DESTROYED_BIT(flags)   (((flags) & 0x40) ? UPPER7_ENUM_TRUE : UPPER7_ENUM_FALSE)
#define UPPER7_BIT0_SET(val)                (((val) & 1) ? UPPER7_ENUM_TRUE : UPPER7_ENUM_FALSE)
#define UPPER7_NONNEG_SELECT(val)           (((val) >= 0) ? UPPER7_ENUM_TRUE : UPPER7_ENUM_FALSE)
#define UPPER7_BOTH_NONNULL(a, b)           (((a) && (b)) ? UPPER7_ENUM_TRUE : UPPER7_ENUM_FALSE)
#define UPPER7_AS_CONNECT_CB(fn)            ((void (*)(s32 *, GpConnectResp *, s32))(fn))
#define UPPER7_AS_VOID_PTR_ARG(p)           ((void *)(p))
#define UPPER7_AS_CONN_HANDLE(p)            ((GpiConnection **)(p))
#define UPPER7_AS_BUF_PTR(p)                ((GpiBuffer *)(p))
#define UPPER7_AS_OP_PTR(p)                 ((GpiOperation *)(p))
#define UPPER7_AS_PEER_PTR(p)               ((GpiPeer *)(p))
#define UPPER7_AS_PROFILE_PTR(p)            ((GpiProfile *)(p))
#define UPPER7_AS_SEARCH_PTR(p)             ((GpiSearchData *)(p))

/* ---- Upper Game / Engine / 2D / Save Constants ---- */
#define UPPER_FX_ONE                        0x1000
#define UPPER_FX_HALF                       0x0800
#define UPPER_FX_FOUR                       0x4000
#define UPPER_FX_MASS_INF                   0x3e8000
#define UPPER_FX_MASS_EPS                   4
#define UPPER_BURST_DIST_Z                  0x4000
#define UPPER_BURST_SPEED_SCALE             1228800
#define UPPER_BURST_TYPE_BASE_A             11
#define UPPER_BURST_TYPE_BASE_B             8
#define UPPER_BURST_PARAM_A                 0
#define UPPER_BURST_PARAM_B                 4
#define UPPER_BURST_PARAM_C                 5
#define UPPER_BURST_DELAY_A                 20
#define UPPER_BURST_DELAY_B                 50
#define UPPER_BURST_DELAY_C                 100
#define UPPER_MAG_GAUGE_MAX                 10000
#define UPPER_MAG_RATIO_SCALE               1000
#define UPPER_MAG_MIN_LEVEL_REQ             10
#define UPPER_NODE_FLAG_DESTROYED           0x40
#define UPPER_FS_HEADER_BYTES               16u
#define UPPER_WIRELESS_PARENT_MAX           512
#define UPPER_WIRELESS_CHILD_MAX            192
#define UPPER_WIRELESS_STATE_PARENT         3
#define UPPER_WIRELESS_STATE_CHILD          4
#define UPPER_KEYPAD_BUTTON_COUNT           14
#define UPPER_TOUCH_REPEAT_DELAY            20
#define UPPER_TOUCH_REPEAT_RATE             4
#define UPPER_WIFI_HEARTBEAT_TICKS          450
#define UPPER_WIFI_PEER_TIMEOUT_TICKS       1050
#define UPPER_WIFI_MAX_PEERS                4
#define UPPER_WIFI_NICK_MAX_CHARS           25
#define UPPER_WIFI_STATE_IDLE               0
#define UPPER_WIFI_STATE_CONNECTING         1
#define UPPER_WIFI_STATE_CONNECTED          10
#define UPPER_WIFI_STATE_ERROR              4
#define UPPER_WIFI_STATE_CLOSED             12
#define UPPER_WIFI_RECV_BUF_SIZE            0x5b4
#define UPPER_WIFI_SEND_RING_CAP            0x3fc
#define UPPER_WIFI_EVAL_MOD                 0x3ef
#define UPPER_WIFI_EVAL_SCORE_OK            10000
#define UPPER_ROSTER_MAX_FRIENDS            64
#define UPPER_RES2D_PATH_MAX                127
#define UPPER_RES2D_TABLE_SLOTS             8
#define UPPER_RES2D_FILE_ALIGN_NEG          (-32)
#define UPPER_RES2D_SCREEN_W_FX             0x100000
#define UPPER_RES2D_SCREEN_H_FX             0x0c0000
#define UPPER_RES2D_SLOT_FREE               (-1)
#define UPPER_RES2D_CHILD_SIZE              0x5c
#define UPPER_RES2D_CHILD_BUF_SIZE          0x1000
#define UPPER_RES2D_CHILD_BUF_ALIGN         0x10
#define UPPER_CARD_WORK_SIZE                0x1458
#define UPPER_CARD_SLOT_STRIDE              52
#define UPPER_CARD_TASK_BUSY                0x6b
#define UPPER_FOG_SLOT_COUNT                3
#define UPPER_FOG_FPS_BASE                  30
#define UPPER_FOG_PALETTE_BYTES             0x20
#define UPPER_ORBIT_MAX_DURATION            150
#define UPPER_ACTOR_STAGE_RES_ALIGN         0x10
#define UPPER_ACTOR_STAGE_MODE_TARGET       8
#define UPPER_ACTOR_STAGE_MODE_UNSET        9
#define UPPER_MAP_DIR_COUNT                 4

/* ---- GameSpy Common / Socket / Base64 / Avail / Core Constants ---- */
#define GS_POLL_EVT_READ                    1
#define GS_POLL_EVT_WRITE                   8
#define GS_POLL_RES_READ                    0x41
#define GS_POLL_RES_WRITE                   8
#define GS_POLL_RES_ERR                     0x20
#define GS_BASE64_MASK_2BIT                 3
#define GS_BASE64_MASK_4BIT                 15
#define GS_BASE64_MASK_6BIT                 63
#define GS_BASE64_UPPER_MAX                 0x19
#define GS_BASE64_LOWER_MAX                 0x33
#define GS_BASE64_DIGIT_MAX                 0x3d
#define GS_BASE64_SYM0_VAL                  0x3e
#define GS_BASE64_SYM1_VAL                  0x3f
#define GS_AVAIL_MIN_REPLY_LEN              7
#define GS_AVAIL_MAGIC_LEN                  3
#define GS_AVAIL_PORT                       0x6cfc
#define GS_AVAIL_PKT_TYPE                   9
#define GS_AVAIL_TIMEOUT_MS                 0x7d0u
#define GS_AVAIL_STATUS_WAITING             0
#define GS_AVAIL_STATUS_AVAILABLE           1
#define GS_AVAIL_STATUS_UNAVAILABLE         2
#define GS_AVAIL_STATUS_TEMP_UNAVAIL        3
#define GS_SOCK_AF_INET                     2
#define GS_SOCK_DGRAM                       2
#define GS_SOCK_SHUTDOWN_BOTH               2
#define GS_TABLE_ASSERT_ENTER_LINE          0x71
#define GS_TABLE_ASSERT_REMOVE_LINE         0x82
#define GS_TABLE_ASSERT_LOOKUP_LINE         0x94
#define GS_CORE_ERR_OK                      0
#define GS_CORE_ERR_MEM                     1
#define GS_CORE_ERR_NOT_INIT                3
#define GS_CORE_ERR_NO_CONN                 4
#define GS_CORE_ERR_SEND_FAIL               8
#define GS_CORE_ERR_BAD_PARAM               10
#define GS_CORE_ERR_STATE_NOT_INIT          11
#define GS_CORE_ERR_MSG_TOO_BIG             12
#define GS_CORE_CONN_CLOSED                 3
#define GS_CORE_HEADER_BYTES                0x10

/* ---- GameSpy GP / GPI Constants ---- */
#define GP_ERR_OK                           0
#define GP_ERR_MEMORY                       1
#define GP_ERR_PARAM                        2
#define GP_ERR_NETWORK                      3
#define GP_ERR_SERVER                       4
#define GP_CONN_STATE_CONNECTED             2
#define GP_CONN_STATE_DISCONNECTED          4
#define GP_SOCK_STATE_WAIT                  0
#define GP_SOCK_STATE_CONNECTED             3
#define GP_SOCK_STATE_REFUSED               4
#define GP_ERR_CODE_UNEXPECTED              1
#define GP_ERR_CODE_SEND_FAIL               5
#define GP_ERR_CODE_CONN_REFUSED            0x107
#define GP_CALLBACK_COUNT                   9
#define GP_BUF_GROW_CHUNK                   0x800
#define GP_PEER_SEND_OVERHEAD               0x17u
#define GP_PEER_STATE_NONE                  0x64
#define GP_PEER_STATE_CONNECTING            0x67
#define GP_PEER_STATE_CONNECTED             0x69
#define GP_PEER_STATE_CLOSED                0x6a
#define GP_PEER_MSG_STATE_DONE              2
#define GP_PEER_MSG_TYPE_EXT                0x68
#define GP_PEER_TIMEOUT_SEC                 10000
#define GP_PEER_CONNECT_TIMEOUT_MS          10000
#define GP_PEER_GT2_CONNECT_OK              5
#define GP_PEER_STRUCT_SIZE                 0x50
#define GP_PEER_MSG_ELEM_SIZE               0x18
#define GP_CONN_STRUCT_SIZE                 0x634
#define GP_OP_STRUCT_SIZE                   0x24
#define GP_OP_TYPE_LOGIN                    0
#define GP_OP_TYPE_SEARCH                   3
#define GP_SEARCH_STRUCT_SIZE               0x154
#define GP_SEARCH_BUF_SIZE                  0x1000
#define GP_SEARCH_BUF_ALLOC                 0x1001
#define GP_BM_TYPE_MESSAGE                  1
#define GP_BM_TYPE_INFO_SYNC                0x69
#define GP_BM_FLAGS_INFO_SYNC               0xb00
#define GP_BM_MAX_BUF_LEN                   0xdad
#define GP_REASON_MAX_LEN                   0x401
#define GP_SEARCH_SIM_MORE_FLAG             0x601
#define GP_SOCK_WOULDBLOCK_A                (-6)
#define GP_SOCK_WOULDBLOCK_B                (-26)
#define GP_SOCK_WOULDBLOCK_C                (-76)
#define GP_DATE_MIN_YEAR                    1900
#define GP_DATE_MAX_YEAR                    2079
#define GP_DATE_MAX_MONTH                   6
#define GP_DATE_MAX_DAY                     6
#define GP_OFF_REASON_ERR                   48
#define GP_OFF_ADDBUDDY_CMD                 64
#define GP_OFF_ADDBUDDY_SESSKEY             76
#define GP_OFF_ADDBUDDY_NEWPID              88
#define GP_OFF_ADDBUDDY_REASON              104
#define GP_OFF_ADDBUDDY_FINAL               116
#define GPI_ASSERT_APPEND_CHAR_LINE         0x29
#define GPI_ASSERT_APPEND_STR_LINE0         0x55
#define GPI_ASSERT_APPEND_STR_LINE1         0x56
#define GPI_ASSERT_APPEND_STR_LINE2         0x57
#define GPI_ASSERT_PEER_BUF_LINE            0x11b
#define GPI_ASSERT_ERR_CB_LINE0             0x23
#define GPI_ASSERT_ERR_CB_LINE1             0x24
#define GPI_ASSERT_ERR_CB_LINE2             0x25
#define GPI_ASSERT_CHECK_CONN_LINE          0x33d
#define GPI_ASSERT_INT_TO_DATE_LINE         0xb7
#define GPI_ASSERT_DESTROY_OP_LINE          0xcd
#define GPI_ASSERT_ADD_PROFILE_LINE         0x2c8

/* ---- C++ Virtual Object Layouts ---- */
#ifdef __cplusplus
struct UpperAsyncLoadParent {
    u8 _pad00[0x1c];                        /* +0x00..+0x1b */
    void *active_task;                      /* +0x1c */
};

struct UpperAsyncLoadTask {
    virtual void v0();
    virtual void v1();
    virtual void on_complete();
    u32 _pad04[5];                          /* +0x04..+0x17 */
    UpperAsyncLoadParent *parent;           /* +0x18 */
    u32 _pad1c;                             /* +0x1c */
    s32 state;                              /* +0x20 */
    u32 _pad24[3];                          /* +0x24..+0x2f */
    s32 busy_flags;                         /* +0x30 */
    u32 _pad34[14];                         /* +0x34..+0x6b */
    s32 dst_buf;                            /* +0x6c */
    s32 _pad70;                             /* +0x70 */
    void (*done_cb)(s32);                   /* +0x74 */
    s32 cb_arg;                             /* +0x78 */
    s32 src_buf;                            /* +0x7c */
    s32 unpacked_size;                      /* +0x80 */
    s32 compress_mode;                      /* +0x84 */
};

typedef void (*UpperCardDoneCb)(s32);

struct UpperCardCopyTask {
    virtual void v0();
    virtual void v1();
    virtual void on_finish();
    u32 _pad04[7];                          /* +0x04..+0x1f */
    s32 slot_index;                         /* +0x20 */
    s32 state;                              /* +0x24 */
    void *payload_buf;                      /* +0x28 */
    s32 result_code;                        /* +0x2c */
    UpperCardDoneCb done_cb;                /* +0x30 */
    s32 commit_flag;                        /* +0x34 */
};

struct UpperLayoutPair {
    s32 first;
    s32 second;
    inline UpperLayoutPair(s32 a, s32 b) : first(a), second(b) {}
};

struct UpperLayoutTransform {
    s32 words[4];
};

struct UpperLayoutDesc {
    s32 primary_len;                        /* +0x00 */
    void *primary_src;                      /* +0x04 */
    s32 secondary_len;                      /* +0x08 */
    void *secondary_src;                    /* +0x0c */
    s32 min_x;                              /* +0x10 */
    s32 min_y;                              /* +0x14 */
    s32 max_x;                              /* +0x18 */
    s32 max_y;                              /* +0x1c */
    s32 item_count;                         /* +0x20 */
    UpperLayoutPair *items;                 /* +0x24 */
    u16 attr_a;                             /* +0x28 */
    u16 attr_b;                             /* +0x2a */
    s32 attr_c;                             /* +0x2c */
};

struct UpperLayoutObj {
    s32 primary_len;                        /* +0x00 */
    s32 secondary_len;                      /* +0x04 */
    u8 primary_buf[0x20];                   /* +0x08..+0x27 */
    u8 secondary_buf[0x10];                 /* +0x28..+0x37 */
    void *extra_handle;                     /* +0x38 */
    u16 attr_a;                             /* +0x3c */
    u16 attr_b;                             /* +0x3e */
    s32 attr_c;                             /* +0x40 */
};

struct UpperWifiSession {
    virtual void v0();
    virtual void v1();
    virtual void on_reset();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 get_heartbeat_tag();
    u8 _pad04[0x08];                        /* +0x04..+0x0b */
    s8 peer_active[16];                     /* +0x0c..+0x1b */
    s8 state;                               /* +0x1c */
    u8 _pad1d[0xe47];                       /* +0x1d..+0xe63 */
    u8 inet_work[0x68];                     /* +0xe64..+0xecb */
    u16 nick_utf16[26];                     /* +0xecc..+0xeff */
    u8 callback_block[0x14];                /* +0xf00..+0xf13 */
    void *user_ctx;                         /* +0xf14 */
    u8 _padf18;                             /* +0xf18 */
    s8 own_aid;                             /* +0xf19 */
    u8 _padf1a[2];                          /* +0xf1a..+0xf1b */
    s32 heartbeat_timer;                    /* +0xf1c */
    s32 peer_idle_ticks[4];                 /* +0xf20..+0xf2f */
    s32 timeout_enabled;                    /* +0xf30 */
};

struct UpperStageActorMgr {
    u8 _pad00[0x64];                        /* +0x00..+0x63 */
    s32 stage_mode;                         /* +0x64 */
};

struct UpperStageActor {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void on_pre_load();
    u8 _pad04[0x84];                        /* +0x04..+0x87 */
    void *res_data;                         /* +0x88 */
    u16 res_handle;                         /* +0x8c */
    u16 _pad8e;                             /* +0x8e */
    void *model_obj;                        /* +0x90 */
    s32 saved_mode;                         /* +0x94 */
};
#endif

/* ---- Upper Game / Engine C Struct Layouts ---- */

typedef struct UpperVec2 {
    s32 x;                                  /* +0x00 */
    s32 y;                                  /* +0x04 */
} UpperVec2;

typedef struct UpperVec3 {
    s32 x;                                  /* +0x00 */
    s32 y;                                  /* +0x04 */
    s32 z;                                  /* +0x08 */
} UpperVec3;

typedef struct UpperActorCombat {
    u8 _pad00[0x9c];                        /* +0x00..+0x9b */
    VecFx32 pos;                            /* +0x9c..+0xa7 */
    u8 _pad_a8[0x18];                       /* +0xa8..+0xbf */
    u16 yaw_angle;                          /* +0xc0 */
} UpperActorCombat;

typedef struct UpperEnemySlotObj {
    u8 _pad00[0x110];                       /* +0x000..+0x10f */
    u8 active_count;                        /* +0x110 */
} UpperEnemySlotObj;

typedef struct UpperEnemyMgr {
    u8 _pad00[0x20];                        /* +0x00..+0x1f */
    u8 sub_table[4];                        /* +0x20 */
} UpperEnemyMgr;

typedef struct UpperCombatActionPkt {
    u8 cmd;                                 /* +0x00 */
    u8 sub_flag;                            /* +0x01 */
    u8 kind;                                /* +0x02 */
    u8 param_count;                         /* +0x03 */
    s32 actor_id;                           /* +0x04 */
    s32 target_id;                          /* +0x08 */
    u8 elem_kind;                           /* +0x0c */
    u8 variant_id;                          /* +0x0d */
    u8 duration;                            /* +0x0e */
    u8 sub_param;                           /* +0x0f */
} UpperCombatActionPkt;

typedef struct UpperItemDropSlice6 {
    u8 bytes[6];
} UpperItemDropSlice6;

typedef struct UpperItemDropRaw14 {
    u8 bytes[14];
} UpperItemDropRaw14;

typedef struct UpperGridTileTable {
    u8 _pad00[0x10];                        /* +0x00..+0x0f */
    u8 tile_ids[8];                         /* +0x10..+0x17 */
} UpperGridTileTable;

typedef struct UpperRoomDesc {
    s32 words[5];                           /* +0x00..+0x13 */
} UpperRoomDesc;

typedef struct UpperRoomDirs {
    u16 angles[4];                          /* +0x00..+0x07 */
} UpperRoomDirs;

typedef struct UpperRoomNode {
    u8 _pad00[0x33];                        /* +0x00..+0x32 */
    u8 flags;                               /* +0x33 */
} UpperRoomNode;

typedef struct UpperMapController {
    u8 _pad00[0x16];                        /* +0x00..+0x15 */
    s8 current_room_id;                     /* +0x16 */
    u8 _pad17[0x0d];                        /* +0x17..+0x23 */
    s32 room_desc_words[5];                 /* +0x24..+0x37 */
} UpperMapController;

typedef struct UpperMapPathEntry {
    s32 room_id;                            /* +0x00 */
    u16 exit_dirs[4];                       /* +0x04..+0x0b */
    s8 door_flags[4];                       /* +0x0c..+0x0f */
    s8 exit_count;                          /* +0x10 */
    s8 _pad11[3];                           /* +0x11..+0x13 */
} UpperMapPathEntry;

typedef struct UpperMapPathLog {
    s8 entry_count;                         /* +0x00 */
    s8 _pad01[7];                           /* +0x01..+0x07 */
    s32 status;                             /* +0x08 */
    UpperMapPathEntry entries[1];           /* +0x0c */
} UpperMapPathLog;

typedef struct UpperEffectOut {
    s32 active;                             /* +0x00 */
    u8 _pad04[0xac];                        /* +0x04..+0xaf */
    s32 flags;                              /* +0xb0 */
} UpperEffectOut;

typedef struct UpperMagExpTable {
    u16 base_gain[4];                       /* +0x00..+0x07 */
    u16 thresh_6[6];                        /* +0x08..+0x13 */
    u16 mult_6[6];                          /* +0x14..+0x1f */
    u16 thresh_10[10];                      /* +0x20..+0x33 */
    u16 mult_10[10];                        /* +0x34..+0x47 */
    u8 _pad48[57];                          /* +0x48..+0x80 */
    u8 rate;                                /* +0x81 */
} UpperMagExpTable;

typedef struct UpperMagActor {
    u8 _pad00[0x154];                       /* +0x000..+0x153 */
    s16 gauge_points;                       /* +0x154 */
    u8 _pad156[0x4a];                       /* +0x156..+0x19f */
    u8 level_state[4];                      /* +0x1a0 */
} UpperMagActor;

typedef struct UpperTreeNode {
    void *vtable;                           /* +0x00 */
    s32 flags;                              /* +0x04 */
    u32 _pad08[2];                          /* +0x08..+0x0f */
    struct UpperTreeNode *prev_sibling;     /* +0x10 */
    struct UpperTreeNode *next_sibling;     /* +0x14 */
    struct UpperTreeNode *parent;           /* +0x18 */
    struct UpperTreeNode *first_child;      /* +0x1c */
} UpperTreeNode;

typedef struct UpperFsFileRaw {
    u32 _pad00[9];                          /* +0x00..+0x23 */
    u32 start_offset;                       /* +0x24 */
    u32 end_offset;                         /* +0x28 */
    u32 _pad2c[7];                          /* +0x2c..+0x47 */
} UpperFsFileRaw;                           /* 0x48 (72) bytes */

typedef struct UpperCompHeader {
    u32 magic;                              /* +0x00 */
    u32 flags;                              /* +0x04 */
    u32 unpacked_size;                      /* +0x08 */
    u32 mode;                               /* +0x0c */
} UpperCompHeader;

typedef struct UpperRingBuffer {
    u32 _pad00;                             /* +0x00 */
    u8 *data;                               /* +0x04 */
    s32 capacity;                           /* +0x08 */
    s32 read_pos;                           /* +0x0c */
    u32 _pad10[2];                          /* +0x10..+0x17 */
    u8 *scratch_buf;                        /* +0x18 */
    u32 _pad1c;                             /* +0x1c */
    s32 error_flag;                         /* +0x20 */
} UpperRingBuffer;

typedef struct UpperWirelessLink {
    u8 _pad00[0x1c];                        /* +0x00..+0x1b */
    u8 send_ring[0x30];                     /* +0x1c..+0x4b */
    s32 role_mode;                          /* +0x4c */
    void *tx_buf;                           /* +0x50 */
    u16 tx_len;                             /* +0x54 */
    u16 _pad56;                             /* +0x56 */
    s32 tx_pending;                         /* +0x58 */
} UpperWirelessLink;

typedef struct UpperKeypadState {
    u16 cur;                                /* +0x00 */
    u16 delay;                              /* +0x02 */
    u16 rate;                               /* +0x04 */
    u16 rep;                                /* +0x06 */
    u16 rel;                                /* +0x08 */
    u16 trig;                               /* +0x0a */
    u16 prev;                               /* +0x0c */
} UpperKeypadState;

typedef struct UpperTouchSample {
    u16 x;                                  /* +0x00 */
    u16 y;                                  /* +0x02 */
    u16 touch;                              /* +0x04 */
    u16 valid;                              /* +0x06 */
} UpperTouchSample;

typedef struct UpperTouchState {
    s32 released;                           /* +0x00 */
    s32 prev_touch;                         /* +0x04 */
    s32 repeated;                           /* +0x08 */
    s32 triggered;                          /* +0x0c */
    u16 x;                                  /* +0x10 */
    u16 y;                                  /* +0x12 */
    u16 touch;                              /* +0x14 */
    u16 valid;                              /* +0x16 */
} UpperTouchState;

typedef struct UpperWifiMatchMgr {
    u8 _pad00[0x0c];                        /* +0x000..+0x00b */
    u8 peer_joined[16];                     /* +0x00c..+0x01b */
    u8 state;                               /* +0x01c */
    u8 error_state;                         /* +0x01d */
    u8 _pad1e[2];                           /* +0x01e..+0x01f */
    s32 peer_send_rings[4];                 /* +0x020..+0x02f */
    s32 ring_pool;                          /* +0x030 */
    s32 _pad34;                             /* +0x034 */
    s32 peer_recv_bufs[4];                  /* +0x038..+0x047 */
    u8 _pad48[0xed1];                       /* +0x048..+0xf18 */
    s8 own_aid;                             /* +0xf19 */
    u8 sync_ready;                          /* +0xf1a */
    u8 _padf1b[0x39];                       /* +0xf1b..+0xf53 */
    s32 match_seed;                         /* +0xf54 */
} UpperWifiMatchMgr;

typedef struct UpperColNeighborSub {
    s32 sub_tag;                            /* +0x00 (+0x08) */
    s32 disp_x;                             /* +0x04 (+0x0c) */
    s32 disp_y;                             /* +0x08 (+0x10) */
    s32 _pad0c[13];                         /* +0x0c..+0x3f */
    s32 owner_group;                        /* +0x40 (+0x48) */
} UpperColNeighborSub;

typedef struct UpperColNeighborNode {
    s32 _pad00;                             /* +0x00 */
    struct UpperColNeighborNode *next;      /* +0x04 */
    UpperColNeighborSub sub;                /* +0x08..+0x4b */
} UpperColNeighborNode;

typedef struct UpperColBodyMask {
    u32 _pad00[3];                          /* +0x00..+0x0b */
    u32 layer_masks[2];                     /* +0x0c..+0x13 */
} UpperColBodyMask;

typedef struct UpperColListNode {
    s32 _pad00[3];                          /* +0x00..+0x0b */
    UpperColBodyMask *body;                 /* +0x0c */
    s32 _pad10;                             /* +0x10 */
    struct UpperColListNode *next;          /* +0x14 */
} UpperColListNode;

typedef struct UpperColWorld {
    u8 _pad000[0x97c];                      /* +0x000..+0x97b */
    UpperColListNode *dynamic_list;         /* +0x97c (2428) */
    u8 _pad980[0x14];                       /* +0x980..+0x993 */
    UpperColListNode *static_list;          /* +0x994 (2452) */
    u8 _pad998[0x14];                       /* +0x998..+0x9ab */
    UpperColListNode *trigger_list;         /* +0x9ac (2476) */
} UpperColWorld;

typedef struct UpperColBlock32 {
    u32 words[8];
} UpperColBlock32;

typedef struct UpperColBlock36 {
    u32 words[9];
} UpperColBlock36;

typedef struct UpperColPayload {
    u8 kind_a;                              /* +0x00 */
    u8 kind_b;                              /* +0x01 */
    u8 pad_c;                               /* +0x02 */
    u8 pad_d;                               /* +0x03 */
    UpperVec2 contact_vec;                  /* +0x04..+0x0b */
    UpperColBlock36 body;                   /* +0x0c..+0x2f */
    u32 rule_x;                             /* +0x30 */
    u32 rule_y;                             /* +0x34 */
    u32 owner_id;                           /* +0x38 */
    UpperVec2 tail_vec;                     /* +0x3c..+0x43 */
} UpperColPayload;

typedef struct UpperColRule {
    u32 rule_x;                             /* +0x00 */
    u32 rule_y;                             /* +0x04 */
    u32 _pad08;                             /* +0x08 */
    u32 body_head;                          /* +0x0c */
    UpperColBlock32 block;                  /* +0x10..+0x2f */
    u32 flags;                              /* +0x30 */
} UpperColRule;

typedef struct UpperColOwner {
    u32 owner_id;                           /* +0x00 */
    u32 _pad04[5];                          /* +0x04..+0x17 */
    UpperVec2 tail_vec;                     /* +0x18..+0x1f */
} UpperColOwner;

typedef struct UpperColResultNode {
    u32 _pad00[2];                          /* +0x00..+0x07 */
    UpperColPayload data;                   /* +0x08 */
} UpperColResultNode;

typedef struct UpperColShape {
    s32 shape_type;                         /* +0x00: 0=circle, 1=AABB, 2=OBB */
    s32 params[8];                          /* +0x04..+0x23 */
} UpperColShape;

typedef struct UpperColBoundCircle {
    UpperVec2 center;                       /* +0x00..+0x07 */
    s32 radius;                             /* +0x08 */
} UpperColBoundCircle;

typedef struct UpperColMassBody {
    u32 _pad00[2];                          /* +0x00..+0x07 */
    s32 inv_mass;                           /* +0x08 */
    UpperColShape shape;                    /* +0x0c */
} UpperColMassBody;

typedef struct UpperFriendKeyRecord {
    u32 word_a;                             /* +0x00 */
    u32 word_b;                             /* +0x04 */
    u32 word_c;                             /* +0x08 */
} UpperFriendKeyRecord;                     /* 12 bytes */

typedef struct UpperFriendText10 {
    u16 chars[10];
} UpperFriendText10;

typedef struct UpperFriendExtra8 {
    u16 chars[8];
} UpperFriendExtra8;

typedef struct UpperFriendMetadata {
    s8 flag_a;                              /* +0x00 */
    s8 flag_b;                              /* +0x01 */
    s8 flag_c;                              /* +0x02 */
    s8 flag_d;                              /* +0x03 */
    u16 short_e;                            /* +0x04 */
    u16 short_f;                            /* +0x06 */
    u64 friend_key;                         /* +0x08..+0x0f */
    UpperFriendText10 nick;                 /* +0x10..+0x23 */
    UpperFriendExtra8 comment;              /* +0x24..+0x33 */
} UpperFriendMetadata;                      /* 52 bytes */

typedef struct UpperAudioCtx {
    u32 _pad00[3];                          /* +0x00..+0x0b */
    s32 slot_count;                         /* +0x0c */
    void **data_buffers;                    /* +0x10 */
    void **archive_slots;                   /* +0x14 */
    u32 _pad18;                             /* +0x18 */
    u32 *bank_handles;                      /* +0x1c */
    u8 heap_state[0x94];                    /* +0x20..+0xb3 */
    u8 *stream_records;                     /* +0xb4 */
    u8 _padb8[0x54];                        /* +0xb8..+0x10b */
    u32 mute_flag;                          /* +0x10c */
} UpperAudioCtx;

typedef struct UpperPaletteData {
    s32 _pad00;                             /* +0x00 */
    s32 _pad04;                             /* +0x04 */
    u32 byte_size;                          /* +0x08 */
    void *pixel_buf;                        /* +0x0c */
} UpperPaletteData;

typedef struct UpperPaletteBank {
    s32 _pad00;                             /* +0x00 */
    UpperPaletteData *palettes[3];          /* +0x04..+0x0f */
    u8 vram_proxies[60];                    /* +0x10..+0x4b (3 x 20B) */
} UpperPaletteBank;

typedef struct UpperSpriteRecord {
    u32 _pad00[3];                          /* +0x00..+0x0b */
    UpperPaletteData *pal_data;             /* +0x0c */
    u8 _pad10[0x2c];                        /* +0x10..+0x3b */
    u8 vram_proxy[20];                      /* +0x3c..+0x4f */
} UpperSpriteRecord;

typedef struct UpperRes2dSlot {
    void **res_buffers;                     /* +0x00 */
    u32 tag;                                /* +0x04 */
    s32 slot_index;                         /* +0x08 */
    u32 handle;                             /* +0x0c */
    u32 done_a;                             /* +0x10 */
    u32 done_b;                             /* +0x14 */
    u32 active;                             /* +0x18 */
    void *task_ncgr;                        /* +0x1c */
    void *task_ncer;                        /* +0x20 */
} UpperRes2dSlot;

typedef struct UpperRes2dTable {
    UpperRes2dSlot **slots;                 /* +0x00 */
} UpperRes2dTable;

typedef struct UpperRes2dChannel {
    u32 _pad00[2];                          /* +0x00..+0x07 */
    u32 ready_flag;                         /* +0x08 */
    void *raw_buf;                          /* +0x0c */
    u32 _pad10[2];                          /* +0x10..+0x17 */
    u8 cell_bank_proxy[0x10];               /* +0x18..+0x27 */
    void *anim_bank_ptr;                    /* +0x28 */
    u32 _pad2c[3];                          /* +0x2c..+0x37 */
    u32 pending_flag;                       /* +0x38 */
} UpperRes2dChannel;

typedef struct UpperRes2dGlobalState {
    u8 _pad00[0x50];                        /* +0x00..+0x4f */
    u32 shutdown_flag;                      /* +0x50 */
} UpperRes2dGlobalState;

typedef struct UpperRes2dChild {
    void *work_buf;                         /* +0x00 */
    u8 _pad04[0x14];                        /* +0x04..+0x17 */
    u8 char_proxy[0x24];                    /* +0x18..+0x3b */
    u8 pal_proxy[0x20];                     /* +0x3c..+0x5b */
} UpperRes2dChild;

typedef struct UpperRes2dManager {
    UpperRes2dChild *child;                 /* +0x00 */
    u32 max_slots;                          /* +0x04 */
    s32 active_id;                          /* +0x08 */
    u32 state_a;                            /* +0x0c */
    u32 state_b;                            /* +0x10 */
    u32 state_c;                            /* +0x14 */
    u32 state_d;                            /* +0x18 */
    u32 state_e;                            /* +0x1c */
    u32 state_f;                            /* +0x20 */
} UpperRes2dManager;

typedef struct UpperRes2dBundle {
    u32 _pad00[3];                          /* +0x00..+0x0b */
    void *pal_bank;                         /* +0x0c */
    u32 *char_bank;                         /* +0x10 */
    u32 *cell_bank;                         /* +0x14 */
    u32 param_a;                            /* +0x18 */
    u32 param_b;                            /* +0x1c */
    u32 _pad20[6];                          /* +0x20..+0x37 */
} UpperRes2dBundle;                         /* 56 bytes */

typedef struct UpperRes2dTarget {
    u32 _pad00[2];                          /* +0x00..+0x07 */
    u32 param_a;                            /* +0x08 */
    u32 param_b;                            /* +0x0c */
    u32 cell_metric;                        /* +0x10 */
    u32 char_metric;                        /* +0x14 */
} UpperRes2dTarget;

typedef struct UpperRender2dSurface {
    u32 origin_x;                           /* +0x00 */
    u32 origin_y;                           /* +0x04 */
    u32 width_fx;                           /* +0x08 */
    u32 height_fx;                          /* +0x0c */
    u32 _pad10;                             /* +0x10 */
    u32 screen_id;                          /* +0x14 */
    u32 _pad18[4];                          /* +0x18..+0x27 */
    u32 cb_begin;                           /* +0x28 */
    u32 cb_end;                             /* +0x2c */
    u32 _pad30;                             /* +0x30 */
    u32 cb_flush;                           /* +0x34 */
} UpperRender2dSurface;

typedef struct UpperRes2dDrawAsset {
    u32 _pad00[5];                          /* +0x00..+0x13 */
    void *cell_bank;                        /* +0x14 */
    u8 char_proxy[0x24];                    /* +0x18..+0x3b */
    u8 pal_proxy[0x20];                     /* +0x3c..+0x5b */
} UpperRes2dDrawAsset;

typedef struct UpperSpriteDrawCmd {
    u16 cell_index;                         /* +0x00 */
    u16 _pad02;                             /* +0x02 */
    u16 depth_or_prio;                      /* +0x04 */
    u16 _pad06;                             /* +0x06 */
    u32 pos_x;                              /* +0x08 */
    u32 pos_y;                              /* +0x0c */
} UpperSpriteDrawCmd;

typedef struct UpperCardSlotEntry {
    u8 byte_a;                              /* +0x00 */
    u8 byte_b;                              /* +0x01 */
    u8 byte_c;                              /* +0x02 */
    u8 byte_d;                              /* +0x03 */
    u16 half_a;                             /* +0x04 */
    u16 half_b;                             /* +0x06 */
    u32 word_a;                             /* +0x08 */
    u32 word_b;                             /* +0x0c */
    u16 tag_a;                              /* +0x10 */
    u8 _pad12[16];                          /* +0x12..+0x21 */
    u16 tag_b;                              /* +0x22 */
    u8 sub_rec[16];                         /* +0x24..+0x33 */
} UpperCardSlotEntry;                       /* 52 bytes */

typedef struct UpperCardWorkspace {
    u32 _pad00;                             /* +0x000 */
    u16 header_a;                           /* +0x004 */
    u8 _pad06[0x10];                        /* +0x006..+0x015 */
    u16 header_b;                           /* +0x016 */
    u8 _pad18[0x340];                       /* +0x018..+0x357 */
    UpperCardSlotEntry slots[64];           /* +0x358..+0x1057 */
    u8 _pad1058[0x400];                     /* +0x1058..+0x1457 */
} UpperCardWorkspace;                       /* 0x1458 bytes */

typedef struct UpperFogPreset {
    u8 hdr_a;                               /* +0x00 */
    u8 hdr_b;                               /* +0x01 */
    u8 _pad02[2];                           /* +0x02..+0x03 */
    s32 depth_val;                          /* +0x04 */
    u8 color_bytes[4];                      /* +0x08..+0x0b */
    u8 table_bytes[32];                     /* +0x0c..+0x2b */
} UpperFogPreset;                           /* 0x2c bytes */

typedef struct UpperFogSlot {
    UpperFogPreset preset;                  /* +0x00..+0x2b */
    s32 active;                             /* +0x2c */
} UpperFogSlot;                             /* 0x30 bytes */

typedef struct UpperFogController {
    UpperFogSlot slots[3];                  /* +0x000..+0x08f */
    UpperFogPreset target_preset;           /* +0x090..+0x0bb */
    UpperFogPreset start_preset;            /* +0x0bc..+0x0e7 */
    UpperFogPreset current_preset;          /* +0x0e8..+0x113 */
    s32 initialized;                        /* +0x114 */
    s32 blending;                           /* +0x118 */
    s32 blend_step;                         /* +0x11c */
    s32 blend_t;                            /* +0x120 */
} UpperFogController;

typedef struct UpperOrbitMover {
    u32 _pad00;                             /* +0x00 */
    u32 active_flag;                        /* +0x04 */
} UpperOrbitMover;

typedef struct UpperOrbitOwner {
    u32 _pad00[2];                          /* +0x00..+0x07 */
    UpperOrbitMover *mover;                 /* +0x08 */
    s32 owner_state_id;                     /* +0x0c */
    u32 _pad10[8];                          /* +0x10..+0x2f */
    s32 mode_active;                        /* +0x30 */
} UpperOrbitOwner;

typedef struct UpperOrbitCtrl {
    u32 _pad00;                             /* +0x00 */
    s16 direction;                          /* +0x04 */
    u16 _pad06;                             /* +0x06 */
    s32 timer;                              /* +0x08 */
    UpperOrbitOwner *owner;                 /* +0x0c */
} UpperOrbitCtrl;

/* ---- GameSpy Common / DArray / HashTable / Socket / Avail / Core Structs ---- */

typedef s32 (*GsCompareFn)(const void *, const void *);
typedef s32 (*GsHashFn)(const void *, s32);

typedef struct GsArray {
    s32 count;                              /* +0x00 */
    s32 capacity;                           /* +0x04 */
    s32 elem_size;                          /* +0x08 */
    s32 grow_by;                            /* +0x0c */
    void (*elem_free)(void *);              /* +0x10 */
    u32 data_addr;                          /* +0x14 */
} GsArray;

typedef struct GsHashTable {
    GsArray **buckets;                      /* +0x00 */
    s32 num_buckets;                        /* +0x04 */
    void *free_fn;                          /* +0x08 */
    GsHashFn hash_fn;                       /* +0x0c */
    void *comp_fn;                          /* +0x10 */
} GsHashTable;

typedef struct GsPollRecord {
    u32 sock_fd;                            /* +0x00 */
    s16 events;                             /* +0x04 */
    s16 revents;                            /* +0x06 */
} GsPollRecord;

typedef struct GsAvailCheckState {
    s32 status;                             /* +0x00 */
    s32 socket;                             /* +0x04 */
    u8 addr_len;                            /* +0x08 */
    u8 addr_family;                         /* +0x09 */
    u16 server_port;                        /* +0x0a */
    u32 server_ip;                          /* +0x0c */
    s8 pkt_type;                            /* +0x10 */
    s8 pkt_reserved[4];                     /* +0x11..+0x14 */
    char pkt_gamename[0x3b];                /* +0x15..+0x4f */
    s32 packet_len;                         /* +0x50 */
    u32 last_send_time;                     /* +0x54 */
    s32 retry_count;                        /* +0x58 */
} GsAvailCheckState;

typedef struct GsCoreTag16 {
    s8 bytes[16];
} GsCoreTag16;

typedef struct GsCoreConnEntry {
    s32 ip;                                 /* +0x00 */
    u16 port;                               /* +0x04 */
    u16 _pad06;                             /* +0x06 */
    s32 gt2_conn;                           /* +0x08 */
} GsCoreConnEntry;

typedef struct GsCoreTaskEntry {
    GsCoreTag16 header_tag;                 /* +0x00..+0x0f */
    GsCoreTag16 task_name;                  /* +0x10..+0x1f */
    GsArray *pending_msgs;                  /* +0x20 */
    void (*on_closed)(s32, s32, s32, s32);  /* +0x24 */
    s32 on_connect_cb;                      /* +0x28 */
    s32 on_accept_cb;                       /* +0x2c */
    void (*on_recv)(s32, s32, s32, s32);    /* +0x30 */
    s32 on_shutdown_cb;                     /* +0x34 */
    s32 user_param;                         /* +0x38 */
} GsCoreTaskEntry;

typedef struct GsCoreState {
    s32 gt2_socket;                         /* +0x00 */
    GsArray *conn_array;                    /* +0x04 */
    GsArray *task_array;                    /* +0x08 */
    s32 initialized;                        /* +0x0c */
    s32 _pad10;                             /* +0x10 */
    void (*default_on_closed)(s32, s32, s32, s32); /* +0x14 */
    void (*default_on_recv)(s32, s32, s32, s32);   /* +0x18 */
    u32 _pad1c[4];                          /* +0x1c..+0x2b */
    s32 default_param;                      /* +0x2c */
} GsCoreState;

/* ---- GameSpy GP / GPI Presence Structs ---- */

typedef struct GpiCallbackSlot {
    s32 callback;                           /* +0x00 */
    s32 user_data;                          /* +0x04 */
} GpiCallbackSlot;

typedef struct GpiCallbackNode {
    GpiCallbackSlot slot;                   /* +0x00..+0x07 */
    void *arg_data;                         /* +0x08 */
    s32 is_error;                           /* +0x0c */
    s32 op_id;                              /* +0x10 */
    struct GpiCallbackNode *next;           /* +0x14 */
} GpiCallbackNode;                          /* 0x18 bytes */

typedef struct GpiErrorCbArg {
    s32 result;                             /* +0x00 */
    s32 error_code;                         /* +0x04 */
    void *error_string;                     /* +0x08 */
    s32 fatal;                              /* +0x0c */
} GpiErrorCbArg;

typedef struct GpiBuffer {
    char *data;                             /* +0x00 */
    s32 capacity;                           /* +0x04 */
    s32 length;                             /* +0x08 */
    s32 consumed;                           /* +0x0c */
} GpiBuffer;                                /* 0x10 bytes */

typedef struct GpiInfoKeyVal {
    void *key;                              /* +0x00 */
    void *value;                            /* +0x04 */
} GpiInfoKeyVal;

typedef struct GpiSearchData {
    s32 type;                               /* +0x00 */
    s32 sock_fd;                            /* +0x04 */
    void *input_buf_alt;                    /* +0x08 */
    s32 state_a;                            /* +0x0c */
    s32 state_b;                            /* +0x10 */
    s32 state_c;                            /* +0x14 */
    void *buffer;                           /* +0x18 */
    s32 buf_size;                           /* +0x1c */
    s32 buf_len;                            /* +0x20 */
    s32 buf_pos;                            /* +0x24 */
    u8 _pad28[0x118];                       /* +0x28..+0x13f */
    s32 extra_a;                            /* +0x140 */
    s32 extra_b;                            /* +0x144 */
    u8 _pad148[0x0c];                       /* +0x148..+0x153 */
} GpiSearchData;                            /* 0x154 bytes */

typedef struct GpiOperation {
    s32 type;                               /* +0x00 */
    void *data;                             /* +0x04 */
    s32 blocking;                           /* +0x08 */
    GpiCallbackSlot callback;               /* +0x0c..+0x13 */
    s32 state;                              /* +0x14 */
    s32 id;                                 /* +0x18 */
    s32 result;                             /* +0x1c */
    struct GpiOperation *next;              /* +0x20 */
} GpiOperation;                             /* 0x24 bytes */

typedef struct GpiPeerMsgNode {
    s32 state;                              /* +0x00 */
    s32 user_param;                         /* +0x04 */
    s32 callback;                           /* +0x08 */
    struct GpiPeerMsgNode *next;            /* +0x0c */
    s32 msg_type;                           /* +0x10 */
    u32 timeout_ms;                         /* +0x14 */
} GpiPeerMsgNode;

typedef struct GpiPeer {
    s32 state;                              /* +0x00 */
    s32 initiated;                          /* +0x04 */
    s32 ip;                                 /* +0x08 */
    u16 port;                               /* +0x0c */
    u16 _pad0e;                             /* +0x0e */
    s32 profile_id;                         /* +0x10 */
    s32 timeout_sec;                        /* +0x14 */
    s32 _pad18;                             /* +0x18 */
    GpiBuffer in_buf;                       /* +0x1c..+0x2b */
    GpiBuffer out_buf;                      /* +0x2c..+0x3b */
    GsArray *messages;                      /* +0x3c */
    GpiPeerMsgNode *msg_head;               /* +0x40 */
    GpiPeerMsgNode *msg_first;              /* +0x44 */
    GpiPeerMsgNode *msg_last;               /* +0x48 */
    struct GpiPeer *next;                   /* +0x4c */
} GpiPeer;                                  /* 0x50 bytes */

typedef struct GpiBuddyStatus {
    s32 status_code;                        /* +0x00 */
    s32 _pad04;                             /* +0x04 */
    void *status_str;                       /* +0x08 */
    void *location_str;                     /* +0x0c */
} GpiBuddyStatus;

typedef struct GpiBuddyStatusInfo {
    s32 status_code;                        /* +0x00 */
    s32 _pad04;                             /* +0x04 */
    void *rich_status;                      /* +0x08 */
    void *game_type;                        /* +0x0c */
    void *game_variant;                     /* +0x10 */
    void *game_mapname;                     /* +0x14 */
    u32 _pad18;                             /* +0x18 */
    s32 buddy_ip;                           /* +0x1c */
    u16 buddy_port;                         /* +0x20 */
    u16 _pad22;                             /* +0x22 */
    u32 _pad24[5];                          /* +0x24..+0x37 */
    GsArray *ext_keys;                      /* +0x38 */
} GpiBuddyStatusInfo;

typedef struct GpiBuddyStatusExtAddr {
    u8 _pad00[0x1c];                        /* +0x00..+0x1b */
    s32 buddy_ip;                           /* +0x1c */
    u16 buddy_port;                         /* +0x20 */
} GpiBuddyStatusExtAddr;

typedef struct GpiInfoCacheData {
    void *nick;                             /* +0x00 */
    void *uniquenick;                       /* +0x04 */
    void *email;                            /* +0x08 */
    void *first_name;                       /* +0x0c */
    void *last_name;                        /* +0x10 */
    void *homepage;                         /* +0x14 */
    u32 _pad18[44];                         /* +0x18..+0xc7 */
    void *aim_name;                         /* +0xc8 */
    u32 _padcc[9];                          /* +0xcc..+0xef */
} GpiInfoCacheData;                         /* 0xf0 bytes */

typedef struct GpiInfoCacheRaw {
    s32 words[60];                          /* 0xf0 bytes */
} GpiInfoCacheRaw;

typedef struct GpiProfile {
    s32 profile_id;                         /* +0x00 */
    s32 user_id;                            /* +0x04 */
    GpiBuddyStatus *buddy_status;           /* +0x08 */
    GpiBuddyStatusInfo *buddy_status_info;  /* +0x0c */
    GpiInfoCacheData *cache;                /* +0x10 */
    void *auth_sig;                         /* +0x14 */
    s32 request_count;                      /* +0x18 */
    void *peer_sig;                         /* +0x1c */
} GpiProfile;                               /* 0x20 bytes */

typedef struct GpiProfileTableState {
    GsHashTable *table;                     /* +0x00 (+0x5c8) */
    s32 num_profiles;                       /* +0x04 (+0x5cc) */
} GpiProfileTableState;

typedef struct GpiConnection {
    u8 error_string[0x100];                 /* +0x000..+0x0ff */
    s32 info_caching;                       /* +0x100 */
    s32 info_caching_buddy_only;            /* +0x104 */
    s32 simulation;                         /* +0x108 */
    s32 firewall;                           /* +0x10c */
    u8 _pad110[0x88];                       /* +0x110..+0x197 */
    s32 sess_key;                           /* +0x198 */
    s32 _pad19c;                            /* +0x19c */
    s32 own_profile_id;                     /* +0x1a0 */
    s32 partner_id;                         /* +0x1a4 */
    GpiCallbackSlot callbacks[9];           /* +0x1a8..+0x1ef */
    s32 cm_socket;                          /* +0x1f0 */
    s32 connect_state;                      /* +0x1f4 */
    u8 _pad1f8[0x18];                       /* +0x1f8..+0x20f */
    GpiBuffer socket_out_buf;               /* +0x210..+0x21f */
    u8 peer_header[0x14];                   /* +0x220..+0x233 */
    s32 next_op_id;                         /* +0x234 */
    s32 num_searches;                       /* +0x238 */
    u8 _pad23c[0x37c];                      /* +0x23c..+0x5b7 */
    s32 error_code;                         /* +0x5b8 */
    s32 fatal_error;                        /* +0x5bc */
    s32 disk_cache;                         /* +0x5c0 */
    GpiOperation *operation_list;           /* +0x5c4 */
    GpiProfileTableState profiles;          /* +0x5c8..+0x5cf */
    s32 num_buddies;                        /* +0x5d0 */
    GpiPeer *peer_list;                     /* +0x5d4 */
    GpiCallbackNode *callback_head;         /* +0x5d8 */
    GpiCallbackNode *callback_tail;         /* +0x5dc */
    GpiBuffer update_pro_buf;               /* +0x5e0..+0x5ef */
    GpiBuffer update_ui_buf;                /* +0x5f0..+0x5ff */
    u32 _pad600[2];                         /* +0x600..+0x607 */
    s32 product_id;                         /* +0x608 */
    s32 namespace_id;                       /* +0x60c */
    u8 _pad610[0x24];                       /* +0x610..+0x633 */
} GpiConnection;                            /* 0x634 bytes */

typedef struct GpConnectResp {
    s32 words[8];
} GpConnectResp;

typedef struct GpDeleteProfileResp {
    s32 result;                             /* +0x00 */
    s32 profile_id;                         /* +0x04 */
} GpDeleteProfileResp;

/* ---- Global Data Bridges (preserve exact twin relocation symbols) ---- */
#define g_SinCosTableAlt                    UNK_020ed83c
#define g_SinCosTable                       DAT_020ed83c
#define g_BurstTimingTable                  DAT_020f5848
#define g_BurstTimingVecA                   UNK_020f5890
#define g_BurstTimingVecB                   UNK_020f589c
#define g_MapDirAngles                      UNK_020f59b0
#define g_StageActorResPath                 UNK_020f59b8
#define g_DwcKeyPszRnd                      DAT_020f5b90
#define g_DwcKeyFriendHi                    DAT_020f5b98
#define g_DwcKeyFriendLo                    DAT_020f5ba0
#define g_ZeroVec2                          DAT_020f5bfc
#define g_SubScreenOrigin                   DAT_020f5c10
#define g_Base64UrlSymTable                 DAT_020f5c78
#define g_Base64BracketSymTable             DAT_020f5c7c
#define g_Base64StdSymTable                 DAT_020f5c80
#define g_TreeNodeVtable                    DAT_020fc88c
#define g_TreeNodeVtableAlt                 UNK_020fc88c
#define g_TouchRepeatCounter                DAT_020fc964
#define g_ExtNclrA                          DAT_020fcaa8
#define g_ExtNclrB                          DAT_020fcab0
#define g_ExtNcer                           DAT_020fcab8
#define g_ExtNcgr                           DAT_020fcac0
#define g_Render2dFlags                     DAT_020fcb20
#define g_Render2dFlagsAlt                  D_020fcb20
#define g_CardCopyTaskVtable                DAT_020fcba0
#define g_GsTableEnterFuncName              DAT_020fcbcc
#define g_GsTableRemoveFuncName             DAT_020fcbe4
#define g_GsTableLookupFuncName             DAT_020fcbf0
#define g_GsHashTableFileName               DAT_020fcc24
#define g_GsTableParamName                  DAT_020fcc50
#define g_GsAvailHostFmt                    DAT_020fcd44
#define g_GsAvailReplyMagic                 DAT_020fcd68
#define g_GpiErrNoCallback                  DAT_020fcd90
#define g_GpiEmptyString                    DAT_020fcda0
#define g_GpiErrDisconnected                DAT_020fcda4
#define g_GpiErrInvalidMessage              DAT_020fceb8
#define g_GpiCmdAuthAdd                     DAT_020fd0c8
#define g_GpiKeySessKey                     DAT_020fd0d4
#define g_GpiKeyFromProfileId               DAT_020fd0e0
#define g_GpiKeySig                         DAT_020fd0f0
#define g_GpiKeyFinal                       DAT_020fd0f8
#define g_GpiCmdBm                          DAT_020fd100
#define g_GpiKeyMsg                         DAT_020fd154
#define g_GpiKeyTarget                      DAT_020fd23c
#define g_GpiEmptyBuddyMsg                  DAT_020fd240
#define g_GpiErrInvalidProfile              DAT_020fd244
#define g_GpiAppendCharFuncName             DAT_020fd31c
#define g_GpiAppendStrLenFuncName           DAT_020fd334
#define g_GpiSendPeerBufFuncName            DAT_020fd350
#define g_GpiOutBufAssertExpr               DAT_020fd370
#define g_GpiBufferFileName                 DAT_020fd388
#define g_GpiBufErrOom                      DAT_020fd394
#define g_GpiStrNotNullExpr                 DAT_020fd3a4
#define g_GpiStrLenNonNegExpr               DAT_020fd3b4
#define g_GpiErrSocketSend                  DAT_020fd3c8
#define g_GpiPeerOutBufExpr                 DAT_020fd3f0
#define g_GpiPeerTagMsg                     DAT_020fd4b8
#define g_GpiPeerTagM                       DAT_020fd4c0
#define g_GpiPeerTagLen                     DAT_020fd4c4
#define g_GpiCallErrCbFuncName              DAT_020fd4dc
#define g_GpiConnNotNullExpr                DAT_020fd4f4
#define g_GpiCallbackFileName               DAT_020fd508
#define g_GpiResultNotOkExpr                DAT_020fd518
#define g_GpiFatalBoolExpr                  DAT_020fd530
#define g_GpiCbErrOom                       DAT_020fd560
#define g_GpiCheckConnectFuncName           DAT_020fd5b4
#define g_GpiConnectFileName                DAT_020fd754
#define g_GpiErrConnRefused                 DAT_020fd9d0
#define g_GpiStateConnExpr                  DAT_020fd9f8
#define g_GpiIntToDateFuncName              DAT_020fda28
#define g_GpiInfoFileName                   DAT_020fda4c
#define g_GpiErrInvalidDate                 DAT_020fda58
#define g_GpiValidDateExpr                  DAT_020fda68
#define g_GpiKeyProfileId                   DAT_020fdab8
#define g_GpiCmdUpdatePro                   DAT_020fdbdc
#define g_GpiKeyPartnerId                   DAT_020fdbf4
#define g_GpiKeyFinalInfo                   DAT_020fdc00
#define g_GpiCmdUpdateUi                    DAT_020fdc08
#define g_GpiCmdGetProfile                  DAT_020fdd48
#define g_GpiKeyOpId                        DAT_020fdd60
#define g_GpiErrInvalidKeyNameAlt           D_020fdd78
#define g_GpiErrInvalidKeyName              DAT_020fdd78
#define g_GpiErrInvalidKeyValue             D_020fdd8c
#define g_GpiDestroyOpFuncName              DAT_020fddb0
#define g_GpiOperationFileName              DAT_020fde00
#define g_GpiOpErrOom                       DAT_020fde38
#define g_GpiNumSearchesExpr                DAT_020fde4c
#define g_GpiErrPeerConnect                 DAT_020fde7c
#define g_GpiErrPeerCommStart               DAT_020fdf40
#define g_GpiEmptyPeerMsg                   DAT_020fdfa0
#define g_GpiFmtPeerMsgHdr                  DAT_020fdfa4
#define g_GpiProfileListAddFuncName         DAT_020fdfb4
#define g_GpiErrUnexpectedData              DAT_020fdfd0
#define g_GpiProfileErrOom                  DAT_020fe00c
#define g_GpiProfileIdPosExpr               DAT_020fe01c
#define g_GpiProfileFileName                DAT_020fe024
#define g_GpiCmdDeleteProfileResp           DAT_020fe034
#define g_GpiSearchErrOom                   DAT_020fe0bc
#define g_MapController                     UNK_02108c64
#define g_StageActorMgr                     UNK_02108c84
#define g_EnemyMgr                          DAT_02108d04
#define g_KeypadState                       DAT_0211b330
#define g_KeypadRepeatTimers                DAT_0211b344
#define g_TouchState                        DAT_0211b360
#define g_FriendRosterKeys                  DAT_0211b444
#define g_FriendRosterMeta                  DAT_0211b744
#define g_AudioCtx                          DAT_0211c85c
#define g_Res2dGlobalState                  DAT_0211c860
#define g_Res2dPathScratch                  DAT_0211c864
#define g_Render2dPipeline                  DAT_0211c9b8
#define g_GsAvailCheckState                 DAT_0211cf6c
#define g_GsAvailCheckAddr                  DAT_0211cf74
#define g_GsAvailCheckIp                    DAT_0211cf78
#define g_GsAvailGameName                   DAT_0211cfc8
#define g_GsAvailHostOverride               DAT_0211d008

extern s16 UNK_020ed83c[];
extern s16 DAT_020ed83c[];
extern s32 DAT_020f5848[];
extern UpperVec3 UNK_020f5890;
extern UpperVec3 UNK_020f589c;
extern UpperRoomDirs UNK_020f59b0;
extern void *UNK_020f59b8;
extern const char DAT_020f5b90[];
extern const char DAT_020f5b98[];
extern const char DAT_020f5ba0[];
extern const UpperVec2 DAT_020f5bfc;
extern const UpperVec2 DAT_020f5c10;
extern const s8 DAT_020f5c78[];
extern const s8 DAT_020f5c7c[];
extern const s8 DAT_020f5c80[];
extern char DAT_020fc88c[];
extern char UNK_020fc88c[];
extern u16 DAT_020fc964;
extern const char DAT_020fcaa8[];
extern const char DAT_020fcab0[];
extern const char DAT_020fcab8[];
extern const char DAT_020fcac0[];
extern u32 DAT_020fcb20[];
extern u32 D_020fcb20[];
extern u8 DAT_020fcba0[];
extern const char DAT_020fcbcc[];
extern const char DAT_020fcbe4[];
extern const char DAT_020fcbf0[];
extern const char DAT_020fcc24[];
extern const char DAT_020fcc50[];
extern const char DAT_020fcd44[];
extern const char DAT_020fcd68[];
extern const char DAT_020fcd90[];
extern const char DAT_020fcda0[];
extern const char DAT_020fcda4[];
extern const char DAT_020fceb8[];
extern const char DAT_020fd0c8[];
extern const char DAT_020fd0d4[];
extern const char DAT_020fd0e0[];
extern const char DAT_020fd0f0[];
extern const char DAT_020fd0f8[];
extern const char DAT_020fd100[];
extern const char DAT_020fd154[];
extern const char DAT_020fd23c[];
extern const char DAT_020fd240[];
extern const char DAT_020fd244[];
extern const char DAT_020fd31c[];
extern const char DAT_020fd334[];
extern const char DAT_020fd350[];
extern const char DAT_020fd370[];
extern const char DAT_020fd388[];
extern const char DAT_020fd394[];
extern const char DAT_020fd3a4[];
extern const char DAT_020fd3b4[];
extern const char DAT_020fd3c8[];
extern const char DAT_020fd3f0[];
extern const char DAT_020fd4b8[];
extern const char DAT_020fd4c0[];
extern const char DAT_020fd4c4[];
extern const char DAT_020fd4dc[];
extern const char DAT_020fd4f4[];
extern const char DAT_020fd508[];
extern const char DAT_020fd518[];
extern const char DAT_020fd530[];
extern const char DAT_020fd560[];
extern const char DAT_020fd5b4[];
extern const char DAT_020fd754[];
extern const char DAT_020fd9d0[];
extern const char DAT_020fd9f8[];
extern const char DAT_020fda28[];
extern const char DAT_020fda4c[];
extern const char DAT_020fda58[];
extern const char DAT_020fda68[];
extern const char DAT_020fdab8[];
extern const char DAT_020fdbdc[];
extern const char DAT_020fdbf4[];
extern const char DAT_020fdc00[];
extern const char DAT_020fdc08[];
extern const char DAT_020fdd48[];
extern const char DAT_020fdd60[];
extern const char D_020fdd78[];
extern const char DAT_020fdd78[];
extern const char D_020fdd8c[];
extern const char DAT_020fddb0[];
extern const char DAT_020fde00[];
extern const char DAT_020fde38[];
extern const char DAT_020fde4c[];
extern const char DAT_020fde7c[];
extern const char DAT_020fdf40[];
extern const char DAT_020fdfa0[];
extern const char DAT_020fdfa4[];
extern const char DAT_020fdfb4[];
extern const char DAT_020fdfd0[];
extern const char DAT_020fe00c[];
extern const char DAT_020fe01c[];
extern const char DAT_020fe024[];
extern const char DAT_020fe034[];
extern const char DAT_020fe0bc[];
extern UpperMapController *UNK_02108c64;
#ifdef __cplusplus
extern UpperStageActorMgr *UNK_02108c84;
#else
extern void *UNK_02108c84;
#endif
extern UpperEnemyMgr *DAT_02108d04;
extern UpperKeypadState DAT_0211b330;
extern u16 DAT_0211b344[14];
extern UpperTouchState DAT_0211b360;
extern UpperFriendKeyRecord DAT_0211b444[];
extern UpperFriendMetadata DAT_0211b744[];
extern UpperAudioCtx *DAT_0211c85c;
extern UpperRes2dGlobalState *DAT_0211c860;
extern char DAT_0211c864[];
extern u8 DAT_0211c9b8[];
extern GsAvailCheckState DAT_0211cf6c;
extern char DAT_0211cf74[];
extern char DAT_0211cf78[];
extern char DAT_0211cfc8[];
extern s8 DAT_0211d008[];

/* ---- External Callee Bridges ---- */
#define Upper7_AssertFailed                 FUN_02000edc
#define Upper7_MemCpy                       FUN_020014d4
#define Upper7_MemMove                      FUN_020014f4
#define Upper7_MemSet                       FUN_02001540
#define Upper7_MemCmp                       FUN_020015ac
#define Upper7_SRand                        FUN_02003aac
#define Upper7_StrLen                       FUN_02003c70
#define Upper7_StrCpy                       FUN_02003c8c
#define Upper7_StrNCat                      FUN_02003dd4
#define Upper7_StrCmp                       FUN_02003e24
#define Upper7_StrChr                       FUN_02003f6c
#define Upper7_Atoi                         FUN_02005898
#define Upper7_DivS32                       FUN_0200a3a0
#define Audio_OpenStreamSlot                FUN_0200e834
#define Audio_ResetHeapSelector             FUN_0200eb60
#define Audio_CloseArchiveSlot              FUN_0200f0d0
#define Audio_GetBankHandle                 FUN_0200f1f4
#define Audio_RefreshArchiveSlot            FUN_0200fe0c
#define Audio_ConfigureArchiveSlot          FUN_02010130
#define NnsG2d_GetCellDataByIdx             FUN_02012914
#define NnsG2d_GetUnpackedCellBank          FUN_02012aa4
#define NnsG2d_GetUnpackedAnimBank          FUN_02012ae0
#define NnsG2d_InitImageProxy               FUN_02013438
#define NnsG2d_InitPaletteProxy             FUN_0201347c
#define NnsG2d_LoadPalette                  FUN_020136fc
#define NnsG2d_InitRenderer                 FUN_0201424c
#define NnsG2d_AddRendererTargetSurface     FUN_02014308
#define NnsG2d_InitRenderSurface            FUN_02014318
#define NnsG2d_DrawCell                     FUN_02014488
#define NnsG2d_PushMtx                      FUN_020144f0
#define NnsG2d_PopMtx                       FUN_02014714
#define NnsG2d_SetTranslateZ                FUN_02014764
#define NnsG2d_SetTranslate                 FUN_02014860
#define NnsG2d_SetRendererImageProxy        FUN_020149ec
#define UpperRes2d_SetupRenderer            FUN_02015c1c
#define Soc_Poll                            FUN_02028750
#define Map_GetRoomById                     FUN_02032ca0
#define Map_CheckRoomExitFlag               FUN_02032fc4
#define StageActor_AttachModel              FUN_02033d60
#define Vec2_Copy                           FUN_02034e8c
#define Vec2_ScaleFx                        FUN_02034e98
#define Upper_RandRange                     FUN_02035b60
#define NetPkt_InitHeader                   FUN_02036094
#define NetPkt_SetHeaderFields              FUN_020360a4
#define StageActor_RegisterRes              FUN_02037adc
#define MagActor_IsDisabled                 FUN_0203b41c
#define MagActor_IsActive                   FUN_0203beb4
#define BurstFx_InitDesc                    FUN_02047ae8
#define BurstFx_TransformOffset             FUN_0204a954
#define CombatActor_GetById                 FUN_0204daa8
#define CombatActor_IsValid                 FUN_0204dab0
#define BurstFx_Spawn                       FUN_0204fc0c
#define BurstFx_Configure                   FUN_0204ff00
#define EnemyObj_QueryTargetInfo            FUN_020525b8
#define FsFile_CancelAsync                  FUN_0205a038
#define Mtx_RotY33                          FUN_0205abac
#define Upper7_SPrintf                      FUN_02066274
#define Tp_GetCalibratedPoint               FUN_0206af44
#define Map_ValidateRoomDesc                FUN_0206d428
#define OrbitOwner_CanMove                  FUN_02078198
#define ItemDrop_LookupTable                FUN_02084778
#define Game_GetDifficultyLevel             FUN_02085438
#define MagActor_GetStageLevel              FUN_0208a094
#define MagActor_GetExpTable                FUN_0209554c
#define OrbitMover_Steer                    FUN_02098b48
#define OrbitMover_IsDone                   FUN_02098dcc
#define OrbitCtrl_GetTargetPos              FUN_02098ed0
#define FogPreset_Copy                      FUN_0209e6c4
#define EnemyMgr_GetSlotObj                 FUN_020ac3b4
#define EnemyMgr_GetVariantRange            FUN_020b7030
#define MapRoom_GetNeighborId               FUN_020b769c
#define EffectOut_SetupGroupA               FUN_020b8704
#define EffectOut_SetupGroupB               FUN_020b8df8
#define EffectOut_SetupGroupC               FUN_020b90f4
#define EffectOut_SetupMode38               FUN_020b9260
#define EffectOut_SetupMode33               FUN_020b92c8
#define EffectOut_SetupMode34               FUN_020b9304
#define EffectOut_SetupMode39               FUN_020b933c
#define TreeNode_BaseCtor                   FUN_020b9cb0
#define TreeNode_DestroyChildren            FUN_020b9e9c
#define FsAsync_QueueIntoBuf                FUN_020ba0c8
#define FsAsync_QueueAllocAligned           FUN_020ba174
#define FsSync_LoadFileAligned              FUN_020ba374
#define FsAsync_GetLastTask                 FUN_020ba50c
#define AsyncLoadTask_StartRead             FUN_020ba6f8
#define AsyncLoadTask_KickTeardown          FUN_020ba768
#define Upper_AllocBytes                    FUN_020ba8a0
#define Upper_FreeArray                     FUN_020ba8b4
#define Upper_AllocAligned                  FUN_020ba8bc
#define Upper_DeleteNode                    FUN_020ba940
#define RingBuf_Init                        FUN_020ba948
#define RingBuf_GetReadableBytes            FUN_020baa40
#define RingBuf_PeekChunk                   FUN_020baa54
#define RingBuf_RollbackLastRead            FUN_020bab04
#define Wireless_GetLinkState               FUN_020bb30c
#define Wireless_SendParentPacket           FUN_020bb324
#define Wireless_SendChildPacket            FUN_020bb34c
#define Wireless_IsLinkReady                FUN_020bbca8
#define Keypad_ReadRawMask                  FUN_020bbe80
#define Layout_CreateExtraHandle            FUN_020bc6d4
#define Layout_BuildTransform               FUN_020bc750
#define Layout_InitPrimary                  FUN_020bc764
#define Layout_ApplyTransform               FUN_020bc7a0
#define Layout_InitSecondary                FUN_020bc7b4
#define CombatAction_Enqueue                FUN_020bce3c
#define WifiMatch_ResetPeerSlots            FUN_020bd198
#define WifiSession_SendPacket              FUN_020bd348
#define WifiSession_ProcessRecv             FUN_020bd3dc
#define WifiSession_BindCallbacks           FUN_020bd57c
#define WifiSession_DropIdlePeer            FUN_020bdd60
#define ColWorld_GetQueryGroup              FUN_020be550
#define ColOwner_CopyTailVec                FUN_020be564
#define ColWorld_GetNeighborHead            FUN_020be5ec
#define ColWorld_TestBroadphase             FUN_020be758
#define ColWorld_ResolveDynamicPair         FUN_020be8cc
#define ColWorld_ResolveStaticPair          FUN_020bea20
#define ColBody_UpdateBounds                FUN_020bf320
#define Vec2_Add                            FUN_020bf66c
#define Vec2_LengthSqFx                     FUN_020bf7d8
#define ColTest_CircleCircle                FUN_020bf938
#define ColTest_AabbAabb                    FUN_020bfa28
#define ColTest_CircleAabb                  FUN_020bfb84
#define ColTest_AabbCircle                  FUN_020bfdc8
#define ColTest_CircleObb                   FUN_020bfdf4
#define ColTest_ObbCircle                   FUN_020c0220
#define ColTest_ObbObb                      FUN_020c024c
#define ColTest_AabbObb                     FUN_020c0340
#define ColTest_ObbAabb                     FUN_020c03a4
#define FriendMeta_Reset                    FUN_020c062c
#define FriendMgr_GetDwcUserData            FUN_020c0724
#define FriendMgr_IsKeyBlocked              FUN_020c0a08
#define FriendMgr_PrepareConnect            FUN_020c0b30
#define FriendMgr_GetInstance               FUN_020c0c0c
#define Upper_AbsS32                        FUN_020c1334
#define Audio_ReleaseSlot                   FUN_020c1b30
#define Audio_StopAll                       FUN_020c1e64
#define Res2dMgr_GetInstance                FUN_020c1fc8
#define Res2d_LoadAndParsePalette           FUN_020c2174
#define Res2d_OnNcerLoaded                  FUN_020c2524
#define Res2d_OnNcgrLoaded                  FUN_020c2544
#define Res2dMgr_IsSlotReady                FUN_020c2608
#define Res2dMgr_GetSlotAsset               FUN_020c2680
#define Res2dMgr_LoadBundle                 FUN_020c26a0
#define Res2dMgr_ReleaseBundle              FUN_020c2974
#define Res2dChild_Init                     FUN_020c29a4
#define Res2dBundle_Init                    FUN_020c2b30
#define Res2dChannel_NotifyDone             FUN_020c2cdc
#define Res2dChannel_IsComplete             FUN_020c2d1c
#define Render2d_MainBeginCb                FUN_020c33f8
#define Render2d_SubBeginCb                 FUN_020c340c
#define Render2d_MainEndCb                  FUN_020c3420
#define Render2d_SubEndCb                   FUN_020c3430
#define Render2d_FlushCb                    FUN_020c3440
#define CardSubRec_Init                     FUN_020c4434
#define CardSubRec_Reset                    FUN_020c4560
#define CardTask_CanStart                   FUN_020c4848
#define CardTask_StartAsyncOp               FUN_020c4870
#define CardSave_VerifySlot                 FUN_020c4a88
#define CardSave_NotifyCommitted            FUN_020c4b20
#define CardSave_GetLastError               FUN_020c4ec8
#define CardSave_GetSlotSize                FUN_020c4edc
#define LzDecomp_CheckHeader                FUN_020c5138
#define LzDecomp_InitCtx                    FUN_020c5158
#define LzDecomp_Decompress                 FUN_020c5168
#define FogCtrl_GetCurrentPreset            FUN_020c6bd8
#define FogCtrl_FindTopActiveSlot           FUN_020c6c04
#define FogCtrl_GetTopActivePreset          FUN_020c6c24
#define GsArray_Grow                        FUN_020c6d74
#define GsArray_ReplaceAt                   FUN_020c6d90
#define GsArray_New                         FUN_020c6da8
#define GsArray_Free                        FUN_020c6de0
#define GsArray_GetLength                   FUN_020c6e0c
#define GsArray_Nth                         FUN_020c6e10
#define GsArray_Append                      FUN_020c6e28
#define GsArray_InsertSorted                FUN_020c6e84
#define GsArray_FreeAndDeleteAt             FUN_020c6eec
#define GsArray_FreeAndReplaceAt            FUN_020c6f00
#define GsArray_LinearSearch                FUN_020c7010
#define GsTable_Free                        FUN_020c718c
#define GsSocket_Create                     FUN_020c7468
#define GsSocket_Close                      FUN_020c7478
#define GsSocket_Shutdown                   FUN_020c7488
#define GsSocket_RecvFrom                   FUN_020c750c
#define GsSocket_Send                       FUN_020c7530
#define GsSocket_GetLastError               FUN_020c75a8
#define GsSocket_CanReceive                 FUN_020c7694
#define GsTime_GetCurrentSec                FUN_020c7788
#define GsStr_Dup                           FUN_020c77cc
#define GsSocket_Startup                    FUN_020c781c
#define GsTime_GetCurrentMs                 FUN_020c7824
#define GsMem_Alloc                         FUN_020c7bcc
#define GsMem_Realloc                       FUN_020c7bdc
#define GsMem_Free                          FUN_020c7bec
#define GsSocket_ResolveAddr                FUN_020c7c00
#define GsAvail_SendCheckPacket             FUN_020c7c48
#define GsCore_GetContext                   FUN_020c7e54
#define GsCore_CompareTaskName              FUN_020c7e74
#define GsCore_CompareEndpoint              FUN_020c7e84
#define GsCore_CompareConnHandle            FUN_020c7ea0
#define GsCore_IsInitialized                FUN_020c830c
#define GsCore_Connect                      FUN_020c8454
#define GsCore_Think                        FUN_020c8668
#define GsCore_Shutdown                     FUN_020c8684
#define GsCore_IsTaskArrayEmpty             FUN_020c87bc
#define GsCore_IsIdle                       FUN_020c87e0
#define Gpi_ResetConnection                 FUN_020c9344
#define Gpi_ProcessConnection               FUN_020c979c
#define Gpi_SendBuddyMessageInternal        FUN_020ca9a8
#define Gpi_AppendString                    FUN_020cb184
#define Gpi_AppendInt                       FUN_020cb1a0
#define Gpi_SendOrBufferCharToPeer          FUN_020cb250
#define Gpi_SendOrBufferStrToPeer           FUN_020cb314
#define Gpi_SendPeerBufferChunk             FUN_020cb574
#define Gpi_ConnectInternal                 FUN_020cbd88
#define Gpi_DisconnectInternal              FUN_020ccaa0
#define Gpi_GetInfoInternal                 FUN_020cdec0
#define Gpi_ShutdownInfoCache               FUN_020ce110
#define Gpi_CompareInfoKey                  FUN_020ce12c
#define Gpi_EncodeInfoCacheString           FUN_020ce250
#define Gpi_RemoveOperation                 FUN_020ce7d0
#define Gpi_PeerConnectHandshake            FUN_020ce8dc
#define Gpi_PeerAcceptHandshake             FUN_020ceae0
#define Gpi_ProcessPeerMessages             FUN_020cecd0
#define Gpi_RemovePeer                      FUN_020cefe0
#define Gpi_FreePeerMsgPtr                  FUN_020cf128
#define Gpi_InitProfiles                    FUN_020cf5fc
#define Gpi_GetProfile                      FUN_020cf7a8
#define Gpi_RemoveProfileNode               FUN_020cf8a0
#define Gpi_CanFreeProfile                  FUN_020cfa00
#define Gpi_StartSearch                     FUN_020cfa2c
#define Gpi_ProfileSearchInternal           FUN_020cfc44
#define Gpi_RevokeBuddyInternal             FUN_020cfd7c
#define Gpi_StrNCopyZ                       FUN_020d183c
#define Gpi_CheckForError                   FUN_020d1888
#define Gpi_GetKeyValue                     FUN_020d191c
#define Gpi_CheckSocketConnect              FUN_020d19c4
#define Gpi_SetError                        FUN_020d1b58
#define Gpi_SetErrorString                  FUN_020d1b74
#define Gt2_Send                            FUN_020d3600
#define Gt2_GetConnectionState              FUN_020d3714
#define Gt2_GetRemoteIp                     FUN_020d3730
#define Gt2_GetRemotePort                   FUN_020d3734
#define Gt2_GetOutgoingBufSize              FUN_020d3740
#define Gt2_GetOutgoingBufFreeSpace         FUN_020d3744
#define Gt2_AddrToString                    FUN_020d514c
#define Dwc_CheckFriendKeyValid             FUN_020dd3fc
#define Dwc_IsFriendDataValid               FUN_020dd6c4
#define Dwc_CheckUserData                   FUN_020dd740
#define DwcInet_SetWorkBuf                  FUN_020e06c4
#define DwcInet_SetUserCtx                  FUN_020e06d4
#define DwcInet_StartConnect                FUN_020e0708
#define Dwc_Process                         FUN_020e0ee4
#define Dwc_GetNumConnected                 FUN_020e1480
#define Dwc_GetMyAid                        FUN_020e14b4
#define DwcMatch_GetServerIntKey            FUN_020e369c
#define DwcTransport_SetRecvBuf             FUN_020e993c

extern void FUN_02000edc(const char *expr, const char *file, const char *func, s32 line);
extern void *FUN_020014d4(void *dst, const void *src, s32 count);
extern void *FUN_020014f4(void *dst, const void *src, s32 count);
extern void *FUN_02001540(void *dst, s32 value, s32 count);
extern s32 FUN_020015ac(const void *lhs, const void *rhs, s32 count);
extern void FUN_02003aac(s32 seed);
extern s32 FUN_02003c70(const char *text);
extern char *FUN_02003c8c(char *dst, const char *src);
extern char *FUN_02003dd4(void *dst, const void *src, u32 count);
extern s32 FUN_02003e24(const char *lhs, const char *rhs);
extern char *FUN_02003f6c(const char *text, s32 ch);
extern s32 FUN_02005898(const char *text);
extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern s32 FUN_0200e834(void *stream_rec, const void *path, void *archive, s32 param);
extern void *FUN_0200eb60(void *heap_state);
extern void FUN_0200f0d0(void *archive_slot);
extern u32 FUN_0200f1f4(void *archive_slot);
extern void FUN_0200fe0c(void *archive_slot);
extern void FUN_02010130(s32 bank_slot, void *archive_slot);
extern void *FUN_02012914(void *cell_bank, u32 cell_idx);
extern s32 FUN_02012aa4(void *raw_data, void *out_cell_bank);
extern s32 FUN_02012ae0(void *raw_data, void *out_anim_bank);
extern void FUN_02013438(void *image_proxy);
extern void FUN_0201347c(void *palette_proxy);
extern void FUN_020136fc(void *pal_data, s32 mode, u32 slot, void *palette_proxy);
extern void FUN_0201424c(void *renderer);
extern void FUN_02014308(void *renderer, void *surface);
extern void FUN_02014318(void *surface);
extern void FUN_02014488(void *cell_data);
extern void FUN_020144f0(void);
extern void FUN_02014714(void);
extern void FUN_02014764(u32 x, u32 y, u32 z);
extern void FUN_02014860(u32 x, u32 y, u32 z);
extern void FUN_020149ec(void *pipeline, void *char_proxy, void *pal_proxy);
extern void FUN_02015c1c(u32 target, void *cell_bank, void *char_bank, void *pal_bank, u32 p4, u32 p5, u32 p6, u32 p7);
extern s32 FUN_02028750(GsPollRecord *record, u32 count, u32 timeout_lo, u32 timeout_hi);
extern UpperRoomNode *FUN_02032ca0(void *map_ctrl, s32 room_id);
extern s32 FUN_02032fc4(void *room_node, s32 dir_idx, s32 flag_mask);
extern void *FUN_02033d60(void *stage_mgr, u16 res_handle, s32 p2, s32 p3);
extern void FUN_02034e8c(void *dst_vec, const void *src_vec);
extern void FUN_02034e98(void *vec, s32 scale_fx);
extern u32 FUN_02035b60(u32 limit);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 p1, s32 p2, s32 size);
extern u16 FUN_02037adc(void *stage_mgr, void *res_data, s32 param);
extern s32 FUN_0203b41c(void *mag_actor);
extern s32 FUN_0203beb4(void *mag_actor);
extern void FUN_02047ae8(void *desc);
extern void FUN_0204a954(void *out_pos, void *base_pos, void *mtx, void *offset);
extern UpperActorCombat *FUN_0204daa8(s32 actor_id);
extern s32 FUN_0204dab0(s32 actor_id);
extern void *FUN_0204fc0c(s32 timing_fx, void *desc, void *pos, s32 scale_fx);
extern void FUN_0204ff00(void *effect, s32 kind, s32 flags, s32 speed, s32 delay);
extern s32 FUN_020525b8(void *enemy_obj, s32 slot_idx, s32 *out_info);
extern s32 FUN_0205a038(void *fs_file);
extern void FUN_0205abac(void *mtx, s32 sin_val, s32 cos_val);
extern s32 FUN_02066274(char *dst, const char *fmt, ...);
extern void FUN_0206af44(UpperTouchSample *sample);
extern s32 FUN_0206d428(UpperRoomDesc *desc);
extern s32 FUN_02078198(s32 owner_state_id);
extern void *FUN_02084778(s32 table_idx, s32 mode);
extern s32 FUN_02085438(void);
extern s32 FUN_0208a094(void *level_state);
extern UpperMagExpTable *FUN_0209554c(void *mag_actor);
extern void FUN_02098b48(void *mover, void *target_pos, s32 dir_flag);
extern s32 FUN_02098dcc(void *mover, s32 flag);
extern s32 FUN_02098ed0(void *orbit_ctrl, void *out_pos);
extern void FUN_0209e6c4(void *dst_preset, const void *src_preset);
extern UpperEnemySlotObj *FUN_020ac3b4(void *enemy_mgr, s32 slot_idx);
extern s32 FUN_020b7030(void *sub_table, s32 elem_kind);
extern s32 FUN_020b769c(void *room_node, s32 dir_idx);
extern void FUN_020b8704(void *ctx, void *out, s32 mode);
extern void FUN_020b8df8(void *ctx, void *out, s32 mode);
extern void FUN_020b90f4(void *ctx, void *out, s32 mode);
extern void FUN_020b9260(void *ctx, void *out);
extern void FUN_020b92c8(void *ctx, void *out);
extern void FUN_020b9304(void *ctx, void *out);
extern void FUN_020b933c(void *ctx, void *out);
extern void *FUN_020b9cb0(void *node, void *parent);
extern void FUN_020b9e9c(void *node);
extern s32 FUN_020ba0c8(const char *path, void *dst_buf, void *cb, void *cb_arg);
extern void *FUN_020ba174(const char *path, void *cb, void *cb_arg, s32 align);
extern void *FUN_020ba374(void *path, s32 *out_size, s32 align);
extern void *FUN_020ba50c(void);
extern void FUN_020ba6f8(void *task);
extern void FUN_020ba768(void *task);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, u32 align);
extern void FUN_020ba940(void *node);
extern s32 FUN_020ba948(s32 ring_obj, s32 pool, s32 cap);
extern s32 FUN_020baa40(void *ring_buf);
extern s32 FUN_020baa54(void *ring_buf, void *dst_buf, s32 max_len);
extern void FUN_020bab04(void *ring_buf);
extern s32 FUN_020bb30c(void);
extern s32 FUN_020bb324(void *tx_buf, u32 tx_len);
extern s32 FUN_020bb34c(void *tx_buf, u32 tx_len);
extern s32 FUN_020bbca8(void *link);
extern u16 FUN_020bbe80(void);
extern void *FUN_020bc6d4(s32 item_param);
#ifdef __cplusplus
extern void FUN_020bc750(UpperLayoutTransform *out_xf, const UpperLayoutPair &min_pt, const UpperLayoutPair &max_pt);
#endif
extern void FUN_020bc764(void *dst, void *src, s32 len);
extern void FUN_020bc7a0(void *primary_buf, void *xf);
extern void FUN_020bc7b4(void *dst, void *src, s32 len);
extern void FUN_020bce3c(UpperCombatActionPkt *pkt);
extern void FUN_020bd198(UpperWifiMatchMgr *mgr);
extern void FUN_020bd348(void *session, void *pkt);
extern void FUN_020bd3dc(void *session);
extern void FUN_020bd57c(void *cb_block, void *cb_src);
extern void FUN_020bdd60(void *session, s32 peer_idx);
extern s32 *FUN_020be550(s32 world, s32 query_id);
extern void FUN_020be564(UpperVec2 *dst, const UpperVec2 *src);
extern UpperColNeighborNode *FUN_020be5ec(s32 world, s32 query_id);
extern s32 FUN_020be758(void *world, UpperColListNode *node_a, UpperColListNode *node_b);
extern void FUN_020be8cc(void *world, UpperColListNode *node_a, UpperColListNode *node_b);
extern void FUN_020bea20(void *world, UpperColListNode *node_a, UpperColListNode *node_b);
extern void FUN_020bf320(void *body);
extern void FUN_020bf66c(UpperVec2 *out, UpperVec2 *a, UpperVec2 *b);
extern s64 FUN_020bf7d8(UpperVec2 *vec);
extern s32 FUN_020bf938(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020bfa28(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020bfb84(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020bfdc8(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020bfdf4(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020c0220(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020c024c(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020c0340(s32 *shape_a, s32 *shape_b, void *out_disp);
extern s32 FUN_020c03a4(s32 *shape_a, s32 *shape_b, void *out_disp);
extern void FUN_020c062c(UpperFriendMetadata *meta);
extern void *FUN_020c0724(void *friend_mgr);
extern s32 FUN_020c0a08(s64 friend_key);
extern void FUN_020c0b30(void *friend_mgr);
extern void *FUN_020c0c0c(void);
extern s32 FUN_020c1334(s32 val);
extern void FUN_020c1b30(u32 slot_idx);
extern void FUN_020c1e64(void *audio_ctx);
extern void *FUN_020c1fc8(void);
extern void *FUN_020c2174(void *owner, void *out_pal, const void *path);
extern void FUN_020c2524(void);
extern void FUN_020c2544(void);
extern s32 FUN_020c2608(void *res_mgr, s32 slot_idx);
extern UpperRes2dDrawAsset *FUN_020c2680(void *res_mgr, s32 slot_idx);
extern void FUN_020c26a0(void *res_mgr, void *bundle, const void *path);
extern void FUN_020c2974(void *res_mgr, void *bundle);
extern UpperRes2dChild *FUN_020c29a4(UpperRes2dChild *child);
extern void FUN_020c2b30(void *bundle);
extern void FUN_020c2cdc(void *channel);
extern s32 FUN_020c2d1c(void *channel);
extern void FUN_020c33f8(void);
extern void FUN_020c340c(void);
extern void FUN_020c3420(void);
extern void FUN_020c3430(void);
extern void FUN_020c3440(void);
extern void FUN_020c4434(void *sub_rec);
extern void FUN_020c4560(void *sub_rec);
extern s32 FUN_020c4848(void *task);
extern s32 FUN_020c4870(s32 slot_idx, void *payload_buf, s32 *out_result);
extern s32 FUN_020c4a88(s32 slot_idx, void *workspace);
extern void FUN_020c4b20(void);
extern s32 FUN_020c4ec8(void);
extern u32 FUN_020c4edc(s32 slot_idx);
extern s32 FUN_020c5138(void *header);
extern void FUN_020c5158(void *decomp_ctx);
extern void FUN_020c5168(void *decomp_ctx, s32 dst_buf, s32 src_buf, s32 unpacked_size, s32 mode);
extern void *FUN_020c6bd8(void *preset_ptr);
extern s32 FUN_020c6c04(void *fog_ctrl);
extern void *FUN_020c6c24(void *fog_ctrl);
extern void FUN_020c6d74(GsArray *array);
extern void FUN_020c6d90(GsArray *array, const void *elem, s32 index);
extern GsArray *FUN_020c6da8(s32 elem_size, s32 init_cap, void *free_fn);
extern void FUN_020c6de0(GsArray *array);
extern s32 FUN_020c6e0c(GsArray *array);
extern void *FUN_020c6e10(GsArray *array, s32 index);
extern void FUN_020c6e28(GsArray *array, const void *elem);
extern void FUN_020c6e84(GsArray *array, const void *elem, void (*comp_fn)(void));
extern void FUN_020c6eec(GsArray *array, s32 index);
extern void FUN_020c6f00(GsArray *array, const void *elem, s32 index);
extern void *FUN_020c7010(const void *key, const void *base, u32 count, u32 stride, GsCompareFn comp_fn);
extern void FUN_020c718c(GsHashTable *table);
extern s32 FUN_020c7468(s32 af, s32 type, s32 proto);
extern void FUN_020c7478(s32 sock_fd);
extern void FUN_020c7488(s32 sock_fd, s32 how);
extern s32 FUN_020c750c(s32 sock_fd, void *buf, s32 len, s32 flags, void *addr, s32 *addr_len);
extern s32 FUN_020c7530(s32 sock_fd, const void *buf, s32 len, s32 flags);
extern s32 FUN_020c75a8(s32 sock_fd);
extern s32 FUN_020c7694(s32 sock_fd);
extern s32 FUN_020c7788(s32 unused);
extern void *FUN_020c77cc(const void *str);
extern void FUN_020c781c(void);
extern u32 FUN_020c7824(void);
extern void *FUN_020c7bcc(s32 size);
extern void *FUN_020c7bdc(void *ptr, s32 new_size);
extern void FUN_020c7bec(const void *ptr);
extern s32 FUN_020c7c00(const char *host, s32 port, char *out_addr);
extern void FUN_020c7c48(void);
extern GsCoreState *FUN_020c7e54(void);
extern void FUN_020c7e74(void);
extern void FUN_020c7e84(void);
extern void FUN_020c7ea0(void);
extern s32 FUN_020c830c(void);
extern s32 FUN_020c8454(s32 ip, u16 port, void *header, s32 timeout_ms);
extern void FUN_020c8668(void *unused);
extern void FUN_020c8684(void);
extern s32 FUN_020c87bc(void);
extern s32 FUN_020c87e0(void);
extern s32 FUN_020c9344(GpiConnection **conn_ptr);
extern s32 FUN_020c979c(GpiConnection **conn_ptr, s32 blocking_op_id);
extern s32 FUN_020ca9a8(void *conn_ptr, u32 profile_id, s32 msg_type, const void *msg, s32 flags, s32 op_id);
extern void FUN_020cb184(void *conn_ptr, void *buf, const char *text);
extern void FUN_020cb1a0(void *conn_ptr, void *buf, s32 value);
extern s32 FUN_020cb250(void *conn_ptr, void *peer, s32 ch);
extern s32 FUN_020cb314(void *conn_ptr, void *peer, const char *text);
extern s32 FUN_020cb574(void *conn_ptr, s32 ip, u16 port, GpiBuffer *msg_buf, s32 *out_closed, s32 flags);
extern s32 FUN_020cbd88(GpiConnection **conn_ptr, const char *nick, const char *uniq, const char *email, const char *pass, const char *auth_tok, s32 partner_chal, s32 firewall, s32 blocking, s32 unused_z, void (*cb)(s32 *, GpConnectResp *, s32), s32 cb_fn, s32 param);
extern void FUN_020ccaa0(GpiConnection **conn_ptr, s32 tell_server);
extern s32 FUN_020cdec0(void *conn_ptr, s32 profile_id, s32 check_cache, s32 blocking, void (*cb)(void *, void *, s32), s32 param);
extern void FUN_020ce110(void *conn_ptr);
extern void FUN_020ce12c(void);
extern s32 FUN_020ce250(void *conn_ptr, const char **out_str);
extern void FUN_020ce7d0(void *conn_ptr, void *op);
extern s32 FUN_020ce8dc(void *conn_ptr, GpiPeer *peer);
extern s32 FUN_020ceae0(void *conn_ptr, GpiPeer *peer);
extern s32 FUN_020cecd0(void *conn_ptr, GpiPeer *peer);
extern void FUN_020cefe0(void *conn_ptr, GpiPeer *peer);
extern void FUN_020cf128(void);
extern s32 FUN_020cf5fc(GpiConnection **conn_ptr);
extern s32 FUN_020cf7a8(void *conn_ptr, s32 profile_id, void *out_profile);
extern void FUN_020cf8a0(void *conn_ptr, GpiProfile *profile);
extern s32 FUN_020cfa00(GpiProfile *profile);
extern s32 FUN_020cfa2c(GpiConnection **conn_ptr, GpiOperation *op);
extern s32 FUN_020cfc44(void *conn_ptr, s32 nick, s32 uniq, s32 email, s32 first, s32 last, s32 icq, s32 skip, s32 blocking, void *cb, s32 param);
extern s32 FUN_020cfd7c(void *conn_ptr, s32 profile_id, s32 blocking, s32 unused, void *cb, s32 param);
extern void FUN_020d183c(char *dst, const void *src, s32 max_len);
extern s32 FUN_020d1888(void *conn_ptr, void *input, s32 ignore_fatal);
extern s32 FUN_020d191c(const char *input, const char *key, char *out_buf, s32 buf_len);
extern s32 FUN_020d19c4(GpiConnection **conn_ptr, s32 sock_fd, s32 *out_state);
extern void FUN_020d1b58(void *conn_ptr, s32 error_code, const char *error_str);
extern void FUN_020d1b74(void *conn_ptr, const char *error_str);
extern s32 FUN_020d3600(s32 gt2_conn, void *buf, s32 len, s32 reliable);
extern s32 FUN_020d3714(s32 gt2_conn);
extern s32 FUN_020d3730(void *gt2_conn);
extern s32 FUN_020d3734(void *gt2_conn);
extern s32 FUN_020d3740(s32 gt2_conn);
extern s32 FUN_020d3744(s32 gt2_conn);
extern void FUN_020d514c(s32 ip, s32 port, void *out_str);
extern s32 FUN_020dd3fc(void *user_data, s64 friend_key);
extern s32 FUN_020dd6c4(const UpperFriendKeyRecord *record);
extern s32 FUN_020dd740(void *user_data);
extern void FUN_020e06c4(void *inet_work);
extern void FUN_020e06d4(void *user_ctx);
extern void FUN_020e0708(void);
extern void FUN_020e0ee4(void);
extern s32 FUN_020e1480(void);
extern s8 FUN_020e14b4(void);
extern s32 FUN_020e369c(void *server, const char *key, s32 def_val);
extern void FUN_020e993c(s32 aid, s32 buf_addr, s32 buf_size);

/* ---- Batch 19C Function Symbol Bridges (120 Thumb functions) ---- */

/* Upper Game / Combat / AI / Collision / Input / Audio / 2D / Save (52) */
#define CombatBurst_SpawnTypeA              FUN_020b5460
#define CombatBurst_SpawnTypeB              FUN_020b5718
#define CombatBurst_SpawnTypeC              FUN_020b57d4
#define CombatAction_DispatchEnemy          FUN_020b588c
#define ItemDrop_DecodeCategory             FUN_020b6b78
#define GridTile_GetAxisTier                FUN_020b6e34
#define MapPathLog_RecordCurrentRoom        FUN_020b7530
#define StageActor_LoadStageResource        FUN_020b7a8c
#define EffectOut_DispatchMode              FUN_020b8658
#define MagActor_AddGaugeEnergy             FUN_020b964c
#define TreeNode_Dtor                       FUN_020b9d38
#define TreeNode_DeletingDtor               FUN_020b9dac
#define TreeNode_DtorDuplicate              FUN_020b9e28
#define FsSync_GetUnpackedFileSize          FUN_020ba288
#define AsyncLoadTask_Step                  FUN_020ba678
#define RingBuf_ReadNextRecord              FUN_020bab0c
#define WirelessLink_PumpSendQueue          FUN_020baea8
#define Keypad_PollAndUpdateRepeat          FUN_020bbea4
#define Touch_PollAndUpdateState            FUN_020bc150
#define LayoutObj_Ctor                      FUN_020bc7e0
#define WifiSession_TickKeepalive           FUN_020bd44c
#define WifiSession_StartConnect            FUN_020bd4ec
#define WifiMatch_OnConnected               FUN_020bdb00
#define WifiMatch_EvalServerEntry           FUN_020bdbb0
#define ColWorld_AverageNeighborDisp        FUN_020be6b4
#define ColWorld_StepAllPairs               FUN_020be76c
#define ColPayload_BuildAndStore            FUN_020bec10
#define ColShape_ComputeBoundCircle         FUN_020bf73c
#define ColShape_TestPair                   FUN_020bf88c
#define ColBody_ResolvePushOut              FUN_020c04ac
#define FriendRoster_CompactValidEntries    FUN_020c07a4
#define AudioCtx_ReleaseAllSlots            FUN_020c1768
#define AudioCtx_ReopenArchiveSlot          FUN_020c1a08
#define Res2d_LoadSpritePalette             FUN_020c235c
#define Res2d_LoadIndexedPalette            FUN_020c23bc
#define Res2d_QueueAsyncCellAndChar         FUN_020c247c
#define Res2dChannel_FinishLoad             FUN_020c2904
#define Res2dMgr_InitChild                  FUN_020c29bc
#define Res2d_LoadAndBindTempBundle         FUN_020c2ad4
#define Render2d_InitDualSurfaces           FUN_020c3120
#define Render2d_DrawSpriteScaledZ          FUN_020c324c
#define Render2d_DrawSpriteCmd              FUN_020c32b4
#define Render2d_DrawCellAt                 FUN_020c331c
#define UpperOverlaySlot_Dtor               FUN_020c34a0
#define CardSave_VerifyBothSlots            FUN_020c4b78
#define CardCopyTask_Ctor                   FUN_020c5018
#define CardCopyTask_Step                   FUN_020c50bc
#define FogCtrl_StepBlend                   FUN_020c6960
#define FogCtrl_ActivatePreset              FUN_020c6a50
#define FogCtrl_DeactivatePreset            FUN_020c6b04
#define OrbitCtrl_StartMove                 FUN_020c6c90
#define OrbitCtrl_TickMove                  FUN_020c6ce8

/* GameSpy Common / DArray / HashTable / Socket / Base64 / Avail (13) */
#define GsArray_InsertAt                    FUN_020c6e38
#define GsArray_Search                      FUN_020c6f30
#define GsArray_BinarySearch                FUN_020c7050
#define GsTable_Enter                       FUN_020c7228
#define GsTable_Remove                      FUN_020c7290
#define GsTable_Lookup                      FUN_020c72f8
#define GsSocket_PollStatus                 FUN_020c75b4
#define GsSocket_IsPrivateIp                FUN_020c7724
#define GsBase64_EncodeBlock                FUN_020c7930
#define GsBase64_Encode                     FUN_020c7af0
#define GsAvail_StartCheck                  FUN_020c7c7c
#define GsAvail_ParseReply                  FUN_020c7d1c
#define GsAvail_ThinkCheck                  FUN_020c7d98

/* GameSpy Core Runtime (7) */
#define GsCore_OnGt2Closed                  FUN_020c7ef4
#define GsCore_OnGt2Received                FUN_020c8100
#define GsCore_GetConnState                 FUN_020c83f4
#define GsCore_SendMessage                  FUN_020c85a0
#define GsCore_RegisterTask                 FUN_020c86c4
#define GsCore_UnregisterTask               FUN_020c8758
#define GsCore_GetFreeSendSpace             FUN_020c8824

/* GameSpy GP / GPI Presence, Buffers, Callbacks, Info, Ops, Peers & Profiles (48) */
#define Gp_Connect                          FUN_020c890c
#define Gp_ProfileSearch                    FUN_020c89d8
#define Gp_GetInfo                          FUN_020c8a4c
#define Gp_SendBuddyRequest                 FUN_020c8b1c
#define Gp_DeleteBuddyRequest               FUN_020c8c80
#define Gp_GetBuddyIndex                    FUN_020c8e5c
#define Gp_IsBuddy                          FUN_020c8ec8
#define Gp_SendBuddyMessageEx               FUN_020c912c
#define Gp_RevokeBuddyAuthorization         FUN_020c9190
#define Gpi_InitConnection                  FUN_020c9200
#define Gpi_DestroyConnection               FUN_020c92e4
#define Gpi_SendAuthAdd                     FUN_020c98cc
#define Gpi_SendBuddyMsgRaw                 FUN_020ca8dc
#define Gpi_SendPeerProfileInfo             FUN_020caa9c
#define Gpi_AuthorizeBuddyInternal          FUN_020cadc8
#define Gpi_AppendCharToBuffer              FUN_020cb068
#define Gpi_AppendStringToBufferLen         FUN_020cb0cc
#define Gpi_SendFromBuffer                  FUN_020cb1c4
#define Gpi_SendOrBufferToPeer              FUN_020cb254
#define Gpi_ReadMessageFromPeer             FUN_020cb68c
#define Gpi_CallErrorCallback               FUN_020cb778
#define Gpi_AddCallback                     FUN_020cb81c
#define Gpi_CheckConnect                    FUN_020cc950
#define Gpi_ResetProfileVisitor             FUN_020cc9c0
#define Gpi_IsValidDate                     FUN_020ccbf8
#define Gpi_IntToDate                       FUN_020cccd4
#define Gpi_FlushProfileUpdates             FUN_020cd4b0
#define Gpi_SendGetProfile                  FUN_020cde40
#define Gpi_SetInfoCache                    FUN_020cdfb8
#define Gpi_FreeInfoCache                   FUN_020ce044
#define Gpi_AddKeyValuePair                 FUN_020ce138
#define Gpi_SetKeyValuePair                 FUN_020ce18c
#define Gpi_GetKeyValuePair                 FUN_020ce1f4
#define Gpi_AddOperation                    FUN_020ce6f4
#define Gpi_DestroyOperation                FUN_020ce764
#define Gpi_SendPeerMessages                FUN_020cec58
#define Gpi_CheckPeerMessageTimeouts        FUN_020ceef4
#define Gpi_ProcessPeer                     FUN_020cef64
#define Gpi_ProcessPeers                    FUN_020cf07c
#define Gpi_AddPeer                         FUN_020cf138
#define Gpi_StartPeerConnect                FUN_020cf1d0
#define Gpi_SendPeerMessageHeader           FUN_020cf36c
#define Gpi_RemovePeerMsgNode               FUN_020cf4f4
#define Gpi_FreeProfile                     FUN_020cf558
#define Gpi_ProfileListAdd                  FUN_020cf714
#define Gpi_ProcessDeleteProfile            FUN_020cf7d8
#define Gpi_InitSearchData                  FUN_020cfb7c
#define Gpi_StartSearchOperation            FUN_020cfbf0

/* ---- Internal Cross-Target Prototypes ---- */
extern s32 FUN_020bf88c(UpperColShape *shape_a, UpperColShape *shape_b, void *out_disp);
extern s32 FUN_020c6f30(GsArray *array, const void *key, void *comp_fn, u32 start_idx, s32 sorted);
extern void *FUN_020c7050(const void *key, const char *base, s32 count, s32 elem_size, GsCompareFn comp_fn, s32 *out_found);
extern void FUN_020c7228(GsHashTable *table, void *elem);
extern void FUN_020c7930(const s8 *src, u8 *dst, s32 byte_count);
extern s32 FUN_020c7d1c(char *pkt_buf, s32 pkt_len, u16 *src_addr, u32 *out_status);
extern s32 FUN_020c83f4(s32 ip, u16 port, s32 *out_state);
extern s32 FUN_020c85a0(s32 ip, u16 port, s8 *header, s32 payload, s32 payload_len, s32 reliable);
extern s32 FUN_020c8758(char *task_name);
extern s32 FUN_020c8824(s32 ip, u16 port);
extern void FUN_020c92e4(GpiConnection **conn_ptr);
extern s32 FUN_020c98cc(GpiConnection **conn_ptr, GpiProfile *profile);
extern s32 FUN_020cb0cc(void *conn_ptr, GpiBuffer *out_buf, const void *text, s32 text_len);
extern s32 FUN_020cb254(GpiConnection **conn_ptr, GpiPeer *peer, const void *text, s32 text_len);
extern void FUN_020cb778(GpiConnection **conn_ptr, s32 result, s32 fatal);
extern s32 FUN_020cb81c(GpiConnection **conn_ptr, GpiCallbackSlot slot, void *arg_data, GpiOperation *op, s32 is_error);
extern s32 FUN_020ccbf8(s32 day, s32 month, s32 year);
extern void FUN_020ce044(GpiProfile *profile);
extern s32 FUN_020ce6f4(GpiConnection **conn_ptr, s32 op_type, void *op_data, GpiOperation **out_op, s32 blocking, s32 callback, s32 param);
extern void FUN_020ceef4(GpiConnection **conn_ptr, GpiPeer *peer);
extern s32 FUN_020cef64(GpiConnection **conn_ptr, GpiPeer *peer);
extern void FUN_020cf4f4(GpiPeer *peer, GpiPeerMsgNode *msg_node);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V7_H */
