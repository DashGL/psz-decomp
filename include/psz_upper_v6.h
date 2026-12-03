/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 18C readable layer (0x020e02a8..0x020eb748):
 *   - DWC Base64 / Error / Memory / Inet / Common / RNG (0x020e02a8..0x020e0b68)
 *   - DWC Main / Connection / Match Entry / GP Errors (0x020e1140..0x020e1838)
 *   - DWC Login & Friend Management (0x020e1d9c..0x020e2f9c)
 *   - DWC Matchmaking & Server Browser (0x020e3514..0x020e95c0)
 *   - DWC Transport Send/Recv & Queue (0x020e96ac..0x020e9dc8)
 *   - DWC NVRAM / Config / Net Utilities (0x020e9ebc..0x020eae84)
 *   - ARM9 C++ Static Initializer Thunks (0x020eb314..0x020eb748)
 */
#ifndef PSZ_UPPER_V6_H
#define PSZ_UPPER_V6_H

/* Override nitro_sdk.h swapped MI_CpuFill16 / MI_CpuFill32 prototypes without
 * modifying any shared header. */
#define FUN_020654b4 _upper6_orig_FUN_020654b4
#define FUN_02065510 _upper6_orig_FUN_02065510
#include <psz_core.h>
#undef FUN_020654b4
#undef FUN_02065510

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER6_TO_U8(val)               ((u8)(val))
#define UPPER6_TO_U16(val)              ((u16)(val))
#define UPPER6_TO_S32(val)              ((s32)(val))
#define UPPER6_TO_U32(val)              ((u32)(val))
#define UPPER6_TO_U64(val)              ((u64)(val))
#define UPPER6_TO_CHAR(val)             ((char)(val))
#define UPPER6_TO_VOIDPTR(val)          ((void *)(val))
#define UPPER6_AS_U8_PTR(val)           ((u8 *)(val))
#define UPPER6_BOOL_SELECT(cond)        ((cond) ? 1 : 0)
#define UPPER6_SELECT(cond, a, b)       ((cond) ? (a) : (b))
#define UPPER6_SHIFT_RIGHT_S32(val, n)  (((s32)(val)) >> (n))
#define UPPER6_PTR_DIFF(hi, lo)         ((s32)((hi) - (lo)))
#define UPPER6_BYTESWAP16(val) \
    ((u16)((u8)((val) >> 8) | (((val) << 8) & 0xff00)))
#define UPPER6_KEY_DELIM_AT(ptr, len)   (((char *)((len) + (s32)(ptr)))[1])
#define UPPER6_PTR_TO_U32(ptr)          ((u32)(ptr))
#define UPPER6_ADDR_U32(sym)            ((u32)(sym))
#define UPPER6_INET_ALLOC_FN_WORD()     ((s32)FUN_020e05ac)
#define UPPER6_INET_FREE_FN_WORD()      ((s32)FUN_020e05d8)
#define UPPER6_MATCH_CB_PTR(fn)         ((void *)(fn))
#define UPPER6_RELOAD_MATCH_CTRL()      (Upper6_DwcMatch_GetCtrl())
#define UPPER6_TICKS_TO_MS(ticks)       (Upper6_U64Div(((ticks) << 6), 0x82eaULL))
#define UPPER6_TICKS_TO_MS_DIV(ticks)   ((((ticks) * 64ULL) / 0x82eaULL))

/* ---- Constants ---- */
#define DWC_BASE64_PAD_CHAR             '*'
#define DWC_BASE64_DOT_VAL              62
#define DWC_BASE64_DASH_VAL             63
#define DWC_BASE64_IN_GROUP             3u
#define DWC_BASE64_OUT_GROUP            4u
#define DWC_BASE64_BITS_PER_BYTE        8u
#define DWC_BASE64_BITS_PER_BYTE_S32    8
#define DWC_BASE64_BITS_PER_CHAR        6
#define DWC_BASE64_MASK_6BIT            0x3f

#define DWC_ERROR_NONE                  0u
#define DWC_ERROR_NETCONFIG_ANY         1u
#define DWC_ERROR_GHTTP_ANY             2u
#define DWC_ERROR_FRIENDS_SHORTAGE      3u
#define DWC_ERROR_SERVER_FULL           4u
#define DWC_ERROR_ND_ANY                5u
#define DWC_ERROR_NETWORK               6u
#define DWC_ERROR_DISCONNECTED          7u
#define DWC_ERROR_AC_ANY                8u
#define DWC_ERROR_FATAL                 9u

#define DWC_ERR_CAT_NONE                0u
#define DWC_ERR_CAT_DISCONNECT          1u
#define DWC_ERR_CAT_RETRY               2u
#define DWC_ERR_CAT_NETWORK             3u
#define DWC_ERR_CAT_FATAL_NET           4u
#define DWC_ERR_CAT_ND                  5u
#define DWC_ERR_CAT_COMMON              6u
#define DWC_ERR_CAT_FATAL               7u

#define DWC_ECODE_INET_START_FAIL       ((s32)0xffff3be9)
#define DWC_ECODE_INET_FATAL_BASE       (-0xd2f0)
#define DWC_ECODE_LOGIN_GP_BASE         0xee48u
#define DWC_ECODE_LOGIN_TIMEOUT         (-0xee8e)
#define DWC_ECODE_LOGIN_GT2_BASE        67000u
#define DWC_ECODE_FRIEND_GP_BASE        0x11558u
#define DWC_ECODE_MATCH_GP_BASE         0x13c68u
#define DWC_ECODE_MATCH_SB_BASE         0x14c08u
#define DWC_ECODE_MATCH_NN_BASE         86000
#define DWC_ECODE_MATCH_CMD_FATAL       (-0x14ff9)
#define DWC_ECODE_MATCH_GT2_BASE        87000u
#define DWC_ECODE_MATCH_QR2_RETRY       (-0x15194)
#define DWC_ECODE_MATCH_CANCEL_ERR      (-0x13a1a)
#define DWC_ECODE_MATCH_NN_FAIL_ERR     (-0x13a2e)
#define DWC_ECODE_QR2_LOGIN_BASE        0xfa00
#define DWC_ECODE_QR2_FRIEND_BASE       0x12110
#define DWC_ECODE_QR2_MATCH_BASE        0x14820
#define DWC_ECODE_QR2_OTHER_BASE        0x16f30
#define DWC_ECODE_GP_OTHER_BASE         0x16378
#define DWC_ECODE_TRANS_RECV_STATE_ERR  (-0x17d4a)
#define DWC_ECODE_TRANS_OVERFLOW_ERR    (-0x17d54)
#define DWC_ECODE_TRANS_ENQUEUE_ERR     (-0x17d5e)

#define DWC_GP_DETAIL_NEG1              0xffffffffu
#define DWC_GP_DETAIL_NEG2              0xfffffffeu
#define DWC_GP_DETAIL_NEG10             0xfffffff6u
#define DWC_GP_DETAIL_NEG20             0xffffffecu
#define DWC_GP_DETAIL_NEG30             0xffffffe2u
#define DWC_GP_DETAIL_NEG40             0xffffffd8u
#define DWC_GP_DETAIL_NEG50             0xffffffceu
#define DWC_GP_DETAIL_NEG70             0xffffffbau
#define DWC_GP_DETAIL_NEG80             0xffffffb0u

#define DWC_MEM_TYPE_LOGIN              0
#define DWC_MEM_TYPE_MATCH              4

#define DWC_INET_WORK_SIZE              100u
#define DWC_INET_STATE_INIT             1u
#define DWC_INET_STATE_CONNECTING       2u
#define DWC_INET_STATE_ERROR_CHECK      3u
#define DWC_INET_STATE_CLEANING         5u
#define DWC_INET_STATE_CLEANUP_WAIT     8u
#define DWC_INET_CLEANUP_SLEEP_MS       10
#define DWC_INET_MAX_ERR_CODE           0x63u
#define DWC_INET_INVALID_ERR_CODE       0xffu

#define DWC_RNG_LCG_MUL                 0x5d588b656c078965ULL
#define DWC_RNG_LCG_ADD                 0x00269ec3ULL
#define DWC_RNG_SEED_MASK               0x00ffffffULL

#define DWC_STATE_INIT                  0
#define DWC_STATE_CONNECTING            1
#define DWC_STATE_ONLINE                2
#define DWC_STATE_READY                 3
#define DWC_STATE_UPDATE_SERVERS        4
#define DWC_STATE_MATCHING              5
#define DWC_STATE_CONNECTED             6

#define DWC_CONN_MAX_SLOTS              32
#define DWC_GT2_EPHEMERAL_PORT_BASE     0xc000u
#define DWC_GT2_EPHEMERAL_PORT_RANGE    0x4000u

#define DWC_LOGIN_WORK_SIZE             0x280u
#define DWC_LOGIN_TIMEOUT_MS            0xea60ULL
#define DWC_FRIEND_POLL_INTERVAL_MS     0x12cULL
#define DWC_FRIEND_STATUS_BUF_SIZE      256
#define DWC_FRIEND_STATUS_MAX_LEN       0xff
#define DWC_FRIEND_RECORD_BYTES         12u
#define DWC_FRIEND_GP_STATUS_ONLINE     1
#define DWC_FRIEND_GP_STATUS_MATCH_OPEN 5
#define DWC_FRIEND_GP_STATUS_HOST_INFO  6

#define DWC_MATCH_TYPE_ANYBODY          0u
#define DWC_MATCH_TYPE_FRIENDS_SEARCH   1u
#define DWC_MATCH_TYPE_FRIENDS_HOST     2u
#define DWC_MATCH_TYPE_FRIENDS_CLIENT   3u

#define DWC_MATCH_STATE_SEARCH          1
#define DWC_MATCH_STATE_WAIT_HOST       3
#define DWC_MATCH_STATE_CONNECTING      4
#define DWC_MATCH_STATE_SYNCHRONIZING   6
#define DWC_MATCH_STATE_HOST_WAITING    10
#define DWC_MATCH_STATE_CLIENT_WAIT     11

#define DWC_MATCH_CLOSE_IDLE            0u
#define DWC_MATCH_CLOSE_ALL             1u
#define DWC_MATCH_CLOSE_SINGLE          2u

#define DWC_MATCH_AID_INVALID           0xff
#define DWC_MATCH_AID_MAX               0x20
#define DWC_MATCH_CMD_SUSPEND           5
#define DWC_MATCH_CMD_NEW_CLIENT_LIST   10
#define DWC_MATCH_CMD_CANCEL_ACK        0xc
#define DWC_MATCH_CMD_RESEND_TARGET     0xd
#define DWC_MATCH_CMD_DROP_PEERS        0x10
#define DWC_MATCH_QR2_RETRY_LIMIT       5u
#define DWC_MATCH_NN_RETRY_LIMIT        5
#define DWC_MATCH_NN_ERR_RETRY          3
#define DWC_MATCH_PROTO_VERSION         3
#define DWC_MATCH_BUDDY_BUF_SIZE        0x200
#define DWC_MATCH_BUDDY_MAX_TOKENS      0x80
#define DWC_MATCH_OPT_KEY_COUNT         0x9a
#define DWC_MATCH_UDP_AF_INET           2u
#define DWC_MATCH_UDP_QR2_PREFIX_0      0xfeu
#define DWC_MATCH_UDP_QR2_PREFIX_1      0xfdu
#define DWC_MATCH_UDP_QR2_BACKSLASH     0x5cu
#define DWC_MATCH_UDP_NN_MAGIC_LEN      6
#define DWC_MATCH_SB_MAX_SERVERS        20
#define DWC_MATCH_SLASH_DELIM           '/'

#define DWC_QR2_KEY_NUM_PLAYERS         8
#define DWC_QR2_KEY_MAX_PLAYERS         0xa
#define DWC_QR2_KEY_PID                 0x32
#define DWC_QR2_KEY_MATCH_TYPE          0x33
#define DWC_QR2_KEY_RESERVED            0x34
#define DWC_QR2_KEY_MATCH_VER           0x35
#define DWC_QR2_KEY_EVAL                0x36

#define DWC_TRANSPORT_SEND_QUEUE_CAP    0x8000
#define DWC_TRANSPORT_SEND_NODE_SIZE    0x10
#define DWC_TRANSPORT_FLUSH_RETRIES     3
#define DWC_TRANSPORT_HDR_BYTES         8
#define DWC_TRANSPORT_RECV_NONE         0u
#define DWC_TRANSPORT_RECV_READY        1u
#define DWC_TRANSPORT_RECV_BODY         2u
#define DWC_TRANSPORT_RECV_SYS          3u
#define DWC_TRANSPORT_RECV_DISCARD      4u
#define DWC_TRANSPORT_SYNC_CMD_SIZE     4

#define DWC_NVRAM_BLOCK_SIZE            0x100
#define DWC_NVRAM_BLOCK_COUNT           4
#define DWC_NVRAM_USERID_COPIES         2
#define DWC_NVRAM_AP_SLOT_COUNT         3
#define DWC_NVRAM_AP_UNUSED_MARKER      0xffu
#define DWC_NVRAM_AP_MAX_TYPE           2u
#define DWC_NVRAM_USERID_PACKED_LEN     0xe
#define DWC_NVRAM_CRC_DATA_LEN          0xfe
#define DWC_NVRAM_CRC_POLY              0xa001
#define DWC_NVRAM_PXI_CHANNEL           4
#define DWC_NVRAM_PXI_CMD_READ          1
#define DWC_NVRAM_PXI_CMD_WRITE         2
#define DWC_NVRAM_PXI_CMD_COMMIT        7
#define DWC_NVRAM_SPIN_CYCLES           0x40000
#define DWC_NVRAM_ID_43BIT_MASK         0x7ffffffffffULL
#define DWC_NVRAM_SCRAMBLE_XOR_A        0xd6u
#define DWC_NVRAM_SCRAMBLE_XOR_B        0x67u
#define DWC_NVRAM_NETMASK_MAX_BITS      0x20u

#define STATIC_FX_PARAM_2048            2048u
#define STATIC_FX_PARAM_4096            4096u
#define STATIC_FX_PARAM_4915            4915u
#define STATIC_FX_PARAM_6144            6144u
#define STATIC_FX_PARAM_8192            8192u
#define STATIC_FX_PARAM_9011            9011u
#define STATIC_FX_PARAM_10240           10240u
#define STATIC_FX_PARAM_12288           12288u
#define STATIC_FX_PARAM_28672           28672u
#define STATIC_FX_PARAM_69632           69632u
#define STATIC_FX_PARAM_102400          102400u
#define STATIC_FX_PARAM_122880          122880u
#define STATIC_FX_PARAM_0X10E000        0x10e000u
#define STATIC_FX_PARAM_0XF66           0xf66u

/* ---- Shared struct layouts ---- */

typedef struct DwcErrorState {
    u32 err_type;                       /* +0x00 */
    u32 err_code;                       /* +0x04 */
} DwcErrorState;

typedef struct DwcInetWork {
    s32 ap_status;                      /* +0x00 */
    u16 state;                          /* +0x04 */
    u16 substate;                       /* +0x06 */
    u16 connect_kind;                   /* +0x08 */
    u16 init_flag;                      /* +0x0a */
    u8 fatal_flag;                      /* +0x0c */
    u8 _pad0d[3];                       /* +0x0d..+0x0f */
    u32 auth_state;                     /* +0x10 */
} DwcInetWork;

typedef struct DwcInetGlobals {
    void *reserved;                     /* +0x00 */
    DwcInetWork *ctrl;                  /* +0x04 */
} DwcInetGlobals;

typedef struct DwcInetStartCfg {
    s32 alloc_fn;                       /* +0x00 */
    s32 free_fn;                        /* +0x04 */
    u8 connect_kind;                    /* +0x08 */
    u8 init_flag;                       /* +0x09 */
    u8 _pad0a[2];                       /* +0x0a..+0x0b */
} DwcInetStartCfg;

typedef struct DwcRngState {
    u64 state;                          /* +0x00 */
    u64 mul;                            /* +0x08 */
    u64 add;                            /* +0x10 */
} DwcRngState;

typedef struct DwcConnInfo {
    u8 index;                           /* +0x00 */
    u8 aid;                             /* +0x01 */
} DwcConnInfo;

typedef struct DwcMainWork {
    s32 gt2_socket;                     /* +0x000 */
    s32 _pad004[4];                     /* +0x004..+0x013 */
    s32 gt2_in_buf_size;                /* +0x014 */
    s32 gt2_out_buf_size;               /* +0x018 */
    s32 _pad01c[2];                     /* +0x01c..+0x023 */
    s32 state;                          /* +0x024 */
    s32 prev_state;                     /* +0x028 */
    u8 own_aid;                         /* +0x02c */
    u8 closing_all;                     /* +0x02d */
    u8 _pad02e[0x4a];                   /* +0x02e..+0x077 */
    s32 friend_update_cb;               /* +0x078 */
    s32 friend_update_param;            /* +0x07c */
    s32 match_anybody_cb;               /* +0x080 */
    s32 match_anybody_param;            /* +0x084 */
    s32 match_friends_cb;               /* +0x088 */
    s32 match_friends_param;            /* +0x08c */
    s32 _pad090[3];                     /* +0x090..+0x09b */
    s32 login_retry_count;              /* +0x09c */
    u8 _pad0a0[0x40];                   /* +0x0a0..+0x0df */
    char friend_work_a[0x100];          /* +0x0e0..+0x1df */
    char friend_work_b[0x1a5];          /* +0x1e0..+0x384 */
    u8 match_closing_flag;              /* +0x385 */
    u8 _pad386[0xe6];                   /* +0x386..+0x46b */
    s32 profile_ids[32];                /* +0x46c..+0x4eb */
    u8 _pad4ec[0x15c];                  /* +0x4ec..+0x647 */
    u8 aid_list[32];                    /* +0x648..+0x667 */
} DwcMainWork;

typedef struct DwcLoginWork {
    s32 *gp_conn;                       /* +0x000 */
    s32 state;                          /* +0x004 */
    s32 product_id;                     /* +0x008 */
    s32 game_code;                      /* +0x00c */
    s32 player_name;                    /* +0x010 */
    s32 login_cb;                       /* +0x014 */
    s32 login_param;                    /* +0x018 */
    s32 user_data;                      /* +0x01c */
    s32 _pad020;                        /* +0x020 */
    s32 auth_work;                      /* +0x024 */
    s32 _pad028[2];                     /* +0x028..+0x02f */
    s32 gp_connecting;                  /* +0x030 */
    u64 connect_start_tick;             /* +0x034..+0x03b */
    u8 _pad03c[0x0c];                   /* +0x03c..+0x047 */
    char unique_nick[0x100];            /* +0x048..+0x147 */
    char password[0x40];                /* +0x148..+0x187 */
} DwcLoginWork;

typedef struct DwcLoginGlobals {
    void *reserved;                     /* +0x00 */
    DwcLoginWork *ctrl;                 /* +0x04 */
} DwcLoginGlobals;

typedef struct DwcGpConnCore {
    s32 _pad000[0x8f];                  /* +0x000..+0x23b */
    s32 status;                         /* +0x23c */
    u8 _pad240[0x178];                  /* +0x240..+0x3b7 */
    char status_string[0x100];          /* +0x3b8..+0x4b7 */
    char location_string[0x100];        /* +0x4b8..+0x5b7 */
} DwcGpConnCore;

typedef struct DwcFriendData {
    u8 raw[12];                         /* +0x00..+0x0b */
} DwcFriendData;

typedef struct DwcGpBuddyStatus {
    s32 profile_id;                     /* +0x000 */
    s32 status;                         /* +0x004 */
    char status_string[0x100];          /* +0x008..+0x107 */
    char location_string[0x10c];        /* +0x108..+0x213 */
} DwcGpBuddyStatus;

typedef struct DwcGpBuddyMsgArg {
    s32 profile_id;                     /* +0x00 */
    u32 date;                           /* +0x04 */
    s32 index;                          /* +0x08 */
} DwcGpBuddyMsgArg;

typedef struct DwcFriendWork {
    s32 state;                          /* +0x00 */
    DwcGpConnCore **gp_conn;            /* +0x04 */
    s32 poll_count;                     /* +0x08 */
    u64 last_poll_tick;                 /* +0x0c..+0x13 */
    s32 friend_list_len;                /* +0x14 */
    DwcFriendData *friend_list;         /* +0x18 */
    u8 sync_step;                       /* +0x1c */
    u8 list_changed;                    /* +0x1d */
    u8 buddy_state;                     /* +0x1e */
    u8 update_flag;                     /* +0x1f */
    u32 _pad20[3];                      /* +0x20..+0x2b */
    void (*update_cb)(s32 err, u8 changed, s32 param);            /* +0x2c */
    s32 update_param;                   /* +0x30 */
    void (*status_cb)(s32 idx, s32 status, void *loc, s32 param); /* +0x34 */
    s32 status_param;                   /* +0x38 */
    void (*delete_cb)(s32 idx, s32 reason, s32 param);            /* +0x3c */
    s32 delete_param;                   /* +0x40 */
    void (*buddy_cb)(s32 idx, s32 param);                         /* +0x44 */
    s32 buddy_param;                    /* +0x48 */
    u32 _pad4c[4];                      /* +0x4c..+0x5b */
    void *temp_buf;                     /* +0x5c */
} DwcFriendWork;

typedef struct DwcFriendGlobals {
    void *reserved[3];                  /* +0x00..+0x0b */
    DwcFriendWork *ctrl;                /* +0x0c */
} DwcFriendGlobals;

typedef struct DwcMatchEvalCtrl {
    u8 active;                          /* +0x00 */
    u8 min_peers;                       /* +0x01 */
    u8 eval_flag;                       /* +0x02 */
    u8 _pad03;                          /* +0x03 */
    s32 timeout_ms;                     /* +0x04 */
    s32 step_count;                     /* +0x08 */
    s32 retry_count;                    /* +0x0c */
    u64 start_tick;                     /* +0x10..+0x17 */
    u64 last_tick;                      /* +0x18..+0x1f */
} DwcMatchEvalCtrl;

typedef struct DwcMatchCtrl {
    u32 _pad000;                        /* +0x000 */
    s32 *gt2_socket_ptr;                /* +0x004 */
    u32 _pad008;                        /* +0x008 */
    u8 _pad00c;                         /* +0x00c */
    u8 num_clients;                     /* +0x00d */
    u8 active_client_count;             /* +0x00e */
    u8 _pad00f;                         /* +0x00f */
    s32 qr2_handle;                     /* +0x010 */
    u8 max_clients;                     /* +0x014 */
    u8 match_type;                      /* +0x015 */
    u8 target_clients;                  /* +0x016 */
    u8 cancel_ack_flag;                 /* +0x017 */
    u8 cleanup_done_flag;               /* +0x018 */
    u8 _pad019[7];                      /* +0x019..+0x01f */
    s32 pending_cancel_pid;             /* +0x020 */
    s32 peer_ips[32];                   /* +0x024..+0x0a3 */
    u16 peer_ports[32];                 /* +0x0a4..+0x0e3 */
    void *sb_handle;                    /* +0x0e4 */
    u32 _pad0e8[3];                     /* +0x0e8..+0x0f3 */
    s32 peer_pids[32];                  /* +0x0f4..+0x173 */
    u8 _pad174[8];                      /* +0x174..+0x17b */
    u8 connect_retry_count;             /* +0x17c */
    u8 qr2_retry_count;                 /* +0x17d */
    u8 _pad17e[2];                      /* +0x17e..+0x17f */
    s32 connect_target_pid;             /* +0x180 */
    s32 connect_target_ip;              /* +0x184 */
    s32 connect_target_port;            /* +0x188 */
    u32 _pad18c[4];                     /* +0x18c..+0x19b */
    void *natneg_cookie;                /* +0x19c */
    s32 match_state;                    /* +0x1a0 */
    u8 _pad1a4[3];                      /* +0x1a4..+0x1a6 */
    u8 cancel_pending;                  /* +0x1a7 */
    u8 close_state;                     /* +0x1a8 */
    u8 suspend_flag;                    /* +0x1a9 */
    u8 _pad1aa[4];                      /* +0x1aa..+0x1ad */
    u8 stop_accept_pending;             /* +0x1ae */
    u8 _pad1af;                         /* +0x1af */
    u16 sync_token;                     /* +0x1b0 */
    u8 _pad1b2[0x1a];                   /* +0x1b2..+0x1cb */
    u64 resume_tick;                    /* +0x1cc..+0x1d3 */
    u8 _pad1d4[0x0c];                   /* +0x1d4..+0x1df */
    u64 sync_cmd_tick;                  /* +0x1e0..+0x1e7 */
    u64 ctrl_cmd_tick;                  /* +0x1e8..+0x1ef */
    u32 _pad1f0[4];                     /* +0x1f0..+0x1ff */
    s32 own_pid;                        /* +0x200 */
    s32 suspend_pid;                    /* +0x204 */
    s32 target_host_pid;                /* +0x208 */
    s32 new_client_pid;                 /* +0x20c */
    s32 peer_pub_ips[32];               /* +0x210..+0x28f */
    u16 peer_pub_ports[32];             /* +0x290..+0x2cf */
    u8 peer_aids[32];                   /* +0x2d0..+0x2ef */
    u32 aid_bitmap;                     /* +0x2f0 */
    u32 game_name;                      /* +0x2f4 */
    u32 secret_key;                     /* +0x2f8 */
    s32 friend_list_ptr;                /* +0x2fc */
    u32 _pad300;                        /* +0x300 */
    u8 friend_indices[0x40];            /* +0x304..+0x343 */
    s32 friend_index_count;             /* +0x344 */
    s32 pending_peer_count;             /* +0x348 */
    s32 pending_host_pid;               /* +0x34c */
    s32 pending_peer_pids[31];          /* +0x350..+0x3cb */
    u8 new_client_aid;                  /* +0x3cc */
    u8 _pad3cd[0x97];                   /* +0x3cd..+0x463 */
    void (*match_cb)(s32 err, s32 cancel, s32 is_self, s32 is_host, s32 friend_idx, s32 param); /* +0x464 */
    s32 match_cb_param;                 /* +0x468 */
    s32 new_client_cb;                  /* +0x46c */
    s32 new_client_param;               /* +0x470 */
    u32 _pad474[2];                     /* +0x474..+0x47b */
    void (*stop_accept_cb)(s32 param);  /* +0x47c */
    s32 stop_accept_param;              /* +0x480 */
} DwcMatchCtrl;

typedef struct DwcMatchGlobals {
    DwcMatchEvalCtrl *eval_ctrl;        /* +0x00 */
    DwcMatchCtrl *ctrl;                 /* +0x04 */
    void *opt_buf;                      /* +0x08 */
    u32 _pad0c[2];                      /* +0x0c..+0x13 */
    s32 sb_free_pending;                /* +0x14 */
    s32 sb_in_callback;                 /* +0x18 */
    u8 eval_flag;                       /* +0x1c */
    u8 eval_reset;                      /* +0x1d */
    u8 _pad1e[2];                       /* +0x1e..+0x1f */
} DwcMatchGlobals;

typedef struct DwcMatchOptKeyEntry {
    u8 key_id;                          /* +0x00 */
    u8 key_type;                        /* +0x01 */
    u16 _pad02;                         /* +0x02 */
    void *name;                         /* +0x04 */
    void *value;                        /* +0x08 */
} DwcMatchOptKeyEntry;

typedef struct DwcSbInstance {
    u8 _pad00[0xb4];                    /* +0x00..+0xb3 */
    s32 search_state;                   /* +0xb4 */
} DwcSbInstance;

typedef struct DwcNatNegReq {
    u8 is_host;                         /* +0x00 */
    u8 _pad01;                          /* +0x01 */
    u16 port;                           /* +0x02 */
    s32 ip;                             /* +0x04 */
    s32 cookie;                         /* +0x08 */
} DwcNatNegReq;

typedef struct DwcUdpSockAddr {
    u8 len;                             /* +0x00 */
    u8 family;                          /* +0x01 */
    u16 port;                           /* +0x02 */
    s32 addr;                           /* +0x04 */
} DwcUdpSockAddr;

typedef struct DwcSendQueueNode {
    s32 gt2_conn;                       /* +0x00 */
    void *payload;                      /* +0x04 */
    s32 size;                           /* +0x08 */
    struct DwcSendQueueNode *next;      /* +0x0c */
} DwcSendQueueNode;

typedef struct DwcSendQueueHead {
    DwcSendQueueNode *head;             /* +0x00 */
    s32 total_bytes;                    /* +0x04 */
} DwcSendQueueHead;

typedef struct DwcTransportConn {
    void *send_buf;                     /* +0x00 */
    u8 *recv_buf;                       /* +0x04 */
    s32 recv_buf_size;                  /* +0x08 */
    s32 send_cur;                       /* +0x0c */
    s32 recv_cur;                       /* +0x10 */
    s32 send_total;                     /* +0x14 */
    s32 recv_total;                     /* +0x18 */
    u8 send_state;                      /* +0x1c */
    u8 recv_state;                      /* +0x1d */
    u8 prev_recv_state;                 /* +0x1e */
    u8 _pad1f;                          /* +0x1f */
    u16 send_header_type;               /* +0x20 */
    u16 recv_header_type;               /* +0x22 */
    u64 recv_timeout_tick;              /* +0x24..+0x2b */
    s32 recv_timeout_ms;                /* +0x2c */
} DwcTransportConn;

typedef struct DwcTransportCtrl {
    DwcTransportConn connections[32];   /* +0x000..+0x5ff */
    void (*send_cb)(s32 size, s32 aid);                 /* +0x600 */
    void (*recv_cb)(s32 aid, void *buf, s32 size);      /* +0x604 */
    s32 timeout_cb;                     /* +0x608 */
    s32 _pad60c;                        /* +0x60c */
    u16 send_split_max;                 /* +0x610 */
    u16 _pad612;                        /* +0x612 */
} DwcTransportCtrl;

typedef struct DwcNvramState {
    s32 _pad00;                         /* +0x00 */
    s32 _pad04;                         /* +0x04 */
    s32 config_offset;                  /* +0x08 */
} DwcNvramState;

typedef struct DwcNvramUserId {
    u64 primary_id;                     /* +0x00 */
    u64 backup_id;                      /* +0x08 */
    u32 valid;                          /* +0x10 */
} DwcNvramUserId;

typedef struct DwcNvramRawUserId {
    u64 primary_id;                     /* +0x00 */
    u64 backup_id;                      /* +0x08 */
    u16 flags;                          /* +0x10 */
    u16 crc;                            /* +0x12 */
} DwcNvramRawUserId;

typedef struct DwcNvramApSlot {
    u8 _pad00[0x40];                    /* +0x00..+0x3f */
    u8 ssid[0x80];                      /* +0x40..+0xbf */
    u8 ip_addr[4];                      /* +0xc0..+0xc3 */
    u8 gateway[4];                      /* +0xc4..+0xc7 */
    u8 dns_primary[4];                  /* +0xc8..+0xcb */
    u8 dns_secondary[4];                /* +0xcc..+0xcf */
    u8 subnet_bits;                     /* +0xd0 */
    u8 _pad_d1[0x16];                   /* +0xd1..+0xe6 */
    u8 ap_type;                         /* +0xe7 */
    u8 _pad_e8[0x08];                   /* +0xe8..+0xef */
    u8 user_id_packed[0x0e];            /* +0xf0..+0xfd */
    u16 crc16;                          /* +0xfe..+0xff */
} DwcNvramApSlot;

typedef struct DwcNvramWriteWork {
    DwcNvramApSlot blocks[4];           /* +0x000..+0x3ff */
    u8 verify_buf[0x100];               /* +0x400..+0x4ff */
    u8 crc_table[0x100];                /* +0x500..+0x5ff */
} DwcNvramWriteWork;

typedef struct DwcNvramUserIdWork {
    DwcNvramApSlot block;               /* +0x000..+0x0ff */
    u8 verify_buf[0x100];               /* +0x100..+0x1ff */
    u8 crc_table[0x100];                /* +0x200..+0x2ff */
} DwcNvramUserIdWork;

typedef union DwcU64Words {
    u64 u64_val;
    u32 u32_val[2];
    u8 u8_val[8];
} DwcU64Words;

typedef struct StaticPair64 {
    u32 lo;                             /* +0x00 */
    u32 hi;                             /* +0x04 */
} StaticPair64;

/* ---- Global data bridges (preserve exact twin relocation symbols) ---- */
#define g_DwcGt2SockKey                 DAT_020e1d75
#define g_DwcGt2UnrecUdpTag             DAT_020e45a1
#define g_DwcGt2RecvTag                 DAT_020e4641
#define g_StaticZeroPair64              DAT_020ebb98
#define g_DwcZeroIpv4                   DAT_020f603c
#define g_DwcScramblePerm               DAT_020f6040
#define g_DwcScrambleSbox               DAT_020f6048
#define g_StaticFxParamA0               DAT_020f8e18
#define g_StaticFxParamA1               DAT_020f8e1c
#define g_StaticFxParamA2               DAT_020f8e20
#define g_StaticFxParamA3               DAT_020f8e24
#define g_StaticFxParamA4               DAT_020f8e28
#define g_StaticFxParamA5               DAT_020f8e2c
#define g_StaticFxParamA6               DAT_020f8e30
#define g_StaticFxParamA7               DAT_020f8e34
#define g_StaticFxParamB0               DAT_020f97e0
#define g_StaticFxParamB1               DAT_020f97e4
#define g_StaticFxParamB2               DAT_020f97e8
#define g_StaticFxParamB3               DAT_020f97ec
#define g_StaticFxParamB4               DAT_020f97f0
#define g_StaticFxParamB5               DAT_020f97f4
#define g_StaticCamFxC                  DAT_020fa764
#define g_StaticCamFxB                  DAT_020fa768
#define g_StaticCamFxA                  DAT_020fa76c
#define g_StaticCamVec0                 DAT_020fa770
#define g_StaticCamVec1                 DAT_020fa77c
#define g_StaticCamVec2                 DAT_020fa788
#define g_StaticCamVec3                 DAT_020fa794
#define g_StaticCamVec4                 DAT_020fa7a0
#define g_StaticCamPairs                DAT_020fa7ac
#define g_StaticStageCurvesA            DAT_020fb604
#define g_StaticStagePosY               DAT_020fb618
#define g_StaticStageCurvesB            DAT_020fb684
#define g_DwcNatNegMagic                DAT_020feb34
#define g_DwcBase64Alphabet             DAT_02100904
#define g_DwcOnlineStatusStr            DAT_02101714
#define g_DwcMatchStatusIdle            DAT_02101748
#define g_DwcIntFmtStr                  DAT_0210174c
#define g_DwcKeyMatchVer                DAT_02101758
#define g_DwcKeyMaxClients              DAT_0210178c
#define g_DwcKeyNumClients              DAT_02101790
#define g_DwcKeyPid                     DAT_02101794
#define g_DwcKeyMatchType               DAT_0210179c
#define g_DwcKeyReserved                DAT_021017a8
#define g_DwcKeyProtoVer                DAT_021017b4
#define g_DwcKeyEval                    DAT_021017c0
#define g_DwcBuddyMsgFmt                DAT_02101844
#define g_DwcBuddyMsgPrefix             DAT_0210184c
#define g_DwcBuddyMsgSuffix             DAT_02101854
#define g_DwcKeyMaxPlayers              DAT_02101858
#define g_DwcKeyNumPlayers              DAT_02101864
#define g_StaticObj0211a210             DAT_0211a210
#define g_DwcErrorState                 DAT_0211dc8c
#define g_DwcInetGlobals                DAT_0211dc9c
#define g_DwcInetGlobalsAlt             D_0211dc9c
#define g_DwcRngState                   DAT_0211dca4
#define g_DwcRngSeedWord                D_0211dca4
#define g_DwcMainWork                   DAT_0211dcbc
#define g_DwcMainWorkAlt                D_0211dcbc
#define g_DwcConnTable                  DAT_0211dcc4
#define g_DwcLoginGlobals               DAT_0211de44
#define g_DwcLoginGlobalsAlt            D_0211de44
#define g_DwcFriendGlobals              DAT_0211de50
#define g_DwcFriendGlobalsAlt           D_0211de50
#define g_DwcMatchGlobals               DAT_0211de64
#define g_DwcMatchGlobalsAlt            D_0211de64
#define g_DwcMatchOptKeys               DAT_0211de84
#define g_DwcConnectedAidBuf            DAT_0211e5bc
#define g_DwcSendQueue                  DAT_0211e5dc
#define g_DwcSendQueueHeadPtr           data_0211e5dc
#define g_DwcTransportCtrl              DAT_0211e5e4
#define g_DwcTransportCtrlAlt           D_0211e5e4
#define g_DwcNvramState                 DAT_0211e5e8
#define g_DwcNvramPackedBuf             DAT_0211e5f4
#define g_DwcNvramPackedBackup          DAT_0211e5f9
#define g_DwcNvramPackedFlags           DAT_0211e5fe
#define g_DwcNvramPackedCrc             DAT_0211e600

extern char DAT_020e1d75[];
extern char DAT_020e45a1[];
extern char DAT_020e4641[];
extern const StaticPair64 DAT_020ebb98;
extern u32 DAT_020f603c;
extern u8 DAT_020f6040[];
extern u8 DAT_020f6048[];
extern u8 DAT_020f8e18[];
extern u8 DAT_020f8e1c[];
extern u8 DAT_020f8e20[];
extern u8 DAT_020f8e24[];
extern u8 DAT_020f8e28[];
extern u8 DAT_020f8e2c[];
extern u8 DAT_020f8e30[];
extern u8 DAT_020f8e34[];
extern u8 DAT_020f97e0[];
extern u8 DAT_020f97e4[];
extern u8 DAT_020f97e8[];
extern u8 DAT_020f97ec[];
extern u8 DAT_020f97f0[];
extern u8 DAT_020f97f4[];
extern u32 DAT_020fa764;
extern u32 DAT_020fa768;
extern u32 DAT_020fa76c;
extern VecFx32 DAT_020fa770;
extern VecFx32 DAT_020fa77c;
extern VecFx32 DAT_020fa788;
extern VecFx32 DAT_020fa794;
extern VecFx32 DAT_020fa7a0;
extern u32 DAT_020fa7ac[];
extern u32 DAT_020fb604[];
extern u32 DAT_020fb618[];
extern u32 DAT_020fb684[];
extern u8 DAT_020feb34[];
extern const char *DAT_02100904;
extern s32 DAT_02101714;
extern const char DAT_02101748[];
extern const char DAT_0210174c[];
extern const char DAT_02101758[];
extern const char DAT_0210178c[];
extern const char DAT_02101790[];
extern char DAT_02101794[];
extern char DAT_0210179c[];
extern char DAT_021017a8[];
extern char DAT_021017b4[];
extern char DAT_021017c0[];
extern char DAT_02101844[];
extern char DAT_0210184c[];
extern char DAT_02101854[];
extern char DAT_02101858[];
extern char DAT_02101864[];
extern u8 DAT_0211a210[];
extern DwcErrorState DAT_0211dc8c;
extern DwcInetGlobals DAT_0211dc9c;
extern DwcInetGlobals D_0211dc9c;
extern DwcRngState DAT_0211dca4;
extern u64 D_0211dca4;
extern DwcMainWork *DAT_0211dcbc;
extern DwcMainWork *D_0211dcbc;
extern u32 DAT_0211dcc4[32];
extern DwcLoginGlobals DAT_0211de44;
extern DwcLoginGlobals D_0211de44;
extern DwcFriendGlobals DAT_0211de50;
extern DwcFriendGlobals D_0211de50;
extern DwcMatchGlobals DAT_0211de64;
extern DwcMatchGlobals D_0211de64;
extern DwcMatchOptKeyEntry DAT_0211de84[154];
extern u8 DAT_0211e5bc[32];
extern DwcSendQueueHead DAT_0211e5dc;
extern DwcSendQueueNode *data_0211e5dc;
extern DwcTransportCtrl *DAT_0211e5e4;
extern DwcTransportCtrl *D_0211e5e4;
extern DwcNvramState DAT_0211e5e8;
extern u8 DAT_0211e5f4[];
extern u8 DAT_0211e5f9[];
extern u8 DAT_0211e5fe[];
extern u8 DAT_0211e600[];

/* ---- External callee bridges ---- */
#define Upper6_SpinWaitLoops            FUN_020004fa
#define Upper6_MemCmp                   FUN_020015ac
#define Upper6_StrLen                   FUN_02003c70
#define Upper6_StrCpy                   FUN_02003c8c
#define Upper6_StrChr                   FUN_02003f6c
#define Upper6_StrToL                   FUN_02005738
#define Upper6_U64Div                   FUN_0200a338
#define Upper6_Ssl_SetPriority          FUN_02028ad4
#define Upper6_StaticFxParam_Init       FUN_02042960
#define Upper6_Crc16_InitTable          FUN_0205fd54
#define Upper6_Crc16_Calc               FUN_0205fe7c
#define Upper6_CpuFill16                FUN_020654b4
#define Upper6_CpuFill32                FUN_02065510
#define Upper6_OsSleepMs                FUN_02066c68
#define Upper6_DcInvalidateRange        FUN_020673d4
#define Upper6_DcStoreRange             FUN_020673f0
#define Upper6_OsGetTick                FUN_02067e0c
#define Upper6_OsGetMacAddress          FUN_020684f4
#define Upper6_OsPanicReset             FUN_02068728
#define Upper6_Pxi_SetFifoRecvCb        FUN_02068850
#define Upper6_Pxi_IsCallbackReady      FUN_0206889c
#define Upper6_GlobalObj_Ctor           FUN_02073ccc
#define Upper6_StagePosTuple_InitY      FUN_02076c4c
#define Upper6_FxDiv_StoreResult        FUN_020bc610
#define Upper6_Gp_Process               FUN_020c88ac
#define Upper6_Gp_Connect               FUN_020c890c
#define Upper6_Gp_GetBuddyStatus        FUN_020c8d2c
#define Upper6_Gp_GetBuddyIndex         FUN_020c8e5c
#define Upper6_Gp_IsBuddy               FUN_020c8ec8
#define Upper6_Gp_DeleteBuddy           FUN_020c8f20
#define Upper6_Gp_SetStatus             FUN_020c8f64
#define Upper6_Gp_SendBuddyMsg          FUN_020c912c
#define Upper6_Gt2_CreateSocket         FUN_020d34b0
#define Upper6_Gt2_SetRecvCb            FUN_020d34f4
#define Upper6_Gt2_Send                 FUN_020d3600
#define Upper6_Gt2_CloseConnection      FUN_020d36d4
#define Upper6_Gt2_CloseAllConnections  FUN_020d36ec
#define Upper6_Gt2_GetSocketHandle      FUN_020d374c
#define Upper6_Gt2_SetUnrecUdpCb        FUN_020d3750
#define Upper6_Gt2_GetConnInfo          FUN_020d377c
#define Upper6_Gt2_IpPortToString       FUN_020d514c
#define Upper6_NatNeg_Begin             FUN_020d5df0
#define Upper6_NatNeg_Cancel            FUN_020d5e78
#define Upper6_Sb_ProcessUdpPacket      FUN_020d62b0
#define Upper6_Sb_Think                 FUN_020d651c
#define Upper6_Sb_StopSearch            FUN_020d6674
#define Upper6_Qr2_RegisterKey          FUN_020d6724
#define Upper6_Qr2_ParseQuery           FUN_020d7288
#define Upper6_Qr2_RegisterKeyName      FUN_020d77c0
#define Upper6_Sb_ServerGetIntValue     FUN_020d81b0
#define Upper6_Sb_New                   FUN_020d88d8
#define Upper6_Sb_Free                  FUN_020d8960
#define Upper6_Sb_AddServer             FUN_020d8a80
#define Upper6_Sb_GetServer             FUN_020d8b30
#define Upper6_Wcm_InitAndStart         FUN_020da80c
#define Upper6_Wcm_GetErrorCode         FUN_020da9f4
#define Upper6_Wcm_Cleanup              FUN_020daa48
#define Upper6_Wcm_ConnectAp            FUN_020daa78
#define Upper6_DwcAcc_IsBuddyValid      FUN_020dd270
#define Upper6_DwcAcc_GetFriendPid      FUN_020dd83c
#define Upper6_DwcNas_Stop              FUN_020ddaf4
#define Upper6_DwcNas_Cleanup           FUN_020ddb54
#define Upper6_DwcError_HasError        FUN_020e0558
#define Upper6_DwcError_Set             FUN_020e056c
#define Upper6_DwcMem_GetBlockSize      FUN_020e0594
#define Upper6_DwcMem_Alloc             FUN_020e05ac
#define Upper6_DwcMem_AllocEx           FUN_020e05b8
#define Upper6_DwcMem_Free              FUN_020e05d8
#define Upper6_DwcInet_Process          FUN_020e07e0
#define Upper6_DwcInet_GetState         FUN_020e088c
#define Upper6_DwcInet_IsFatalError     FUN_020e0a0c
#define Upper6_DwcCommon_FormatKeyValue FUN_020e0a6c
#define Upper6_DwcCommon_AppendKeyValue FUN_020e0a94
#define Upper6_DwcMain_IsValidAid       FUN_020e1508
#define Upper6_DwcMain_GetState         FUN_020e1534
#define Upper6_DwcConn_GetAidFromConn   FUN_020e160c
#define Upper6_DwcConn_SetIndexFromConn FUN_020e1618
#define Upper6_DwcConn_ClearTables      FUN_020e1640
#define Upper6_DwcConn_GetActiveSlot    FUN_020e1664
#define Upper6_DwcConn_HasAid           FUN_020e16cc
#define Upper6_DwcMain_SetState         FUN_020e170c
#define Upper6_DwcMain_FriendUpdateCb   FUN_020e18e0
#define Upper6_DwcMain_MatchDoneCb      FUN_020e1908
#define Upper6_DwcLogin_GetUserData     FUN_020e1ea8
#define Upper6_DwcLogin_HandleError     FUN_020e1ebc
#define Upper6_DwcLogin_ProcessAuth     FUN_020e21ec
#define Upper6_DwcLogin_IsLoggedIn      FUN_020e2454
#define Upper6_DwcFriend_GetStatusStr   FUN_020e2470
#define Upper6_DwcFriend_GetStatusImpl  FUN_020e2480
#define Upper6_DwcFriend_GetProfileId   FUN_020e2a24
#define Upper6_DwcFriend_ClearState     FUN_020e2be0
#define Upper6_DwcFriend_DeleteAndSwap  FUN_020e2db0
#define Upper6_DwcMatch_RequestClose    FUN_020e34e0
#define Upper6_DwcMatch_InitQr2Host     FUN_020e38f0
#define Upper6_DwcMatch_StartAnybody    FUN_020e3a14
#define Upper6_DwcMatch_RemoveSlot      FUN_020e4db8
#define Upper6_DwcMatch_GetAidListPtr   FUN_020e4fac
#define Upper6_DwcMatch_ResetPeerList   FUN_020e5138
#define Upper6_DwcMatch_StartSbSearch   FUN_020e5564
#define Upper6_DwcMatch_SendMatchReq    FUN_020e5714
#define Upper6_DwcMatch_SendCommand     FUN_020e59d8
#define Upper6_DwcMatch_DispatchCommand FUN_020e5cc8
#define Upper6_DwcMatch_DispatchSuspend FUN_020e6b74
#define Upper6_DwcMatch_SendClientReq   FUN_020e6b94
#define Upper6_DwcMatch_SendHostSync    FUN_020e6cf4
#define Upper6_DwcMatch_AbortIfNotClose FUN_020e7b3c
#define Upper6_DwcMatch_CloseAllConns   FUN_020e7c40
#define Upper6_DwcMatch_FreeAllOptKeys  FUN_020e8374
#define Upper6_DwcMatch_SbCallback      FUN_020e8ae4
#define Upper6_DwcMatch_NatNegProgress  FUN_020e92f4
#define Upper6_DwcMatch_NatNegCompleted FUN_020e92f8
#define Upper6_DwcMatch_SetCtrl         FUN_020e9610
#define Upper6_DwcMatch_GetCtrl         FUN_020e961c
#define Upper6_DwcMatch_SetState        FUN_020e9628
#define Upper6_DwcTransport_CanSendMore FUN_020e9684
#define Upper6_DwcTransport_IsQueueEmpty FUN_020e969c
#define Upper6_DwcTransport_SendRaw     FUN_020e9830
#define Upper6_DwcTransport_ParseHdr    FUN_020e99a0
#define Upper6_DwcTransport_GetHdrSize  FUN_020e99d0
#define Upper6_DwcTransport_GetSendSt   FUN_020e9be4
#define Upper6_DwcTransport_GetRecvSt   FUN_020e9bf8
#define Upper6_DwcTransport_OnSendDone  FUN_020e9e58
#define Upper6_DwcTransport_GetFreeSp   FUN_020e9e80
#define Upper6_DwcNet_PrefixLenToMask   FUN_020ea16c
#define Upper6_DwcNet_IsNonZero32       FUN_020ea194
#define Upper6_DwcNet_IsValidUnicast    FUN_020ea1ec
#define Upper6_DwcNvram_PxiSendCmd      FUN_020ea20c
#define Upper6_DwcNvram_VerifyBlock     FUN_020ea5b4
#define Upper6_DwcNvram_PxiCallback     FUN_020ea628
#define Upper6_DwcNvram_LoadUserIdRaw   FUN_020eab5c

typedef void (*Upper6_VoidCb)(void);
typedef s32 (*Upper6_SendFlushFn)(s32 conn, void *payload, s32 size, s32 reliable);

extern void FUN_020004fa(s32 cycles);
extern s32 FUN_020015ac(const void *lhs, const void *rhs, s32 len);
extern u32 FUN_02003c70(const char *str);
extern char *FUN_02003c8c(char *dst, const char *src);
extern char *FUN_02003f6c(const char *str, s32 ch);
extern s32 FUN_02005738(const char *str, char **endptr, s32 base);
extern u64 FUN_0200a338(u64 numer, u64 denom);
extern void FUN_02028ad4(u32 priority);
extern void FUN_02042960(void *param, u32 value);
extern void FUN_0205fd54(void *table, s32 poly);
extern u16 FUN_0205fe7c(void *table, const void *data, s32 len);
extern void FUN_020654b4(s32 fill_val, void *dst, u32 size);
extern void FUN_02065510(u32 fill_val, void *dst, u32 size);
extern void FUN_02066c68(s32 ms);
extern void FUN_020673d4(void *addr, s32 size);
extern void FUN_020673f0(void *addr, s32 size);
extern u64 FUN_02067e0c();
extern void FUN_020684f4(void *out_mac);
extern void FUN_02068728(void);
extern void FUN_02068850(s32 channel, Upper6_VoidCb callback);
extern s32 FUN_0206889c(s32 channel, s32 flag);
extern u32 FUN_02073ccc(u32 obj_addr);
extern void FUN_02076c4c(void *pos, u32 y_value);
extern void FUN_020bc610(void *dst, const u32 *a, const u32 *b);
extern s32 FUN_020c88ac(void *gp_conn);
extern s32 FUN_020c890c(void *gp_conn, char *nick, char *pass, s32 firewall, s32 blocking, s32 cb, s32 param);
extern s32 FUN_020c8d2c(void *gp_conn, s32 index, void *out_status);
extern s32 FUN_020c8e5c(void *gp_conn, s32 profile_id, s32 *out_index);
extern s32 FUN_020c8ec8(void *gp_conn, s32 profile_id);
extern void FUN_020c8f20(void *gp_conn, s32 profile_id);
extern s32 FUN_020c8f64(void *gp_conn, s32 status, const void *status_str, const void *loc_str);
extern s32 FUN_020c912c(void *gp_conn, s32 profile_id, const char *msg);
extern s32 FUN_020d34b0(s32 *out_sock, s32 local_addr, s32 in_buf, s32 out_buf, const char *key);
extern void FUN_020d34f4(s32 sock, const char *cb);
extern s32 FUN_020d3600(s32 conn, const void *data, s32 size, s32 reliable);
extern void FUN_020d36d4(s32 conn);
extern void FUN_020d36ec(s32 sock);
extern s32 FUN_020d374c(s32 sock);
extern void FUN_020d3750(s32 sock, const char *cb);
extern DwcConnInfo *FUN_020d377c(u32 conn);
extern s32 FUN_020d514c(s32 ip, u16 port, s32 flags);
extern s32 FUN_020d5df0(s32 sock, s32 cookie, u8 is_host, void *progress_cb, void *completed_cb, void *userdata);
extern void FUN_020d5e78(void *cookie);
extern void FUN_020d62b0(u8 *data, s32 len, void *from_addr);
extern void FUN_020d651c(void *sb);
extern void FUN_020d6674(s32 qr2_handle);
extern void FUN_020d6724(void *key_buf, s32 key_id);
extern void FUN_020d7288(s32 qr2_handle, u8 *data, s32 len, void *from_addr);
extern void FUN_020d77c0(s32 key_id, const char *name);
extern s32 FUN_020d81b0(void *server, const char *key, s32 default_val);
extern void *FUN_020d88d8(u32 game_name, u32 query_name, u32 secret_key, s32 query_ver, s32 max_updates, s32 lan_browse, s32 flag, void *cb, s32 param);
extern void FUN_020d8960(void *sb);
extern s32 FUN_020d8a80(void *sb, s32 ip_str, u16 port, s32 cookie);
extern void *FUN_020d8b30(void *sb, s32 index);
extern s32 FUN_020da80c(void *cfg);
extern u32 FUN_020da9f4(void);
extern s32 FUN_020daa48(void);
extern s32 FUN_020daa78(s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 FUN_020dd270(const void *friend_data);
extern s32 FUN_020dd83c(s32 user_data, const void *friend_data);
extern void FUN_020ddaf4(void);
extern void FUN_020ddb54(void);
extern s32 FUN_020e0558();
extern void FUN_020e056c(u32 err_type, s32 err_code);
extern u32 FUN_020e0594(void *ptr);
extern void *FUN_020e05ac();
extern void *FUN_020e05b8(s32 alloc_type, u32 size, s32 align);
extern void FUN_020e05d8();
extern void FUN_020e07e0(void);
extern s32 FUN_020e088c(void);
extern s32 FUN_020e0a0c(void);
extern void FUN_020e0a6c(const char *key, const char *val, char *buf, s32 delim);
extern void FUN_020e0a94(const char *key, const char *val, char *buf, s32 delim);
extern s32 FUN_020e1508(s32 aid);
extern s32 FUN_020e1534(void);
extern s32 FUN_020e160c(s32 conn);
extern void FUN_020e1618(u32 conn);
extern void FUN_020e1640(void);
extern s32 *FUN_020e1664(void);
extern s32 FUN_020e16cc(s32 aid);
extern void FUN_020e170c(s32 state);
extern void FUN_020e18e0(void);
extern void FUN_020e1908(void);
extern s32 FUN_020e1ea8(void);
extern void FUN_020e1ebc(u32 err_type, s32 err_code);
extern void FUN_020e21ec(void);
extern s32 FUN_020e2454(void);
extern s32 FUN_020e2470(const void *friend_data, void *out_str);
extern s32 FUN_020e2480(s32 friend_data, s32 unused_a, s32 unused_b, char *out_str);
extern s32 FUN_020e2a24(s32 idx);
extern void FUN_020e2be0(void);
extern void FUN_020e2db0(void *list, s32 dst_idx, s32 src_idx);
extern void FUN_020e34e0(void);
extern s32 FUN_020e38f0(s32 own_pid);
extern void FUN_020e3a14(u8 max_clients, s32 filter, void *cb, s32 param, s32 eval_cb, s32 eval_param);
extern s32 FUN_020e4db8(s32 idx, s32 count);
extern s32 FUN_020e4fac(u8 **out_list);
extern void FUN_020e5138(s32 mode);
extern s32 FUN_020e5564(s32 arg);
extern s32 FUN_020e5714(s32 mode, s32 pid);
extern s32 FUN_020e59d8(s32 cmd, s32 pid, s32 ip, u16 port, const void *data, s32 count);
extern void FUN_020e5cc8(u8 cmd, s32 pid, s32 ip, s32 port, s32 *args, s32 count);
extern s32 FUN_020e6b74(s32 err);
extern s32 FUN_020e6b94(s32 pid, s32 arg);
extern s32 FUN_020e6cf4(s32 a, s32 b, s32 c);
extern void FUN_020e7b3c(void);
extern void FUN_020e7c40(void);
extern void FUN_020e8374(void);
extern void FUN_020e8ae4(void);
extern void FUN_020e92f4(void);
extern void FUN_020e92f8(void);
extern void FUN_020e9610(s32 ctrl);
extern DwcMatchCtrl *FUN_020e961c(void);
extern void FUN_020e9628(s32 state);
extern s32 FUN_020e9684(void);
extern s32 FUN_020e969c(void);
extern void FUN_020e9830(s32 cmd, s32 aid, void *buf, s32 len);
extern u32 FUN_020e99a0(const void *data);
extern s32 FUN_020e99d0(s32 header_type);
extern s32 FUN_020e9be4(s32 aid);
extern s32 FUN_020e9bf8(s32 aid);
extern void FUN_020e9e58(s32 aid, const void *data, s32 size);
extern s32 FUN_020e9e80(s32 aid);
extern void FUN_020ea16c(s32 prefix_len, u32 *out_mask);
extern s32 FUN_020ea194(const void *addr);
extern s32 FUN_020ea1ec(const void *addr);
extern s32 FUN_020ea20c(s32 cmd, s32 offset, s32 size, void *buf);
extern s32 FUN_020ea5b4(const void *buf, s32 offset, s32 size, void *verify_buf);
extern void FUN_020ea628(void);
extern void FUN_020eab5c(void *out_info);

/* ---- Batch 18C function symbol bridges (120 Thumb functions) ---- */

/* DWC Base64 / Error / Memory / Inet / Common / RNG */
#define DwcBase64_Encode                FUN_020e02a8
#define DwcBase64_Decode                FUN_020e03ac
#define DwcError_GetDetailAndCategory   FUN_020e04b8
#define DwcMem_ReallocEx                FUN_020e060c
#define DwcInet_Init                    FUN_020e068c
#define DwcInet_StartConnect            FUN_020e0708
#define DwcInet_ConnectAp               FUN_020e0770
#define DwcInet_CheckApError            FUN_020e07a8
#define DwcInet_Cleanup                 FUN_020e098c
#define DwcInet_CleanupAsync            FUN_020e09c8
#define DwcInet_ProcessAndCheckFatal    FUN_020e0a28
#define DwcCommon_GetValueForKey        FUN_020e0abc
#define DwcCommon_GetRandom             FUN_020e0b68

/* DWC Main / Connection / Match Entry / GP Errors */
#define DwcMain_StartFriendUpdate       FUN_020e1140
#define DwcMain_StartMatchAnybody       FUN_020e11a4
#define DwcMain_StartMatchFriends       FUN_020e1208
#define DwcMain_CloseAllConnections     FUN_020e13cc
#define DwcMain_CloseConnectionByAid    FUN_020e143c
#define DwcMain_CreateGt2Socket         FUN_020e1548
#define DwcConn_GetByAid                FUN_020e15cc
#define DwcConn_GetSlotByProfileId      FUN_020e1670
#define DwcConn_RemoveAidFromMatch      FUN_020e1720
#define DwcMain_HandleGpError           FUN_020e1778
#define DwcMain_HandleGt2Error          FUN_020e1838

/* DWC Login & Friend Management */
#define DwcLogin_Init                   FUN_020e1d9c
#define DwcLogin_Process                FUN_020e1e08
#define DwcLogin_Shutdown               FUN_020e1eec
#define DwcLogin_HandleGpResult         FUN_020e1f3c
#define DwcLogin_StartGpConnect         FUN_020e205c
#define DwcFriend_GetStatusDataEx       FUN_020e2544
#define DwcFriend_SetOwnStatusData      FUN_020e25d0
#define DwcFriend_DeleteFriendData      FUN_020e2648
#define DwcFriend_StartUpdate           FUN_020e28e8
#define DwcFriend_HandleError           FUN_020e2940
#define DwcFriend_OnBuddyStatus         FUN_020e29d8
#define DwcFriend_FindByProfileId       FUN_020e2a58
#define DwcFriend_SetGpStatus           FUN_020e2ab8
#define DwcFriend_NotifyBuddyChanged    FUN_020e2b28
#define DwcFriend_PollGpPeriodic        FUN_020e2b84
#define DwcFriend_DeduplicateTailEntry  FUN_020e2de4
#define DwcFriend_GetGpBuddyStatus      FUN_020e2f28
#define DwcFriend_HandleGpResult        FUN_020e2f9c

/* DWC Matchmaking & Server Browser */
#define DwcMatch_CanCancel              FUN_020e3514
#define DwcMatch_StopServerAccept       FUN_020e354c
#define DwcMatch_GetServerIntKey        FUN_020e369c
#define DwcMatch_StartFriendsHost       FUN_020e3b70
#define DwcMatch_StartFriendsClient     FUN_020e3bfc
#define DwcMatch_HandleSbUpdate         FUN_020e3d04
#define DwcMatch_HandleUnrecognizedUdp  FUN_020e45a0
#define DwcMatch_ParseBuddyCommand      FUN_020e49c0
#define DwcMatch_HandleError            FUN_020e4a2c
#define DwcMatch_RemoveByProfileId      FUN_020e4d78
#define DwcMatch_RecomputeClientCount   FUN_020e4f6c
#define DwcMatch_CopyConnectedAidList   FUN_020e4fd4
#define DwcMatch_UpdateHostStatus       FUN_020e5050
#define DwcMatch_Shutdown               FUN_020e50dc
#define DwcMatch_InitSession            FUN_020e546c
#define DwcMatch_CleanupSession         FUN_020e54f8
#define DwcMatch_StartNatNeg            FUN_020e5964
#define DwcMatch_SendBuddyMessage       FUN_020e5be0
#define DwcMatch_ExtractSlashToken      FUN_020e5c5c
#define DwcMatch_StorePendingPeerList   FUN_020e6b38
#define DwcMatch_ResumeAfterCancel      FUN_020e6f24
#define DwcMatch_SendSuspendCommand     FUN_020e6fc4
#define DwcMatch_OnNatNegFailed         FUN_020e7194
#define DwcMatch_BroadcastNewClientList FUN_020e7224
#define DwcMatch_CompleteMatch          FUN_020e7960
#define DwcMatch_SendCancelAck          FUN_020e79fc
#define DwcMatch_FinishWithResult       FUN_020e7a8c
#define DwcMatch_ProcessCancelResume    FUN_020e7b60
#define DwcMatch_DisconnectPeerByPid    FUN_020e7be8
#define DwcMatch_DropExcludedPeers      FUN_020e7c68
#define DwcMatch_SendSyncCommand        FUN_020e7d48
#define DwcMatch_SendControlCommand     FUN_020e7fd0
#define DwcMatch_AllocLowestFreeAid     FUN_020e83a8
#define DwcMatch_HasFriendProfileId     FUN_020e83f0
#define DwcMatch_ValidateServerKeys     FUN_020e8444
#define DwcMatch_FindAidByProfileId     FUN_020e84e4
#define DwcMatch_GetClientAidBitmap     FUN_020e852c
#define DwcMatch_ResetEvalTimers        FUN_020e859c
#define DwcMatch_HandleGpResult         FUN_020e88a4
#define DwcMatch_HandleSbError          FUN_020e88f8
#define DwcMatch_HandleQr2Error         FUN_020e8960
#define DwcMatch_HandleNatNegError      FUN_020e8a00
#define DwcMatch_HandleCommandError     FUN_020e8a40
#define DwcMatch_HandleGt2Error         FUN_020e8a78
#define DwcMatch_RegisterQr2Keys        FUN_020e9140
#define DwcMatch_StartClientConnect     FUN_020e91c8
#define DwcMatch_CheckQr2RetryLimit     FUN_020e95c0

/* DWC Transport Send/Recv & Queue */
#define DwcTransport_FlushSendQueue     FUN_020e96ac
#define DwcTransport_EnqueueSend        FUN_020e9730
#define DwcTransport_CanSendPacket      FUN_020e97bc
#define DwcTransport_SendUnreliable     FUN_020e98e0
#define DwcTransport_ResetConnSlot      FUN_020e9b78
#define DwcTransport_SendGt2Raw         FUN_020e9c0c
#define DwcTransport_OnGt2Received      FUN_020e9c60
#define DwcTransport_OnGt2Unreliable    FUN_020e9cf8
#define DwcTransport_HandleHeaderPacket FUN_020e9d50
#define DwcTransport_HandleBodyPacket   FUN_020e9dc8

/* DWC NVRAM / Config / Net Utilities */
#define DwcNvram_UnpackUserId           FUN_020e9ebc
#define DwcNvram_WriteUserIdBlocks      FUN_020e9f4c
#define DwcNvram_WriteModifiedBlocks    FUN_020ea048
#define DwcNvram_WriteAllBlocksWithCrc  FUN_020ea0b8
#define DwcNet_HasNonZeroHostBits       FUN_020ea1ac
#define DwcNvram_ReadBlock              FUN_020ea514
#define DwcNvram_WriteBlock             FUN_020ea56c
#define DwcNvram_CommitWrite            FUN_020ea5e4
#define DwcNvram_PackUserId             FUN_020ea648
#define DwcConfig_ValidateConnectionSlot FUN_020ea918
#define DwcConfig_InitDefaultBlock      FUN_020ea9cc
#define DwcConfig_ClearApSlot           FUN_020eaa24
#define DwcNvram_ScrambleUserIdBits     FUN_020eaa40
#define DwcNvram_RotateAndSaveUserId    FUN_020eace4
#define DwcNvram_LoadUserId             FUN_020eae44
#define DwcNvram_IsUserIdEmpty          FUN_020eae84

/* ARM9 C++ Static Initializer Thunks */
#define StaticInit_FxParamTableA        FUN_020eb314
#define StaticInit_FxParamTableB        FUN_020eb448
#define StaticInit_GlobalObj0211a210    FUN_020eb4b8
#define StaticInit_StageCameraVectors   FUN_020eb514
#define StaticInit_StageCurvesAndPos    FUN_020eb748

/* ---- Internal cross-target prototypes (multi-arity kept unprototyped in C) ---- */
extern s32 FUN_020e02a8(const char *src, u32 src_len, char *dst, u32 dst_len);
extern s32 FUN_020e03ac(const char *src, u32 src_len, char *dst, u32 dst_len);
extern void FUN_020e0708(void);
extern void FUN_020e098c(void);
extern u32 FUN_020e0b68(u32 max_val);
extern s32 FUN_020e143c(s32 aid);
extern u32 FUN_020e15cc(u32 aid);
extern s32 *FUN_020e1670(s32 profile_id, s32 count);
extern u32 FUN_020e1838();
extern u32 FUN_020e1f3c();
extern u32 FUN_020e28e8(u32 unused_a, u32 unused_b, u32 update_cb, u32 update_param, u32 status_cb, u32 status_param, u32 delete_cb, u32 delete_param);
extern void FUN_020e2940(u32 err_type, s32 err_code);
extern s32 FUN_020e2a58(s32 profile_id);
extern s32 FUN_020e2ab8(s32 status, const void *status_str, const void *loc_str);
extern void FUN_020e3b70(s32 max_clients, s32 match_cb, s32 match_param, s32 new_client_cb, s32 new_client_param);
extern void FUN_020e4a2c(u32 err_type, s32 err_code);
extern s32 FUN_020e4d78(u32 profile_id, s32 count);
extern s32 FUN_020e5050(void);
extern void FUN_020e546c(s32 match_type, s32 target_clients, s32 match_cb, s32 match_param);
extern void FUN_020e54f8(void);
extern s32 FUN_020e5c5c(char *dst, const char *src, s32 token_idx);
extern s32 FUN_020e6f24(s32 cancel_reason);
extern void FUN_020e7960(void);
extern void FUN_020e7a8c(s32 cancel_mode);
extern s32 FUN_020e84e4(s32 profile_id, s32 include_host);
extern u32 FUN_020e88a4();
extern u32 FUN_020e88f8();
extern s32 FUN_020e8a00(s32 nn_err);
extern s32 FUN_020e9730(s32 conn, const void *data, s32 size);
extern void FUN_020e9c0c(s32 aid, const void *data, s32 size, s32 reliable);
extern void FUN_020e9d50(s32 aid, const void *data, s32 size);
extern void FUN_020e9dc8(s32 aid, const void *data, s32 size);
extern void FUN_020e9ebc();
extern s32 FUN_020e9f4c(void *user_id, void *work_buf);
extern s32 FUN_020ea1ac(const void *ip_addr, const void *netmask);
extern s32 FUN_020ea514(s32 offset, s32 size, void *dst_buf);
extern void FUN_020ea56c(s32 offset, s32 size, const void *src_buf);
extern s32 FUN_020ea5e4(void);
extern u8 *FUN_020ea648(void *user_id);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V6_H */
