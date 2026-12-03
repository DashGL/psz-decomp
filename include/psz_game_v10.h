/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 20C (ARM9 Thumb 0x02090000..0x020cffff, 100 funcs).
 */
#ifndef PSZ_GAME_V10_H
#define PSZ_GAME_V10_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */
enum G10BoolEnum {
    G10_BOOL_FALSE = 0,
    G10_BOOL_TRUE  = 1
};

#define G10_SELECT_BOOL(cond)           ((cond) ? 1 : 0)
#define G10_ENUM_BOOL(cond)             ((cond) ? G10_BOOL_TRUE : G10_BOOL_FALSE)
#define G10_IS_ZERO(v)                  ((v) == 0)
#define G10_NOT_ZERO(v)                 ((v) != 0)
#define G10_FLAG_CLEAR(f, mask)         ((!!((f) & (mask))) == 0)
#define G10_AS_U8(v)                    ((u8)(v))
#define G10_AS_S8(v)                    ((s8)(v))
#define G10_AS_U16(v)                   ((u16)(v))
#define G10_AS_S16(v)                   ((s16)(v))
#define G10_AS_U32(v)                   ((u32)(v))
#define G10_AS_S32(v)                   ((s32)(v))
#define G10_AS_INT(v)                   ((int)(v))
#define G10_AS_VOID_PTR(v)              ((void *)(v))
#define G10_AS_CHAR_PTR(v)              ((char *)(v))
#define G10_AS_U8_PTR(v)                ((u8 *)(v))
#define G10_AS_INT_PTR(v)               ((int *)(v))
#define G10_AS_U32_PTR(v)               ((u32 *)(v))
#define G10_AS_VOL_CHAR_PTR(v)          ((char *)(char *volatile)(v))
#define G10_FX_MUL_ROUND(a, b)          ((int)(((long long)(a) * (b) + 0x800) >> 12))
static inline int g10_fx_mul_round(int a, int b)
{
    return (int)(((long long)a * b + 0x800LL) >> 12);
}
#define G10_FN_PTR(fn)                  ((void *)(fn))
#define G10_VOL_INT(v)                  ((volatile int)(v))
#define G10_VOL_LOAD_U8(ref)            (*(volatile u8 *)&(ref))
#define G10_VOL_LOAD_U16(ref)           (*(volatile u16 *)&(ref))
#define G10_VOL_LOAD_S32(ref)           (*(volatile s32 *)&(ref))
#define G10_VOL_LOAD_PTR(ref)           (*(void *volatile *)&(ref))
#define G10_FSFILE_START(f)             (*(s32 *)((char *)&(f) + 0x24))
#define G10_FSFILE_END(f)               (*(s32 *)((char *)&(f) + 0x28))

/* =========================================================================
 * Wave 1 (1..20): GameSpy GP/GT2/DArray, PRS/FS Async Loaders, Gfx Bank & Actor
 * ========================================================================= */

/* Common CRT / assert / GameSpy allocator & DArray primitives */
#define G10_AssertFail                  FUN_02000edc
#define G10_MemCopy                     FUN_020014d4
#define G10_StrLen                      FUN_02003c70
#define G10_StrNCat                     FUN_02003dd4
#define G10_Atoi                        FUN_02005898
#define G10_GsMalloc                    FUN_020c7bcc
#define G10_GsRealloc                   FUN_020c7bdc
#define G10_GsFree                      FUN_020c7bec
#define G10_GsCurrentTimeMs             FUN_020c7788
#define G10_DArrayNew                   FUN_020c6da8
#define G10_DArrayLength                FUN_020c6e0c
#define G10_DArrayNth                   FUN_020c6e10
#define G10_DArrayAppend                FUN_020c6e28
#define G10_DArrayDeleteAt              FUN_020c6eb8
#define G10_DArrayDeleteFast            FUN_020c6eec
#define G10_DArraySearch                FUN_020c6f30

extern void FUN_02000edc(const char *expr, const char *msg, const char *file, int line);
extern void FUN_020014d4(void *dst, const void *src, int len);
extern int FUN_02003c70(const char *str);
extern char *FUN_02003dd4(char *dst, const char *src, u32 n);
extern int FUN_02005898(const char *str);
extern void *FUN_020c7bcc(u32 size);
extern char *FUN_020c7bdc(char *ptr, int size);
extern void FUN_020c7bec(void *ptr);
extern int FUN_020c7788(int unused);
extern void *FUN_020c6da8(int elem_size, int init_cap, void *free_fn);
extern int FUN_020c6e0c(void *darray);
extern void *FUN_020c6e10(void *darray, int index);
extern void FUN_020c6e28(void *darray, const void *elem);
extern void FUN_020c6eb8(void *darray, int index);
extern void FUN_020c6eec(void *darray, int index);
extern int FUN_020c6f30(void *darray, const void *key, void *cmp_fn, int start_idx, int sorted);

#define G10_DARRAY_NTH_AS(T, arr, idx)  ((T *)FUN_020c6e10((arr), (idx)))
#define G10_DARRAY_NEW_TYPED(es, cap, fn) FUN_020c6da8((int)(es), (int)(cap), (void *)(fn))

/* GameSpy GP operation, callback, and peer structs (FUN_020ce860, FUN_020cefe0,
 * FUN_020cf404, FUN_020cba44, FUN_020cf268, FUN_020cf644) */
#define G10_GP_OP_LOGIN                 0
#define G10_GP_OP_NEWUSER               1
#define G10_GP_OP_GETINFO               2
#define G10_GP_OP_NEWPROFILE            4
#define G10_GP_OP_DELPROFILE            5
#define G10_GP_OP_REGISTERCDKEY         6

#define G10_GP_RESULT_OK                0
#define G10_GP_RESULT_MEM_ERROR         1
#define G10_GP_RESULT_PARAM_ERROR       3
#define G10_GP_RESULT_NET_ERROR         4
#define G10_GP_PEER_TYPE_THRESHOLD      100
#define G10_GP_PEER_TIMEOUT_MS          10000
#define G10_GP_RECV_CHUNK_SIZE          0x800
#define G10_GP_PEER_STATE_ACTIVE        0x68
#define G10_GP_ID_PREFIX_LEN            5
#define G10_GP_ID_BUF_SIZE              0x10

typedef struct G10GpCallbackPair {
    int callback_fn;          /* +0x00 */
    int user_data;            /* +0x04 */
} G10GpCallbackPair;

typedef struct G10GpOp {
    int op_type;              /* +0x00 */
    int state_04;             /* +0x04 */
    int op_id;                /* +0x08 */
    G10GpCallbackPair cb;     /* +0x0c */
    int reserved_14;          /* +0x14 */
    int handle;               /* +0x18 */
    int result;               /* +0x1c */
    struct G10GpOp *next;     /* +0x20 */
} G10GpOp;

typedef struct G10GpPeerMsg {
    int buf_ptr;              /* +0x00 */
    u8 pad_04[0x0c];          /* +0x04..+0x0f */
    int msg_type;             /* +0x10 */
    int body_offset;          /* +0x14 */
} G10GpPeerMsg;

typedef struct G10GpNetBuf {
    char *data;               /* +0x00 */
    int cap;                  /* +0x04 */
    int len;                  /* +0x08 */
    int pos;                  /* +0x0c */
} G10GpNetBuf;

typedef struct G10GpPeerOp {
    int reserved_00;          /* +0x00 */
    int user_data;            /* +0x04 */
    int callback_fn;          /* +0x08 */
    struct G10GpPeerOp *next; /* +0x0c */
    int op_type;              /* +0x10 */
} G10GpPeerOp;

typedef struct G10GpPeerNode {
    int state;                /* +0x00 */
    int flags;                /* +0x04 */
    int peer_ip;              /* +0x08 */
    u16 peer_port;            /* +0x0c */
    u16 pad_0e;               /* +0x0e */
    int profile_id;           /* +0x10 */
    int timeout_ms;           /* +0x14 */
    int reserved_18;          /* +0x18 */
    char *recv_buf;           /* +0x1c */
    int recv_cap;             /* +0x20 */
    int recv_len;             /* +0x24 */
    int recv_pos;             /* +0x28 */
    G10GpNetBuf send_buf;     /* +0x2c..+0x3b */
    void *msg_queue;          /* +0x3c */
    u32 reserved_40;          /* +0x40 */
    G10GpPeerOp *peer_ops;    /* +0x44 */
    u32 reserved_48;          /* +0x48 */
    struct G10GpPeerNode *next; /* +0x4c */
} G10GpPeerNode;

typedef void (*G10GpNotifyFn)(void *conn, void *payload, void *user_data);

typedef struct G10GpCbNode {
    G10GpNotifyFn notify;     /* +0x00 */
    void *user_data;          /* +0x04 */
    char *payload;            /* +0x08 */
    int type;                 /* +0x0c */
    int op_handle;            /* +0x10 */
    struct G10GpCbNode *next; /* +0x14 */
} G10GpCbNode;

typedef struct G10GpConnInner {
    u8 pad_00[0x100];         /* +0x000..+0x0ff */
    int info_caching;         /* +0x100 */
    int reserved_104;         /* +0x104 */
    int simulation;           /* +0x108 */
    int use_uniquenick;       /* +0x10c */
    char nick[0x1f];          /* +0x110..+0x12e */
    char uniquenick[0x15];    /* +0x12f..+0x143 */
    char email[0x33];         /* +0x144..+0x176 */
    char password[0x21];      /* +0x177..+0x197 */
    int sess_key;             /* +0x198 */
    int user_id;              /* +0x19c */
    int profile_id;           /* +0x1a0 */
    int partner_id;           /* +0x1a4 */
    u8 pad_1a8[0x48];         /* +0x1a8..+0x1ef */
    int cm_sock;              /* +0x1f0 */
    int connect_state;        /* +0x1f4 */
    G10GpNetBuf recv_buf;     /* +0x1f8..+0x207 */
    char *sock_buf_b;         /* +0x208 */
    int sock_buf_b_len;       /* +0x20c */
    G10GpNetBuf send_buf;     /* +0x210..+0x21f */
    char peer_cookie[0x10];   /* +0x220..+0x22f */
    u16 peer_listen_port;     /* +0x230 */
    u16 pad_232;              /* +0x232 */
    int proto_version;        /* +0x234 */
    int reserved_238;         /* +0x238 */
    int last_status_code;     /* +0x23c */
    u8 pad_240[0x174];        /* +0x240..+0x3b3 */
    void *kv_darray;          /* +0x3b4 */
    char last_status_str[0x100]; /* +0x3b8..+0x4b7 */
    char last_loc_str[0x100]; /* +0x4b8..+0x5b7 */
    u32 last_error_code;      /* +0x5b8 */
    int disconnect_flag;      /* +0x5bc */
    int reserved_5c0;         /* +0x5c0 */
    G10GpOp *op_list;         /* +0x5c4 */
    u8 pad_5c8[0x08];         /* +0x5c8..+0x5cf */
    int buddy_count;          /* +0x5d0 */
    G10GpPeerNode *peer_head; /* +0x5d4 */
    G10GpCbNode *cb_head;     /* +0x5d8 */
    G10GpCbNode *cb_tail;     /* +0x5dc */
    G10GpNetBuf peer_buf_a;   /* +0x5e0..+0x5ef */
    G10GpNetBuf peer_buf_b;   /* +0x5f0..+0x5ff */
    u8 pad_600[0x08];         /* +0x600..+0x607 */
    int product_id;           /* +0x608 */
    int namespace_id;         /* +0x60c */
    char last_challenge[0x20];/* +0x610..+0x62f */
    u32 last_activity_tick;   /* +0x630 */
} G10GpConnInner;

typedef struct G10GpConn {
    G10GpConnInner *inner;    /* +0x00 */
} G10GpConn;

#define G10_GpAssertExprUnknownOp       DAT_020fde48
#define G10_GpAssertMsgOp               DAT_020fde00
#define G10_GpAssertFileOp              DAT_020fddd8
#define G10_GpAssertExprPeerNotFound    DAT_020fdf30
#define G10_GpAssertMsgPeer             DAT_020fdf34
#define G10_GpAssertFilePeer            DAT_020fde6c
#define G10_GpErrOutOfMemRecv           DAT_020fdf1c
#define G10_GpTagType                   DAT_020fdf78
#define G10_GpTagLen                    DAT_020fdf7c
#define G10_GpTagMsg                    DAT_020fdf84
#define G10_GpPrefixIdResp              DAT_020fdfc8
#define G10_GpErrBadIdResp              DAT_020fdfd0
#define G10_GpKeyIdValue                DAT_020fe000
#define G10_GpErrOutOfMemId             DAT_020fe00c

extern const char DAT_020fde48[];
extern const char DAT_020fde00[];
extern const char DAT_020fddd8[];
extern const char DAT_020fdf30[];
extern const char DAT_020fdf34[];
extern const char DAT_020fde6c[];
extern const char DAT_020fdf1c[];
extern const char DAT_020fdf78[];
extern const char DAT_020fdf7c[];
extern const char DAT_020fdf84[];
extern const char DAT_020fdfc8[];
extern const char DAT_020fdfd0[];
extern const char DAT_020fe000[];
extern const char DAT_020fe00c[];

#define G10_GpHandleOp0                 FUN_020cc474
#define G10_GpHandleOp1                 FUN_020cf644
#define G10_GpHandleOp5                 FUN_020cf7d8
#define G10_GpHandleOp2                 FUN_020ccf44
#define G10_GpHandleOp4                 FUN_020d170c
#define G10_GpHandleOp6                 FUN_020d17a4
#define G10_GpNotifyPeerMsg             FUN_020ca8dc
#define G10_GpFreePeerNode              FUN_020cefb0
#define G10_GpFindPeerByAddr            FUN_020cf0f8
#define G10_GpAllocPeerNode             FUN_020cf138
#define G10_GpSetErrorString            FUN_020d1b74
#define G10_GpReportError               FUN_020cb778
#define G10_GpInvokeCallbackNode        FUN_020cb890
#define G10_GpBufAppendStr              FUN_020cb184
#define G10_GpBufAppendInt              FUN_020cb1a0
#define G10_GpBufAppendBytes            FUN_020cb0cc
#define G10_GpBufAppendChar             FUN_020cb068
#define G10_GpCheckErrorResponse        FUN_020d1888
#define G10_GpSetErrorCode              FUN_020d1b58
#define G10_GpParseKeyValue             FUN_020d191c
#define G10_GpEnqueueCallback           FUN_020cb81c
#define G10_GpFinishOperation           FUN_020ce7d0

#define GpOp_DispatchResponse           FUN_020ce860
#define GpPeer_UnlinkAndFlush           FUN_020cefe0
#define GpPeer_AppendRecvData           FUN_020cf404
#define GpCallback_FlushQueue           FUN_020cba44
#define GpPeer_QueueMessage             FUN_020cf268
#define GpOp_HandleIdResponse           FUN_020cf644

extern int FUN_020cc474(void *conn, G10GpOp *op, const char *response);
extern int FUN_020cf644(void *conn, G10GpOp *op, const char *response);
extern int FUN_020cf7d8(void *conn, G10GpOp *op, const char *response);
extern int FUN_020ccf44(void *conn, G10GpOp *op, const char *response);
extern int FUN_020d170c(void *conn, G10GpOp *op, const char *response);
extern int FUN_020d17a4(void *conn, G10GpOp *op, const char *response);
extern int FUN_020ca8dc(void *conn, int profile_id, int msg_type, int body_ptr);
extern void FUN_020cefb0(G10GpConn *conn, G10GpPeerNode *node);
extern G10GpPeerNode *FUN_020cf0f8(int conn_handle, int ip, int port);
extern G10GpPeerNode *FUN_020cf138(void *conn, int profile_id, int flag);
extern void FUN_020d1b74(void *conn, const char *msg);
extern void FUN_020cb778(void *conn, int code, int fatal);
extern void FUN_020cb890(G10GpConn *conn, G10GpCbNode *node);
extern int FUN_020cba44(G10GpConn *conn, int target_op);
extern int FUN_020cb184(void *conn, void *buf, const char *str);
extern int FUN_020cb1a0(void *conn, void *buf, int val);
extern int FUN_020cb0cc(void *conn, void *buf, const char *data, int len);
extern int FUN_020cb068(void *conn, void *buf, int byte_val);
extern int FUN_020cf268(void *conn, G10GpPeerNode *peer, int msg_type, const char *body);
extern int FUN_020d1888(void *conn, const char *response, int fatal);
extern void FUN_020d1b58(void *conn, int code, const char *msg);
extern int FUN_020d191c(const char *src, const char *key, char *out_buf, int buf_size);
extern int FUN_020cb81c(void *conn, G10GpCallbackPair cb, void *arg, G10GpOp *op, int priority);
extern void FUN_020ce7d0(void *conn, G10GpOp *op);

/* PRS LZ77 Decompressor (FUN_020c51dc) */
#define G10_PRS_LONG_OFFSET_BASE        0x2000
#define G10_PRS_SHORT_OFFSET_BASE       0x100
#define G10_PRS_LONG_LEN_MASK           7
#define G10_PRS_EXT_LEN_BIAS            10

typedef struct G10PrsCtx {
    int ctrl_left;            /* +0x00 */
    u32 ctrl_byte;            /* +0x04 */
    u8 *src;                  /* +0x08 */
    u8 *staging_trigger;      /* +0x0c */
    u8 *staging_buf;          /* +0x10 */
} G10PrsCtx;

#define G10_PrsReadByte                 FUN_020c5278
#define G10_PrsReadBit                  FUN_020c5294
#define Prs_Decompress                  FUN_020c51dc

extern u32 FUN_020c5278(G10PrsCtx *ctx);
extern int FUN_020c5294(G10PrsCtx *ctx);

/* Compressed FS Sync & Async File Loaders (FUN_020ba2d4, FUN_020ba0c8, FUN_020ba174) */
#define G10_COMP_HDR_SIZE               0x10u
#define G10_ASYNC_TASK_SIZE             0x8c

typedef struct G10CompHeader {
    int magic;                /* +0x00 */
    int flags;                /* +0x04 */
    int unpacked_size;        /* +0x08 */
    int extra_param;          /* +0x0c */
} G10CompHeader;

#define G10_AsyncQueueSingleton         DAT_0211b280
#define G10_CompHeaderIsValid           FUN_020c5138
#define G10_DecompCtxInit               FUN_020c5158
#define G10_DecompRun                   FUN_020c5168
#define G10_AllocAlignedHeap            FUN_020ba8bc
#define G10_AllocAsyncTask              FUN_020ba918
#define G10_AsyncTaskStartRaw           FUN_020ba518
#define G10_AsyncTaskStartComp          FUN_020ba5c0

#define FsFile_LoadSyncOrDecompress     FUN_020ba2d4
#define FsFile_StartAsyncLoadToBuf      FUN_020ba0c8
#define FsFile_StartAsyncLoadAlloc      FUN_020ba174

extern int DAT_0211b280;
extern int FUN_020c5138(const void *hdr);
extern void FUN_020c5158(void *ctx);
extern int FUN_020c5168(void *ctx, char *dst, char *src, int unpacked_size, int extra);
extern void *FUN_020ba8bc(int size, int align_or_heap);
extern void *FUN_020ba918(int size);
extern void FUN_020ba518(void *task, FSFile *file, void *dst, int len, int cb, int cb_arg, int queue);
extern void FUN_020ba5c0(void *task, FSFile *file, void *dst, int comp_len, int unpacked_size, int extra, int cb, int cb_arg, int queue);
extern int FUN_020ba2d4(const char *path, char *dst_buf);

/* Field Target Nearest Search (FUN_020b7c7c, C++ virtual interface) */
#define G10_TARGET_FLAG_INACTIVE        2u

#define G10_TargetListMgr               DAT_0210e24c
#define G10_ObjectPoolMgr               DAT_02108cf4
#define G10_TargetListGetFirst          FUN_02051bd4
#define G10_TargetListGetCount          FUN_02051c10
#define G10_ObjectPoolGetSlot           FUN_020352a4
#define G10_ObjectSlotDeref             FUN_020352c0
#define G10_Vec3Sub                     FUN_02036348
#define G10_Vec3Length                  FUN_02037390

#define FieldObj_FindNearestTarget      FUN_020b7c7c

extern void *DAT_0210e24c;
extern void *DAT_02108cf4;
extern int FUN_02051bd4(void *mgr, int kind);
extern int FUN_02051c10(void *mgr);
extern void *FUN_020352a4(void *pool, int obj_id);
extern void *FUN_020352c0(void *slot);
extern void FUN_02036348(void *out_diff, const void *a, const void *b);
extern void FUN_02037390(volatile int *out_len, const void *vec);
extern int FUN_020b7c7c(int exclude_id, const void *origin, const int *max_dist);

/* GT2 / NAT Transport Layer (FUN_020c8174, FUN_020c8250, FUN_020c8318) */
#define G10_GT2_COOKIE_LEN              0x10
#define G10_GT2_DEFAULT_OUT_BUF         0x5dc
#define G10_GT2_DEFAULT_IN_BUF          0x5b4
#define G10_GT2_PENDING_ELEM_SIZE       0x0c
#define G10_GT2_PEER_ELEM_SIZE          0x3c
#define G10_GT2_ERR_OK                  0
#define G10_GT2_ERR_OUT_OF_MEM          1
#define G10_GT2_ERR_SOCKET_FAIL         3

typedef struct G10Gt2Cookie {
    u8 bytes[16];             /* +0x00..+0x0f */
} G10Gt2Cookie;

typedef struct G10Gt2QueryKey {
    int pad_00[4];            /* +0x00..+0x0f */
    G10Gt2Cookie cookie;      /* +0x10..+0x1f */
    int tail[7];              /* +0x20..+0x3b */
} G10Gt2QueryKey;

typedef void (*G10Gt2PeerRecvFn)(int ip, int port, const char *data, int len, int reliable, int user_data);
typedef void (*G10Gt2ConnectAttemptFn)(int ip, u16 port, int latency, const char *msg, int len, int user_data);
typedef void (*G10Gt2ConnectedFn)(int ip, u16 port, int mapped_result, int failed, int user_data);

typedef struct G10Gt2PeerItem {
    int pad_00[8];            /* +0x00..+0x1f */
    void *conn_refs;          /* +0x20 */
    int reserved_24;          /* +0x24 */
    G10Gt2PeerRecvFn recv_cb; /* +0x28 */
    G10Gt2ConnectedFn connected_cb; /* +0x2c */
    int reserved_30;          /* +0x30 */
    int reserved_34;          /* +0x34 */
    int user_data;            /* +0x38 */
} G10Gt2PeerItem;

typedef struct G10Gt2PendingConn {
    int remote_ip;            /* +0x00 */
    s16 remote_port;          /* +0x04 */
    s16 pad_06;               /* +0x06 */
    int conn_handle;          /* +0x08 */
    G10Gt2Cookie cookie;      /* +0x0c..+0x1b */
    int tail[11];             /* +0x1c..+0x47 */
} G10Gt2PendingConn;

typedef struct G10Gt2NatMgr {
    int socket_handle;        /* +0x00 */
    void *pending_conns;      /* +0x04 */
    void *peer_list;          /* +0x08 */
    int initialized;          /* +0x0c */
    G10Gt2ConnectedFn on_connected; /* +0x10 */
    int on_closed;            /* +0x14 */
    int on_ping;              /* +0x18 */
    G10Gt2PeerRecvFn on_recv; /* +0x1c */
    G10Gt2ConnectAttemptFn on_connect_attempt; /* +0x20 */
    int on_unrecognized;      /* +0x24 */
    int on_socket_error;      /* +0x28 */
    int user_data;            /* +0x2c */
    int flags_30;             /* +0x30 */
    int local_ip;             /* +0x34 */
    s16 local_port;           /* +0x38 */
} G10Gt2NatMgr;

#define G10_COPY_GT2_COOKIE(dst_ptr, src_ptr) do { \
    const G10Gt2Cookie *_s = (const G10Gt2Cookie *)(volatile u32)(src_ptr); \
    G10Gt2Cookie *_d = (G10Gt2Cookie *)(volatile u32)(dst_ptr); \
    *_d = *_s; \
} while (0)

#define G10_COPY_GT2_COOKIE_DS(dst_ptr, src_ptr) do { \
    G10Gt2Cookie *_d = (G10Gt2Cookie *)(volatile u32)(dst_ptr); \
    const G10Gt2Cookie *_s = (const G10Gt2Cookie *)(volatile u32)(src_ptr); \
    *_d = *_s; \
} while (0)

#define G10_Gt2GetMgr                   FUN_020c7e54
#define G10_Gt2PeerFreeCb               FUN_020c7e5c
#define G10_Gt2CookieCmpKey             FUN_020c7e68
#define G10_Gt2CookieCmpQuery           FUN_020c7e74
#define G10_Gt2SocketErrorCb            FUN_020c7eb0
#define G10_Gt2ConnClosedCb             FUN_020c7ef4
#define G10_Gt2ConnConnectedCb          FUN_020c7fb0
#define G10_Gt2ConnPingCb               FUN_020c8100
#define G10_Gt2UnrecognizedCb           FUN_020c8220
#define G10_Gt2CreateSocket             FUN_020d34b0
#define G10_Gt2Listen                   FUN_020d34f4
#define G10_Gt2Accept                   FUN_020d34fc
#define G10_Gt2Reject                   FUN_020d3504
#define G10_Gt2GetRemoteIp              FUN_020d3730
#define G10_Gt2GetRemotePort            FUN_020d3734
#define G10_Gt2GetLocalIp               FUN_020d3738
#define G10_Gt2GetLocalPort             FUN_020d373c
#define G10_Gt2SetUnrecognizedCb        FUN_020d3750
#define G10_Gt2AddressToString          FUN_020d514c

#define Gt2Nat_OnRecvPacket             FUN_020c8174
#define Gt2Nat_OnConnectAttempt         FUN_020c8250
#define Gt2Nat_Startup                  FUN_020c8318

extern G10Gt2NatMgr *FUN_020c7e54(void);
extern void FUN_020c7e5c(void);
extern void FUN_020c7e68(void);
extern void FUN_020c7e74(void);
extern void FUN_020c7eb0(void);
extern void FUN_020c7ef4(void);
extern void FUN_020c7fb0(void *conn, int result);
extern void FUN_020c8100(void);
extern void FUN_020c8174(int conn, const char *data, int len, int reliable);
extern void FUN_020c8220(void);
extern void FUN_020c8250(int socket, int conn, int ip, u16 port, int latency, const char *msg, int len);
extern int FUN_020d34b0(void *out_socket, const void *local_addr, int in_buf, int out_buf, void *err_cb);
extern void FUN_020d34f4(int socket, void *connect_cb);
extern void FUN_020d34fc(int conn, void *callbacks);
extern void FUN_020d3504(int conn, int msg, int len);
extern int FUN_020d3730(int conn);
extern u16 FUN_020d3734(int conn);
extern int FUN_020d3738(int socket);
extern int FUN_020d373c(int socket);
extern void FUN_020d3750(int socket, void *unrec_cb);
extern void FUN_020d514c(int ip, u16 port, void *out_str);

/* Save / Backup Card Transfer Completion (FUN_020c4dd8) */
#define G10_SAVE_MODE_WRITE             1
#define G10_SAVE_ERR_VERIFY_MISMATCH    0x66

typedef struct G10SaveTask {
    void *vtable;             /* +0x00 */
    int init_param;           /* +0x04 */
    int op_mode;              /* +0x08 */
    int reserved_0c;          /* +0x0c */
    int lock_id;              /* +0x10 */
    int backup_type;          /* +0x14 */
    int reserved_18;          /* +0x18 */
    void (*on_read_fail)(int);/* +0x1c */
    int active_slot;          /* +0x20 */
    int last_result;          /* +0x24 */
    u8 retry_limit;           /* +0x28 */
    u8 pad_29[3];             /* +0x29..+0x2b */
    int card_ready;           /* +0x2c */
    int formatted_flag;       /* +0x30 */
    void *slot_table;         /* +0x34 */
    int reserved_38;          /* +0x38 */
    int expected_crc;         /* +0x3c */
    int reserved_40;          /* +0x40 */
    int *result_out_ptr;      /* +0x44 */
    u32 max_save_bytes;       /* +0x48 */
    u8 crc_table[0x400];      /* +0x4c..+0x44b */
    int write_buf;            /* +0x44c */
    int write_len;            /* +0x450 */
    int read_buf;             /* +0x454 */
    int read_len;             /* +0x458 */
    int reserved_45c;         /* +0x45c */
} G10SaveTask;

#pragma thumb off
extern int FUN_02055bb8(void);
extern void FUN_02055c50(u16 lock_id);
#pragma thumb reset

#define G10_CardGetResultCode           FUN_02055bb8
#define G10_CardUnlockBackup            FUN_02055c50
#define G10_SaveCryptBuffer             FUN_020c4f70
#define G10_SaveComputeCrc              FUN_020c4f10
#define G10_SaveValidateRead            FUN_020c4d84
#define G10_SaveReleaseBuffers          FUN_020c4f98

#define SaveTask_FinishCallback         FUN_020c4dd8

extern void FUN_020c4f70(G10SaveTask *task, int dst, int src, int len);
extern int FUN_020c4f10(G10SaveTask *task, int buf, int len);
extern int FUN_020c4d84(G10SaveTask *task, int slot, int crc);
extern void FUN_020c4f98(G10SaveTask *task);

/* Graphics Bank Resource Loaders (FUN_020c22a4, FUN_020c2544) */
#define G10_GFX_PATH_MAX_LEN            127

typedef struct G10GfxTriple {
    u32 a;                    /* +0x00 */
    u32 b;                    /* +0x04 */
    u32 c;                    /* +0x08 */
} G10GfxTriple;

typedef struct G10GfxBankGeom {
    u32 first;                /* +0x00 */
    u32 second;               /* +0x04 */
    G10GfxTriple tail;        /* +0x08..+0x13 */
} G10GfxBankGeom;             /* 20 bytes */

typedef struct G10GfxPayloadHdr {
    u32 reserved_00;          /* +0x00 */
    u32 reserved_04;          /* +0x04 */
    u32 align_val;            /* +0x08 */
    u32 reserved_0c;          /* +0x0c */
    u32 data_size;            /* +0x10 */
    void *data_ptr;           /* +0x14 */
} G10GfxPayloadHdr;

typedef struct G10GfxResource {
    char *pal_buf;            /* +0x00 */
    void *staging_buf;        /* +0x04 */
    u32 reserved_08;          /* +0x08 */
    G10GfxPayloadHdr *meta;   /* +0x0c */
    G10GfxPayloadHdr *tiles;  /* +0x10 */
    void *pal_proxy;          /* +0x14 */
    u8 tile_proxy[0x24];      /* +0x18..+0x3b */
    G10GfxBankGeom geom;      /* +0x3c..+0x4f */
} G10GfxResource;

typedef struct G10GfxUploadJob {
    G10GfxResource *res;      /* +0x00 */
    u32 bank_idx;             /* +0x04 */
    u32 reserved_08;          /* +0x08 */
    u32 *vram_node;           /* +0x0c */
    u32 uploaded;             /* +0x10 */
    u32 reserved_14;          /* +0x14 */
    u32 pending;              /* +0x18 */
} G10GfxUploadJob;

typedef struct G10GfxBankTable {
    u32 header;               /* +0x00 */
    G10GfxPayloadHdr *metas[3]; /* +0x04..+0x0f */
    G10GfxBankGeom geoms[1];  /* +0x10.. */
} G10GfxBankTable;

#define G10_GfxBankTablePtr             DAT_0211c860
#define G10_GfxPathScratch              DAT_0211c864
#define G10_GfxExtPalette               DAT_020fca98
#define G10_GfxExtTiles                 DAT_020fcaa0

#define G10_GfxUnpackPalette            FUN_020128d8
#define G10_GfxUnpackTiles              FUN_020129d8
#define G10_GfxInitTileProxy            FUN_02013438
#define G10_GfxInitBankGeom             FUN_0201347c
#define G10_GfxLoadToVram               FUN_020134d0
#define G10_GfxLoadAuxFile              FUN_020c2270
#define G10_GfxLoadOtherAsset           FUN_020c235c
#define G10_GfxGetVramPool              FUN_020c3aec
#define G10_GfxAllocVramSpan            FUN_020c3b4c

#define GfxRes_LoadPairedToBank         FUN_020c22a4
#define GfxRes_UploadBankAsset          FUN_020c2544

extern char *DAT_0211c860;
extern char DAT_0211c864[];
extern const char DAT_020fca98[];
extern const char DAT_020fcaa0[];
extern int FUN_020128d8(void *src, void **out_pal);
extern int FUN_020129d8(void *src, void **out_tiles);
extern void FUN_02013438(void *proxy);
extern void FUN_0201347c(void *geom);
extern void FUN_020134d0(void *tiles, u32 vram_addr, int bank, void *proxy);
extern void *FUN_020c2270(void *self, void **out_tiles, const char *path);
extern void FUN_020c235c(void *self, void *res, int bank, const char *other_path);
extern void *FUN_020c3aec(void);
extern void *FUN_020c3b4c(void *pool, int bank, u32 size, u32 align);

#define G10_BANK_META_AT(tbl, idx)      (*(G10GfxPayloadHdr **)((tbl) + 4 + (idx) * 4))
#define G10_BANK_GEOM_BASE(gp)          (*(gp) + 0x10)
#define G10_COPY_BANK_GEOM(res_ptr, src_var, base_ptr, off_bytes) do { \
    G10GfxBankGeom *_dst = &(res_ptr)->geom; \
    (res_ptr)->geom.first = *(u32 *)((base_ptr) + (off_bytes)); \
    _dst->second = *(u32 *)((src_var) + 4); \
    _dst->tail = *(G10GfxTriple *)((src_var) + 8); \
} while (0)

/* Wi-Fi Party Peer Slot Sync (FUN_020bda44) */
#define G10_WIFI_MAX_PEERS              4
#define G10_WIFI_SEND_OBJ_SIZE          0x24
#define G10_WIFI_SEND_BUF_CAP           0x3fc
#define G10_WIFI_RECV_BUF_SIZE          0x5b4

typedef struct G10WifiPartyState {
    u8 pad_00[0x0c];          /* +0x000..+0x00b */
    s8 peer_active[4];        /* +0x00c..+0x00f */
    u8 pad_10[0x10];          /* +0x010..+0x01f */
    void *send_queues[4];     /* +0x020..+0x02f */
    int queue_alloc_arg;      /* +0x030 */
    int reserved_34;          /* +0x034 */
    void *recv_bufs[4];       /* +0x038..+0x047 */
    u8 pad_48[0xed1];         /* +0x048..+0xf18 */
    s8 local_slot;            /* +0xf19 */
    s8 leader_slot;           /* +0xf1a */
    u8 pad_f1b[5];            /* +0xf1b..+0xf1f */
    int peer_timers[4];       /* +0xf20..+0xf2f */
} G10WifiPartyState;

#define G10_DwcGetMyAid                 FUN_020e14b4
#define G10_DwcIsPeerConnected          FUN_020e1508
#define G10_WifiQueueInit               FUN_020ba948
#define G10_WifiAllocRecvBuf            FUN_020ba8a0
#define G10_DwcSetRecvBuffer            FUN_020e993c
#define G10_WifiPartyCleanupSlot        FUN_020bd1b0
#define G10_WifiSyncBarrier             FUN_020c5b1c

#define WifiParty_SyncPeerSlots         FUN_020bda44

extern int FUN_020e14b4(void);
extern int FUN_020e1508(int aid);
extern void *FUN_020ba948(void *queue, int arg, int cap);
extern void *FUN_020ba8a0(int size);
extern void FUN_020e993c(int aid, void *buf, int size);
extern void FUN_020bd1b0(void *state, int slot);
extern void FUN_020c5b1c(int arg);

/* GameSpy HashTable Constructor (FUN_020c70b8) */
typedef struct G10HashTable {
    void **buckets;           /* +0x00 */
    int num_buckets;          /* +0x04 */
    int free_fn;              /* +0x08 */
    int hash_fn;              /* +0x0c */
    int cmp_fn;               /* +0x10 */
} G10HashTable;

#define G10_HtAssertHashFn              DAT_020fcc1c
#define G10_HtAssertMsg                 DAT_020fcc24
#define G10_HtAssertFile                DAT_020fcbb4
#define G10_HtAssertCmpFn               DAT_020fcc30
#define G10_HtAssertElemSize            DAT_020fcc38
#define G10_HtAssertNumBuckets          DAT_020fcc44
#define G10_HtAssertAllocTable          DAT_020fcc50
#define G10_HtAssertAllocBuckets        DAT_020fcc58

#define HashTable_Create                FUN_020c70b8

extern const char DAT_020fcc1c[];
extern const char DAT_020fcc24[];
extern const char DAT_020fcbb4[];
extern const char DAT_020fcc30[];
extern const char DAT_020fcc38[];
extern const char DAT_020fcc44[];
extern const char DAT_020fcc50[];
extern const char DAT_020fcc58[];

/* Actor Multi-Phase Action Timer (FUN_020b9908) */
#define G10_ACTION_PHASE_MIN_STEP       5
#define G10_ACTION_PHASE_MAX_STEP       7
#define G10_ACTION_PHASE_ACTIVE         8
#define G10_ACTION_COOLDOWN_FRAMES      15

typedef struct G10ActionActor {
    u32 reserved_00;          /* +0x00 */
    int active_state;         /* +0x04 */
} G10ActionActor;

typedef struct G10ActionContext {
    u32 reserved_00;          /* +0x00 */
    u32 reserved_04;          /* +0x04 */
    G10ActionActor *actor;    /* +0x08 */
    int target_id;            /* +0x0c */
    u8 pad_10[0x20];          /* +0x10..+0x2f */
    int cooldown_flag;        /* +0x30 */
} G10ActionContext;

typedef struct G10ActionPhaseCtrl {
    u32 reserved_00;          /* +0x00 */
    s16 phase;                /* +0x04 */
    s16 cooldown_timer;       /* +0x06 */
    int phase_timer;          /* +0x08 */
    G10ActionContext *ctx;    /* +0x0c */
} G10ActionPhaseCtrl;

#define G10_ActionSetPhase              FUN_02098a08
#define G10_ActionEndEffect             FUN_02098aa4
#define G10_ActionResetActor            FUN_0209882c
#define G10_ActionTickActor             FUN_02098bc8
#define G10_ActionGetPhaseDuration      FUN_020b9810
#define G10_ActorIsFinished             FUN_0203b3e4
#define G10_ActorFindById               FUN_020b7c20

#define ActorAction_UpdatePhase         FUN_020b9908

extern void FUN_02098a08(void *actor, int target_id, int phase);
extern void FUN_02098aa4(void *actor, int target_id, int arg);
extern void FUN_0209882c(void *actor);
extern void FUN_02098bc8(void *actor);
extern int FUN_020b9810(int phase);
extern int FUN_0203b3e4(void *target);
extern void *FUN_020b7c20(int target_id);

/* =========================================================================
 * Wave 2 (21..40): Audio, ZPR Loader, GP Net/Sockets, Friends, Collision & VFX
 * ========================================================================= */

/* Audio Stream Slot Playback (FUN_020c1d7c) */
#define G10_AUDIO_SLOT_COUNT            3
#define G10_AUDIO_STATE_PLAYING         3
#define G10_AUDIO_MAX_VOL_PARAM         255

typedef struct G10AudioSlot {
    int sound_id;             /* +0x00 */
    int state;                /* +0x04 */
    void *handle;             /* +0x08 */
} G10AudioSlot;

typedef struct G10AudioMgr {
    u8 pad_00[0xc4];          /* +0x00..+0xc3 */
    G10AudioSlot slots[3];    /* +0xc4..+0xe7 */
    u8 pad_e8[0x24];          /* +0xe8..+0x10b */
    int muted;                /* +0x10c */
} G10AudioMgr;

#define G10_AudioMgrPtr                 DAT_0211c85c
#define G10_AudioSelectHeap             FUN_020c1f10
#define G10_AudioScaleGain              FUN_020c1e44
#define G10_AudioStartHandle            FUN_0200fef0
#define G10_AudioSetGain                FUN_0200d7d8
#define G10_AudioSetParam               FUN_0200d86c

#define AudioMgr_PlayStreamSlot         FUN_020c1d7c

extern G10AudioMgr *DAT_0211c85c;
extern void FUN_020c1f10(int heap);
extern int FUN_020c1e44(int gain);
extern int FUN_0200fef0(void **handle, int archive, int sound_id);
extern void FUN_0200d7d8(void **handle, int gain);
extern void FUN_0200d86c(void **handle, int vol, u32 param);

/* Alloc + Sync ZPR/Raw File Loader (FUN_020ba374) */
#define FsFile_AllocAndLoadSync         FUN_020ba374

/* GameSpy GP Socket Buffer Send/Recv (FUN_020cb474, FUN_020cb574, FUN_020cb330) */
#define G10_GP_SEND_HEADER_OVERHEAD     0x17
#define G10_GP_SEND_ERR_WOULDBLOCK      8
#define G10_GP_CONN_STATE_OPEN          3
#define G10_GP_RECV_MAX_BURST           0x20000
#define G10_SOCK_EWOULDBLOCK_A          (-6)
#define G10_SOCK_EWOULDBLOCK_B          (-26)
#define G10_SOCK_EWOULDBLOCK_C          (-76)

#define G10_MemMove                     FUN_020014f4
#define G10_MemSet                      FUN_02001540
#define G10_GpSockSendChunk             FUN_020cb1c4
#define G10_Gt2GetSendFree              FUN_020c8824
#define G10_Gt2SendReliable             FUN_020c85a0
#define G10_Gt2GetConnState             FUN_020c83f4
#define G10_SockRecv                    FUN_020c74fc
#define G10_SockGetError                FUN_020c75a8
#define G10_SockCreate                  FUN_020c7468
#define G10_SockSetBlocking             FUN_020c7660
#define G10_SockConnect                 FUN_020c74d0
#define G10_GsGetTickCount              FUN_020c7824
#define G10_GsSleepMs                   FUN_020c7864

#define G10_GpAssertBufNotNull          DAT_020fd370
#define G10_GpAssertMsgBuf              DAT_020fd388
#define G10_GpAssertFileSend            DAT_020fd2f4
#define G10_GpAssertFilePeerSend        DAT_020fd308
#define G10_GpAssertFileRecv            DAT_020fd2e4
#define G10_GpAssertLenNonNeg           DAT_020fd494
#define G10_GpAssertPosNonNeg           DAT_020fd4a0
#define G10_GpAssertPosLeLen            DAT_020fd4ac
#define G10_GpAssertSockValid           DAT_020fd414
#define G10_GpAssertRecvBuf             DAT_020fd42c
#define G10_GpAssertOutRead             DAT_020fd440
#define G10_GpAssertOutEof              DAT_020fd454
#define G10_GpErrOutOfMemSock           DAT_020fd394
#define G10_GpErrSockRecvFail           DAT_020fd468

#define GpSock_SendBuffer               FUN_020cb474
#define GpPeer_SendBuffer               FUN_020cb574
#define GpSock_RecvToBuffer             FUN_020cb330

extern void FUN_020014f4(void *dst, const void *src, int len);
extern void FUN_02001540(void *dst, int val, int len);
extern int FUN_020cb1c4(void *conn, int sock, char *data, int len, int *out_closed, int *out_sent, const void *key);
extern int FUN_020c8824(int ip, u16 port);
extern int FUN_020c85a0(int ip, u16 port, void *cookie, const void *data, int len, int reliable);
extern void FUN_020c83f4(int ip, u16 port, int *out_state);
extern int FUN_020c74fc(int sock, char *buf, int len, int flags);
extern int FUN_020c75a8(int sock);
extern int FUN_020c7468(int domain, int type, int proto);
extern int FUN_020c7660(int sock, int blocking);
extern int FUN_020c74d0(int sock, void *addr, int addrlen);
extern int FUN_020c7824(void);
extern void FUN_020c7864(int ms);
extern const char DAT_020fd370[];
extern const char DAT_020fd388[];
extern const char DAT_020fd2f4[];
extern const char DAT_020fd308[];
extern const char DAT_020fd2e4[];
extern const char DAT_020fd494[];
extern const char DAT_020fd4a0[];
extern const char DAT_020fd4ac[];
extern const char DAT_020fd414[];
extern const char DAT_020fd42c[];
extern const char DAT_020fd440[];
extern const char DAT_020fd454[];
extern const char DAT_020fd394[];
extern const char DAT_020fd468[];

/* Actor Projectile Burst VFX (FUN_020b5940) */
#define G10_VFX_FORWARD_OFFSET          16384
#define G10_VFX_BURST_COUNT             3
#define G10_VFX_DESC_BASE_ID            8
#define G10_VFX_FX32_ONE                4096
#define G10_VFX_EXPIRE_PARAM            1228800

typedef struct G10VfxActorSub {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    void *anim_ctrl;          /* +0x14 */
} G10VfxActorSub;

typedef struct G10VfxActor {
    u8 pad_00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 */
    u8 pad_a8[0x18];          /* +0xa8..+0xbf */
    u16 yaw;                  /* +0xc0 */
    u8 pad_c2[0x12];          /* +0xc2..+0xd3 */
    int attack_divisor;       /* +0xd4 (212) */
    u8 pad_d8[0xd8];          /* +0xd8..+0x1af */
    G10VfxActorSub *sub;      /* +0x1b0 */
} G10VfxActor;

#define G10_SinCosTable                 UNK_020ed83c
#define G10_BurstSpeedTable             UNK_020f58a8
#define G10_ActorLookupById             FUN_0204daa8
#define G10_ActorIsValidForVfx          FUN_0204dab0
#define G10_ActorAnimTrigger            FUN_0204c4fc
#define G10_MtxRotY33                   FUN_0205abac
#define G10_VecTransformAdd             FUN_0204a954
#define G10_VfxDescInit                 FUN_02047ae8
#define G10_VfxSpawnBurst               FUN_0204fc0c
#define G10_VfxConfigure                FUN_0204ff00

#define ActorVfx_SpawnTripleBurst       FUN_020b5940

extern const s16 UNK_020ed83c[];
extern VecFx32 UNK_020f58a8;
extern G10VfxActor *FUN_0204daa8(int actor_id);
extern int FUN_0204dab0(int actor_id);
extern void FUN_0204c4fc(void *anim_ctrl, int slot, int param, int flag);
#pragma thumb off
extern void FUN_0205aa80(void *mtx);
#pragma thumb reset
extern void FUN_0205abac(void *mtx, int sin_val, int cos_val);
extern void FUN_0204a954(VecFx32 *out, const VecFx32 *base, const void *mtx, const VecFx32 *offset);
extern void FUN_02047ae8(void *desc);
extern void *FUN_0204fc0c(int speed, void *desc, const VecFx32 *origin, int scale);
extern void FUN_0204ff00(void *vfx, int a, int b, int c, int d);

#define G10_VEC_COMP_AT(vec, idx)       (((int *)&(vec))[(idx)])

/* DWC Friend Code Registry (FUN_020c0cc0, FUN_020c0da8) */
#define G10_FRIEND_LIST_CAP             64
#define G10_FRIEND_ERR_DUPLICATE        (-2)
#define G10_FRIEND_ERR_INVALID          (-3)
#define G10_FRIEND_ERR_FULL             (-4)
#define G10_FRIEND_ERR_OWN_KEY          (-5)
#define G10_FRIEND_ENTRY_STRIDE         52

typedef struct G10FriendKey12 {
    u32 words[3];             /* +0x00..+0x0b */
} G10FriendKey12;

typedef struct G10FriendEntry52 {
    u8 pad_00[8];             /* +0x00..+0x07 */
    u64 friend_code;          /* +0x08..+0x0f */
    u8 rest[36];              /* +0x10..+0x33 */
} G10FriendEntry52;

#define G10_DwcUserData                 DAT_0211b404
#define G10_FriendKeyTable              DAT_0211b444
#define G10_FriendMetaTable             DAT_0211b744
#define G10_FriendPrepareUserData       FUN_020c0be4
#define G10_DwcStringToFriendKey        FUN_020dd47c
#define G10_DwcCheckFriendKey           FUN_020dd3fc
#define G10_DwcGetOwnFriendKey          FUN_020dd878
#define G10_FriendLockList              FUN_020c07a4
#define G10_DwcIsValidFriendData        FUN_020dd6c4
#define G10_DwcGetFriendKeyFromData     FUN_020dd820
#define G10_DwcCreateFriendKeyToken     FUN_020dd894
#define G10_FriendInitEntryByCode       FUN_020c05f8
#define G10_FriendCommitList            FUN_020c086c
#define G10_DwcCreateExchangeToken      FUN_020dd8b8
#define G10_DwcIsEqualFriendData        FUN_020dd920
#define G10_DwcCountValidFriends        FUN_020e25a0
#define G10_FriendHasEvictableSlot      FUN_020c1080
#define G10_FriendUpdateEntryExtra      FUN_020c06ac
#define G10_FriendInitEntryFull         FUN_020c0664

#define FriendList_RegisterByText       FUN_020c0cc0
#define FriendList_RegisterByToken      FUN_020c0da8

extern char DAT_0211b404[];
extern G10FriendKey12 DAT_0211b444[];
extern G10FriendEntry52 DAT_0211b744[];
extern void FUN_020c0be4(void);
extern u64 FUN_020dd47c(const char *text);
extern int FUN_020dd3fc(void *user_data, u32 lo, u32 hi);
extern u64 FUN_020dd878(void *user_data);
extern void FUN_020c07a4(void);
extern int FUN_020dd6c4(const void *friend_data);
extern u64 FUN_020dd820(const G10FriendKey12 *friend_data);
extern void FUN_020dd894(G10FriendKey12 *out_data, u32 lo, u32 hi);
extern void FUN_020c05f8(void *meta_entry, u32 lo, u32 hi);
extern void FUN_020c086c(void);
extern void FUN_020dd8b8(void *user_data, G10FriendKey12 *out_token);
extern int FUN_020dd920(const void *a, const void *b);
extern int FUN_020e25a0(void *friend_list, int count);
extern int FUN_020c1080(void);
extern void FUN_020c06ac(void *meta_entry, const void *extra);
extern void FUN_020c0664(void *meta_entry, u64 code, const void *name, const void *extra);

/* Item Stat / Value Roll Lookup (FUN_020b62ac) */
typedef struct G10ItemKey {
    u8 bytes[4];              /* +0x00..+0x03 (bytes[1] = item category) */
} G10ItemKey;

typedef struct G10ItemParam {
    u32 base_val : 12;        /* +0x00 bits 0..11 */
    u32 pad_bits : 20;        /* +0x00 bits 12..31 */
    u16 reserved_04;          /* +0x04 */
    s8 sub_param;             /* +0x06 */
    u8 reserved_07;           /* +0x07 */
    u16 param_kind : 6;       /* +0x08 bits 0..5 */
} G10ItemParam;

typedef struct G10ItemDropOwner {
    u8 pad_00[104];           /* +0x00..+0x67 */
    int drop_table_id;        /* +0x68 */
} G10ItemDropOwner;

#define G10_ItemKeyIsValid              FUN_0204db98
#define G10_ItemGetRollLimits           FUN_02084684
#define G10_RandRange                   FUN_02035b60
#define G10_ItemGetSpecialValue         FUN_020848e0
#define G10_ItemLookupParam             FUN_02084568

#define ItemDrop_ResolveValue           FUN_020b62ac

extern int FUN_0204db98(G10ItemKey *item, int mode);
extern int FUN_02084684(int table_id, G10ItemKey *item, void *out_limits);
extern int FUN_02035b60(int bound);
extern int FUN_020848e0(int kind, int sub_param);
extern G10ItemParam *FUN_02084568(G10ItemKey *item);

/* Idle Wander AI Behavior (FUN_020c66d8) */
#define G10_WANDER_WEIGHT_ROLL          100
#define G10_WANDER_ANGLE_RANGE          0x10000
#define G10_WANDER_UNIT_Z               0x1000
#define G10_WANDER_WAIT_MAX             60
#define G10_WANDER_FLAG_ALERT           2

typedef struct G10WanderCmd {
    u8 action;                /* +0x00 */
    u8 sub_action;            /* +0x01 */
} G10WanderCmd;

typedef struct G10WanderOwner {
    u8 pad_00[0x78];          /* +0x00..+0x77 */
    u8 check_origin;          /* +0x78 */
} G10WanderOwner;

typedef struct G10WanderActor {
    int entity_id;            /* +0x00 */
    int action_state;         /* +0x04 */
} G10WanderActor;

typedef struct G10WanderContext {
    u32 reserved_00;          /* +0x00 */
    G10WanderOwner *owner;    /* +0x04 */
    G10WanderActor *actor;    /* +0x08 */
    int move_param;           /* +0x0c */
    u8 pad_10[0x20];          /* +0x10..+0x2f */
    int idle_flag;            /* +0x30 */
    u8 pad_34[0x1c];          /* +0x34..+0x4f */
    int state_flags;          /* +0x50 */
} G10WanderContext;

typedef struct G10WanderCtrl {
    u32 reserved_00;          /* +0x00 */
    u32 reserved_04;          /* +0x04 */
    int wait_timer;           /* +0x08 */
    G10WanderContext *ctx;    /* +0x0c */
} G10WanderCtrl;

#define G10_WanderWeights               DAT_020f5c58
#define G10_VecRotateY                  FUN_020bbfbc
#define G10_ActorStartMove              FUN_02098960
#define G10_ActorStartTurn              FUN_020989b4
#define G10_ActorSetFacing              FUN_020987e8
#define G10_AreaCheckInBounds           FUN_0209c774

#define ActorAI_UpdateIdleWander        FUN_020c66d8

extern u32 DAT_020f5c58[];
extern void FUN_020bbfbc(int *vec, int angle);
extern void FUN_02098960(void *actor, const void *cmd, int *dir_vec, int param);
extern void FUN_020989b4(void *actor, int *dir_vec);
extern void FUN_020987e8(void *actor, u16 angle);
extern int FUN_0209c774(const void *origin, int entity_id, int radius);

/* Save Card Async Write Kickoff (FUN_020c48e8) */
#define G10_SAVE_MODE_READ_OR_WRITE     2
#define G10_SAVE_STATUS_BUSY            0x6b
#define G10_SAVE_BUF_ALIGN              0x10

#define G10_SaveCanStart                FUN_020c4f34
#define G10_SavePrepareSlot             FUN_020c4898
#define G10_SaveValidateSlot            FUN_020c4fe4
#define G10_CardLockBackup              FUN_02055c40
#define G10_CardHasEraseWrite           FUN_02056298
#define G10_CardStartAsyncOp            FUN_020561b0
#define G10_SaveAsyncDoneCb             FUN_020c4dc0

#define SaveTask_StartAsyncWrite        FUN_020c48e8

extern int FUN_020c4f34(G10SaveTask *task);
extern int FUN_020c4898(G10SaveTask *task, int slot, int *out_addr, int *out_len);
extern int FUN_020c4fe4(G10SaveTask *task, int slot);
extern void FUN_02055c40(u16 lock_id);
extern int FUN_02056298(void);
extern void FUN_020561b0(int src, int dst, int len, void (*cb)(void), int slot, int a, int cmd, int b, int c);
extern void FUN_020c4dc0(void);

/* GameSpy GP Buddy / Info / Process / Connect (FUN_020ca9a8, FUN_020cdec0,
 * FUN_020c8d2c, FUN_020c979c, FUN_020cfa2c) */
#define G10_GP_SEND_DIRECT_ONLY         0x0b00
#define G10_GP_PEER_STATE_DISCONNECTED  0x6a
#define G10_GP_INFO_BUF_SIZE            0x204
#define G10_GP_STATUS_STRUCT_SIZE       0x214
#define G10_GP_STATUS_STR_SIZE          0x100
#define G10_GP_ERR_BAD_PARAM            2
#define G10_GP_CONNECT_MAX_STATE        5
#define G10_GP_CONNECT_STATE_CONNECTING 1
#define G10_GP_SLEEP_STEP_MS            10
#define G10_GP_SEARCH_BUF_SIZE          0x1000
#define G10_GP_SEARCH_PORT_BE           0xcd74
#define G10_AF_INET                     2
#define G10_SOCK_STREAM                 1

typedef struct G10GpBuddyStatus {
    int reserved_00;          /* +0x00 */
    int status_code;          /* +0x04 */
    const char *status_str;   /* +0x08 */
    const char *location_str; /* +0x0c */
    int ip;                   /* +0x10 */
    u16 port;                 /* +0x14 */
    u16 pad_16;               /* +0x16 */
    int quiet_flags;          /* +0x18 */
} G10GpBuddyStatus;

typedef struct G10GpBuddyInfo {
    int reserved_00;          /* +0x00 */
    int status_code;          /* +0x04 */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    int ip;                   /* +0x1c */
    u16 port;                 /* +0x20 */
    u8 pad_22[0x0e];          /* +0x22..+0x2f */
    int quiet_flags;          /* +0x30 */
    int reserved_34;          /* +0x34 */
    void *kv_table;           /* +0x38 */
} G10GpBuddyInfo;

typedef struct G10GpProfileNode {
    int profile_id;           /* +0x00 */
    int reserved_04;          /* +0x04 */
    G10GpBuddyStatus *status; /* +0x08 */
    G10GpBuddyInfo *info;     /* +0x0c */
    void *cached_info;        /* +0x10 */
    u8 pad_14[0x08];          /* +0x14..+0x1b */
    char *peer_sig;           /* +0x1c */
} G10GpProfileNode;

typedef struct G10GpBuddyStatusOut {
    int profile_id;           /* +0x000 */
    int status_code;          /* +0x004 */
    char status_str[0x100];   /* +0x008..+0x107 */
    char location_str[0x100]; /* +0x108..+0x207 */
    int ip;                   /* +0x208 */
    int port;                 /* +0x20c */
    int quiet_flags;          /* +0x210 */
} G10GpBuddyStatusOut;

typedef struct G10GpSearchData {
    int reserved_00;          /* +0x00 */
    int sock;                 /* +0x04 */
    void *recv_buf;           /* +0x08 */
    int recv_cap;             /* +0x0c */
    u8 pad_10[0x138];         /* +0x10..+0x147 */
    int start_tick;           /* +0x148 */
} G10GpSearchData;

typedef struct G10GpSearchOp {
    int op_type;              /* +0x00 */
    G10GpSearchData *data;    /* +0x04 */
    int op_id;                /* +0x08 */
    int reserved_0c;          /* +0x0c */
    int reserved_10;          /* +0x10 */
    int state;                /* +0x14 */
} G10GpSearchOp;

typedef struct G10SockAddrIn {
    u8 len;                   /* +0x00 */
    u8 family;                /* +0x01 */
    u16 port;                 /* +0x02 */
    int addr;                 /* +0x04 */
} G10SockAddrIn;

typedef struct G10HostEnt {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    int **addr_list;          /* +0x0c */
} G10HostEnt;

#define G10_CLEAR_SOCKADDR(sa_ptr) do { \
    int *_q = (int *)(sa_ptr); \
    _q[0] = 0; \
    _q[1] = 0; \
} while (0)

#define G10_GpFindPeerByProfile         FUN_020cf0d8
#define G10_GpLookupProfile             FUN_020cf7a8
#define G10_GpPeerConnectDirect         FUN_020cf198
#define G10_GpPeerConnectNat            FUN_020cf1d0
#define G10_GpPeerSetFlags              FUN_020cf4c8
#define G10_GpCopyCachedInfo            FUN_020ccd44
#define G10_GpAddOperation              FUN_020ce6f4
#define G10_GpSendGetInfoReq            FUN_020cde40
#define G10_GpGetProfileByIndex         FUN_020cf984
#define G10_GpCopyStrSafe               FUN_020d183c
#define G10_GpCheckConnectStep          FUN_020cc950
#define G10_GpFindOperation             FUN_020ce808
#define G10_GpProcessMainSock           FUN_020c9500
#define G10_GpProcessPeers              FUN_020cf07c
#define G10_GpProcessTransfers          FUN_020d157c
#define G10_GpFailOperation             FUN_020ce474
#define G10_GpDisconnect                FUN_020ccaa0
#define G10_GpResetConn                 FUN_020c9344
#define G10_SocGetHostByName            FUN_0202820c

#define G10_GpErrOutOfMemInfo           DAT_020fdbcc
#define G10_GpErrInvalidStatusPtr       DAT_020fce20
#define G10_GpErrInvalidBuddyIdx        DAT_020fce30
#define G10_GpAssertBuddyStatus         DAT_020fce40
#define G10_GpAssertMsgBuddy            DAT_020fce58
#define G10_GpAssertFileBuddy           DAT_020fcd6c
#define G10_GpAssertConnState           DAT_020fcf7c
#define G10_GpAssertFindOp              DAT_020fd0b4
#define G10_GpAssertMsgProcess          DAT_020fd0ac
#define G10_GpAssertFileProcess         DAT_020fcecc
#define G10_GpErrOutOfMemSearch         DAT_020fe0bc
#define G10_GpErrSockCreate             DAT_020fe0cc
#define G10_GpErrSockNonBlock           DAT_020fe0f4
#define G10_GpSearchHostName            DAT_020fe07c
#define G10_GpErrDnsLookup              DAT_020fe128
#define G10_GpAssertHostAddr            DAT_020fe158
#define G10_GpAssertMsgSearch           DAT_020fe178
#define G10_GpAssertFileSearch          DAT_020fe064
#define G10_GpErrSockConnect            DAT_020fe184

#define GpPeer_SendMessage              FUN_020ca9a8
#define GpProfile_GetInfo               FUN_020cdec0
#define GpBuddy_GetStatus               FUN_020c8d2c
#define GpConn_Process                  FUN_020c979c
#define GpSearch_StartConnect           FUN_020cfa2c

extern G10GpPeerNode *FUN_020cf0d8(void *conn, int profile_id);
extern int FUN_020cf7a8(void *conn, int profile_id, G10GpProfileNode **out_profile);
extern int FUN_020cf198(void *conn, G10GpPeerNode *peer);
extern int FUN_020cf1d0(void *conn, G10GpPeerNode *peer);
extern void FUN_020cf4c8(G10GpPeerNode *peer, int flags);
extern void FUN_020ccd44(const void *cached_info, void *out_buf);
extern int FUN_020ce6f4(void *conn, int op_type, void *data, G10GpOp **out_op, int blocking, int cb_fn, int cb_arg);
extern int FUN_020cde40(void *conn, int profile_id, int op_handle);
extern int FUN_020c979c(G10GpConn *conn, int wait_flag);
extern G10GpProfileNode *FUN_020cf984(void *conn, int idx);
extern void FUN_020d183c(char *dst, const char *src, int max_len);
extern int FUN_020cc950(void *conn);
extern int FUN_020ce808(void *conn, G10GpOp **out_op, int op_id);
extern int FUN_020c9500(G10GpConn *conn);
extern int FUN_020cf07c(void *conn);
extern int FUN_020d157c(void *conn);
extern int FUN_020ce474(G10GpConn *conn, G10GpOp *op);
extern void FUN_020ccaa0(G10GpConn *conn, int tell_server);
extern int FUN_020c9344(G10GpConn *conn);
extern int FUN_020cb474(void *conn, int sock, G10GpNetBuf *net_buf, int *out_closed, int compact, const void *key);
extern int FUN_020cb330(void *conn, int sock, G10GpNetBuf *net_buf, int *out_read, int *out_eof, const char *recv_key);
extern int FUN_020cb574(G10GpConn *conn, int peer_ip, u16 peer_port, G10GpNetBuf *net_buf, int *out_open, int compact);
extern int FUN_020ce860(void *conn, G10GpOp *op, const char *response);
extern void FUN_020c7990(const char *src, char *dst, int src_len, int *out_len, int variant);
#pragma thumb off
extern G10HostEnt *FUN_0202820c(const void *hostname);
#pragma thumb reset
extern const char DAT_020fdbcc[];
extern const char DAT_020fce20[];
extern const char DAT_020fce30[];
extern const char DAT_020fce40[];
extern const char DAT_020fce58[];
extern const char DAT_020fcd6c[];
extern const char DAT_020fcf7c[];
extern const char DAT_020fd0b4[];
extern const char DAT_020fd0ac[];
extern const char DAT_020fcecc[];
extern const char DAT_020fe0bc[];
extern const char DAT_020fe0cc[];
extern const char DAT_020fe0f4[];
extern const char DAT_020fe07c[];
extern const char DAT_020fe128[];
extern const char DAT_020fe158[];
extern const char DAT_020fe178[];
extern const char DAT_020fe064[];
extern const char DAT_020fe184[];

/* Wi-Fi Matchmaking Session Setup (FUN_020bd900) */
#define G10_MATCH_STATE_READY           4
#define G10_MATCH_STATE_SEARCHING       9
#define G10_MATCH_FILTER_BUF_SIZE       0x80
#define G10_MATCH_FILTER_MAX_LEN        0x7e

typedef struct G10MatchQueryParams {
    int param_c;              /* +0x00 */
    int param_a;              /* +0x04 */
    int reserved_08;          /* +0x08 */
    int param_d;              /* +0x0c */
    int param_b;              /* +0x10 */
} G10MatchQueryParams;

typedef struct G10WifiMatchCtrl {
    u8 pad_00[0x1c];          /* +0x000..+0x01b */
    s8 state;                 /* +0x01c */
    u8 pad_1d[0xef7];         /* +0x01d..+0xf13 */
    int region_code;          /* +0xf14 */
    u8 max_players;           /* +0xf18 */
    u8 pad_f19[0x27];         /* +0xf19..+0xf3f */
    int version_key;          /* +0xf40 */
    int token_hi;             /* +0xf44 */
    int token_lo;             /* +0xf48 */
    int token_hash;           /* +0xf4c */
    int reserved_f50;         /* +0xf50 */
    int hash_seed;            /* +0xf54 */
} G10WifiMatchCtrl;

#define G10_MatchKeyVersion             DAT_020fca10
#define G10_MatchParamsGlobal           DAT_0211b3bc
#define G10_MatchParamsAddr             PTR_0211b3bc
#define G10_MatchKeyParamsA             DAT_020fca18
#define G10_MatchKeyParamsB             DAT_020fca20
#define G10_MatchParamsExtra            DAT_0211b3c8
#define G10_MatchKeyTokenHi             DAT_020f5b98
#define G10_MatchKeyTokenLo             DAT_020f5ba0
#define G10_MatchKeyTokenHash           DAT_020f5b90
#define G10_MatchFilterFmt              DAT_020f5ba8
#define G10_MatchOnEvalPlayer           FUN_020bd8e0
#define G10_MatchOnComplete             FUN_020bd7e0
#define G10_WifiGetModeBit              FUN_020c09a4
#define G10_DwcAddMatchKeyInt           FUN_020e35d4
#define G10_WifiGetSessionToken64       FUN_020c0c68
#define G10_DwcConnectToAnybodyAsync    FUN_020e11a4

#define WifiMatch_StartRandomSearch     FUN_020bd900

extern const char DAT_020fca10[];
extern G10MatchQueryParams DAT_0211b3bc;
extern int PTR_0211b3bc;
extern const char DAT_020fca18[];
extern const char DAT_020fca20[];
extern int DAT_0211b3c8;
extern const char DAT_020f5b98[];
extern const char DAT_020f5ba0[];
extern const char DAT_020f5b90[];
extern const char DAT_020f5ba8[];
extern void FUN_020bd8e0(void);
extern void FUN_020bd7e0(void);
extern int FUN_020c09a4(void);
extern void FUN_020e35d4(int key_id, const char *key_name, void *val_ptr);
extern u64 FUN_020c0c68(void);
extern int FUN_020e11a4(int num_entry, char *filter, void *matched_cb, int matched_param, void *eval_cb, int eval_param);

/* 2D Text Canvas BG Tilemap Setup (FUN_020c35d4) */
#define G10_TILE_SIZE_PX                8
#define G10_TILE_4BPP_BYTES             32
#define G10_TEXT_SCREEN_COLS            32

typedef struct G10TextCanvasDesc {
    int base_tile;            /* +0x00 */
    int width_px;             /* +0x04 */
    int height_px;            /* +0x08 */
    int pos_x;                /* +0x0c */
    int pos_y;                /* +0x10 */
    int palette_slot;         /* +0x14 */
    int bg_layer;             /* +0x18 */
    int screen_id;            /* +0x1c */
} G10TextCanvasDesc;

typedef struct G10TextCanvas {
    u32 reserved_00;          /* +0x00 */
    u8 canvas_obj[0x18];      /* +0x04..+0x1b */
    void *canvas_ptr;         /* +0x1c */
    void *font_ptr;           /* +0x20 */
    u32 text_flags;           /* +0x24 */
    u32 line_spacing;         /* +0x28 */
    int offset_x;             /* +0x2c */
    int offset_y;             /* +0x30 */
    u32 reserved_34;          /* +0x34 */
    int palette_slot;         /* +0x38 */
} G10TextCanvas;

#pragma thumb off
extern u32 FUN_0205e2d4(void);
extern u32 FUN_0205e328(void);
extern u32 FUN_0205e37c(void);
extern u32 FUN_0205e40c(void);
extern u32 FUN_0205e308(void);
extern u32 FUN_0205e35c(void);
extern u32 FUN_0205e3cc(void);
extern u32 FUN_0205e464(void);
extern u32 FUN_0205e03c(void);
extern u32 FUN_0205e090(void);
extern u32 FUN_0205e0e4(void);
extern u32 FUN_0205e1dc(void);
extern u32 FUN_0205e070(void);
extern u32 FUN_0205e0c4(void);
extern u32 FUN_0205e168(void);
extern u32 FUN_0205e260(void);
#pragma thumb reset

#define G10_GxMainBg0CharPtr            FUN_0205e2d4
#define G10_GxMainBg1CharPtr            FUN_0205e328
#define G10_GxMainBg2CharPtr            FUN_0205e37c
#define G10_GxMainBg3CharPtr            FUN_0205e40c
#define G10_GxSubBg0CharPtr             FUN_0205e308
#define G10_GxSubBg1CharPtr             FUN_0205e35c
#define G10_GxSubBg2CharPtr             FUN_0205e3cc
#define G10_GxSubBg3CharPtr             FUN_0205e464
#define G10_GxMainBg0ScrPtr             FUN_0205e03c
#define G10_GxMainBg1ScrPtr             FUN_0205e090
#define G10_GxMainBg2ScrPtr             FUN_0205e0e4
#define G10_GxMainBg3ScrPtr             FUN_0205e1dc
#define G10_GxSubBg0ScrPtr              FUN_0205e070
#define G10_GxSubBg1ScrPtr              FUN_0205e0c4
#define G10_GxSubBg2ScrPtr              FUN_0205e168
#define G10_GxSubBg3ScrPtr              FUN_0205e260
#define G10_G2dCharCanvasInit           FUN_02017d14
#define G10_G2dMapScrToCharText         FUN_02017dc8
#define G10_TextCanvasCalcTiles         FUN_020c38c8
#define G10_FontMgrGetInstance          FUN_020c3a1c
#define G10_FontMgrGetDefaultFont       FUN_020c39b4

#define TextCanvas_InitFromDesc         FUN_020c35d4

extern void FUN_02017d14(void *canvas, u32 char_base, int w_tiles, int h_tiles, int bpp);
extern void FUN_02017dc8(u32 scr_base, int w_tiles, int h_tiles, int tile_x, int tile_y, int area_w, int base_tile, int pal);
extern int FUN_020c38c8(void *self, int span_px, int offset_px);
extern void *FUN_020c3a1c(void);
extern void *FUN_020c39b4(void *font_mgr);

/* 2D/3D Collision Pair Sweep (FUN_020bea20) */
#define G10_COL_SHAPE_DISABLED          1u
#define G10_COL_SHAPE_PASSIVE           2u

typedef struct G10ColPoint {
    int x;                    /* +0x00 */
    int y;                    /* +0x04 */
} G10ColPoint;

typedef struct G10ColMask {
    u32 group_bits;           /* +0x00 */
    u32 target_bits;          /* +0x04 */
    u32 active_bits;          /* +0x08 */
} G10ColMask;

typedef struct G10ColShape {
    u8 pad_00[0x30];          /* +0x00..+0x2f */
    u32 flags;                /* +0x30 */
} G10ColShape;

typedef struct G10ColData {
    u32 reserved_00;          /* +0x00 */
    G10ColShape *shapes;      /* +0x04 */
    int shape_count;          /* +0x08 */
    G10ColMask mask;          /* +0x0c..+0x17 */
} G10ColData;

typedef struct G10ColNode {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    G10ColData *data;         /* +0x0c */
} G10ColNode;

typedef struct G10ColHit {
    G10ColNode *node;         /* +0x00 */
    G10ColPoint *point;       /* +0x04 */
    G10ColShape *shape;       /* +0x08 */
    u8 shape_index;           /* +0x0c */
    u8 pad_0d[3];             /* +0x0d..+0x0f */
} G10ColHit;

#define G10_ColZeroPoint                DAT_020f5bfc
#define G10_ColTestShapePair            FUN_020c04ac
#define G10_ColRecordHit                FUN_020beb44

#define Collision_TestNodePair          FUN_020bea20

extern G10ColPoint DAT_020f5bfc;
extern int FUN_020c04ac(G10ColShape *a, G10ColPoint *pt_a, G10ColShape *b, G10ColPoint *pt_b);
extern void FUN_020beb44(void *col_mgr, G10ColHit *hit_a, G10ColHit *hit_b);

/* GT2 Peer Connection Initiation (FUN_020c8454) */
#define G10_GT2_ERR_ALREADY_CONN        5
#define G10_GT2_ERR_INVALID_ADDR        10
#define G10_GT2_STATE_CONNECTING        0
#define G10_GT2_STATE_CONNECTED         1

typedef struct G10Gt2PeerSlot {
    G10Gt2Cookie cookie;      /* +0x00..+0x0f */
    u8 pad_10[0x2c];          /* +0x10..+0x3b */
} G10Gt2PeerSlot;

typedef struct G10Gt2ConnEntry {
    int remote_ip;            /* +0x00 */
    u16 remote_port;          /* +0x04 */
    u16 pad_06;               /* +0x06 */
    int conn_handle;          /* +0x08 */
} G10Gt2ConnEntry;

#define G10_Gt2GetConnStateByHandle     FUN_020d3714
#define G10_Gt2Connect                  FUN_020d350c
#define G10_Gt2AddrCmp                  FUN_020c7e84

#define Gt2Nat_ConnectPeer              FUN_020c8454

extern int FUN_020d3714(int conn_handle);
extern void FUN_020d350c(int socket, int *out_conn, void *addr_str, const void *msg, int len, int timeout, void *cbs, int blocking);
extern void FUN_020c7e84(void);

/* =========================================================================
 * Wave 3 (41..60): GP Search/Login/Auth, Base64, Stage Objs, AI, Combat & Save
 * ========================================================================= */

/* GameSpy GP Profile Search, Connect, Disconnect, Auth Handshake (FUN_020cfc44,
 * FUN_020cbd88, FUN_020ccaa0, FUN_020ceae0) */
#define G10_GP_SEARCH_NICK_MAX          0x1f
#define G10_GP_SEARCH_UNIQ_MAX          0x15
#define G10_GP_SEARCH_EMAIL_MAX         0x33
#define G10_GP_CONNECT_DATA_SIZE        0x308
#define G10_GP_AUTH_PREFIX_LEN          6
#define G10_GP_PEER_STATE_READY         0x69
#define G10_GP_CONNECT_STATE_DISCONN    4
#define G10_GP_CONNECT_STATE_CONNECTED  3

typedef struct G10GpSearchReq {
    u8 pad_00[0x28];          /* +0x00..+0x27 */
    char nick[0x1f];          /* +0x28..+0x46 */
    char uniquenick[0x15];    /* +0x47..+0x5b */
    char email[0x33];         /* +0x5c..+0x8e */
    char firstname[0x1f];     /* +0x8f..+0xad */
    char lastname[0x1f];      /* +0xae..+0xcc */
    u8 pad_cd[0x67];          /* +0xcd..+0x133 */
    int icquin;               /* +0x134 */
    int skip;                 /* +0x138 */
} G10GpSearchReq;

typedef struct G10GpConnectData {
    u8 pad_00[0xc2];          /* +0x000..+0x0c1 */
    char authtoken[0x100];    /* +0x0c2..+0x1c1 */
    char partnerchallenge[0x100]; /* +0x1c2..+0x2c1 */
    char cdkey[0x41];         /* +0x2c2..+0x302 */
    u8 pad_303;               /* +0x303 */
    int firewall;             /* +0x304 */
} G10GpConnectData;

#define G10_StrStr                      FUN_02003fa8
#define G10_StrCmp                      FUN_02003e24
#define G10_Sprintf                     FUN_02066274
#define G10_GsStrToLower                FUN_020c77f0
#define G10_GsMd5Digest                 FUN_020c7428
#define G10_SockShutdown                FUN_020c7488
#define G10_SockClose                   FUN_020c7478
#define G10_GpSearchAllocReq            FUN_020cfb7c
#define G10_GpSearchSubmit              FUN_020cfbf0
#define G10_GpStartConnectOp            FUN_020cbb28
#define G10_GpTableClearStep            FUN_020cf928
#define G10_GpBuddyFreeCb               FUN_020cc9c0

#define G10_GpErrNoSearchArgs           DAT_020fe1ac
#define G10_GpErrAlreadyConnected       DAT_020fd78c
#define G10_GpErrOutOfMemConn           DAT_020fd7a0
#define G10_GpTagLogout                 DAT_020fda10
#define G10_GpTagFinal                  DAT_020fd8d4
#define G10_GpLogoutSendKey             DAT_020fda24
#define G10_GpPeerFinalTag              DAT_020fdeb8
#define G10_GpPeerAuthPrefix            DAT_020fde98
#define G10_GpPeerKeyPid                DAT_020fdea0
#define G10_GpPeerKeyNick               DAT_020fdea8
#define G10_GpPeerKeySig                DAT_020fdeb0
#define G10_GpPeerAuthHashFmt           DAT_020fdf14
#define G10_GpPeerAuthFailMsg           DAT_020fdec0
#define G10_GpPeerAuthOkMsg             DAT_020fdeec

#define GpSearch_FindProfiles           FUN_020cfc44
#define GpConn_ConnectUser              FUN_020cbd88
#define GpConn_Disconnect               FUN_020ccaa0
#define GpPeer_HandleAuthHandshake      FUN_020ceae0

extern char *FUN_02003fa8(const char *haystack, const char *needle);
extern int FUN_02003e24(const char *a, const char *b);
extern int FUN_02066274(char *dst, const char *fmt, ...);
extern void FUN_020c77f0(char *str);
extern void FUN_020c7428(const char *input, u32 len, char *out_hex);
extern void FUN_020c7488(int sock, int how);
extern void FUN_020c7478(int sock);
extern int FUN_020cfb7c(void *conn, G10GpSearchReq **out_req, int search_type);
extern int FUN_020cfbf0(void *conn, G10GpSearchReq *req, void *blocking, void *cb_fn, int cb_arg);
extern int FUN_020cbb28(G10GpConn *conn, G10GpOp *op);
extern int FUN_020cf928(G10GpConn *conn, void *cb, int arg);
extern void FUN_020cc9c0(void);
extern const char DAT_020fe1ac[];
extern const char DAT_020fd78c[];
extern const char DAT_020fd7a0[];
extern const char DAT_020fda10[];
extern const char DAT_020fd8d4[];
extern const char DAT_020fda24[];
extern const char DAT_020fdeb8[];
extern const char DAT_020fde98[];
extern const char DAT_020fdea0[];
extern const char DAT_020fdea8[];
extern const char DAT_020fdeb0[];
extern const char DAT_020fdf14[];
extern const char DAT_020fdec0[];
extern const char DAT_020fdeec[];

/* GT2 Connected Callback (FUN_020c7fb0) */
#define G10_GT2_RES_OK                  0
#define G10_GT2_RES_REJECTED            2
#define G10_GT2_RES_TIMEDOUT            6
#define G10_GT2_RES_FAILED              7
#define G10_GT2_RES_UNKNOWN             13

#define Gt2Nat_OnConnected              FUN_020c7fb0

/* GameSpy Base64 Decoder (FUN_020c7990) */
#define G10_Base64DecodeBlock           FUN_020c78ec
#define G10_Base64TblVariant1           DAT_020f5c7c
#define G10_Base64TblVariant2           DAT_020f5c78
#define G10_Base64TblDefault            DAT_020f5c80

#define GsBase64_Decode                 FUN_020c7990

extern void FUN_020c78ec(const char *quad, char *dst, int count);
extern const char DAT_020f5c7c[];
extern const char DAT_020f5c78[];
extern const char DAT_020f5c80[];

/* Enemy Intercept & Pursuit AI (FUN_020c67d8, FUN_02098f30) */
#define G10_AI_INTERCEPT_MAX_DIST       0x2000
#define G10_AI_INTERCEPT_RETRY_FRAMES   0x1e
#define G10_AI_PURSUIT_MAX_DIST         4096
#define G10_AI_PURSUIT_DELAY_MOD        30
#define G10_AI_PURSUIT_NEXT_STATE       6

typedef struct G10AiTargetActor {
    u8 pad_00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 */
    u8 pad_a8[0x18];          /* +0xa8..+0xbf */
    u16 angle;                /* +0xc0 */
} G10AiTargetActor;

typedef struct G10AiSubCtx {
    int entity_idx;           /* +0x00 */
    G10WanderOwner *owner;    /* +0x04 */
    G10WanderActor *actor;    /* +0x08 */
    u8 pad_0c[0x24];          /* +0x0c..+0x2f */
    int idle_flag;            /* +0x30 */
    int next_ai_state;        /* +0x34 */
    int next_ai_delay;        /* +0x38 */
    u8 pad_3c[0x14];          /* +0x3c..+0x4f */
    u32 state_flags;          /* +0x50 */
} G10AiSubCtx;

typedef struct G10AiMoveCtrl {
    int reserved_00;          /* +0x00 */
    int reserved_04;          /* +0x04 */
    int move_timer;           /* +0x08 */
    G10AiSubCtx *ctx;         /* +0x0c */
    int pursuit_stage;        /* +0x10 */
} G10AiMoveCtrl;

#define G10_SinCosTableDat              DAT_020ed83c
#define G10_DefaultOffsetDat            DAT_020fc958
#define G10_DefaultOffsetUnk            UNK_020fc958
#define G10_PursuitThresholdTbl         UNK_020f4638
#define G10_LcgState64                  UNK_0211c844
#define G10_Mul64Helper                 FUN_0200a380
#define G10_PlayerGetTargetActor        FUN_02085640
#define G10_ActorGetMoveSpeed           FUN_0203bee0
#define G10_AiMgrGetInstance            FUN_02096488
#define G10_AiMgrGetTargetOffset        FUN_02096b18
#define G10_ActorPlanIntercept          FUN_02098660
#define G10_ActorSetMoveTarget          FUN_020987d0

#define ActorAI_UpdateInterceptTarget   FUN_020c67d8
#define ActorAI_UpdatePursuitStep       FUN_02098f30

extern const s16 DAT_020ed83c[];
extern VecFx32 DAT_020fc958;
extern VecFx32 UNK_020fc958;
extern int UNK_020f4638[];
extern u64 UNK_0211c844[];
extern u64 FUN_0200a380(u64 a, u64 b);
extern G10AiTargetActor *FUN_02085640(void);
extern int FUN_0203bee0(G10AiTargetActor *target);
extern void *FUN_02096488(void);
extern void FUN_02096b18(void *mgr, VecFx32 *out_off, int entity_idx, VecFx32 *default_off, int flags);
extern void FUN_02098660(void *actor, VecFx32 *out_target, int *out_frames, VecFx32 *pos, VecFx32 *vel, VecFx32 *off, int max_dist);
extern void FUN_020987d0(void *actor, VecFx32 *target_pos);

/* Stage Objects: Door Switch, Gate Mechanism & Switch Variant (FUN_020a3384,
 * FUN_0209d0b4, FUN_0209b934) */
#define G10_STAGE_TYPE_GATE             18
#define G10_STAGE_TYPE_DOOR_SWITCH      34

typedef struct G10StageSetup24 {
    int words[6];             /* +0x00..+0x17 (+0x12 = s8 kind) */
} G10StageSetup24;

typedef struct G10StageObjMeta {
    u8 pad_00[0x12];          /* +0x00..+0x11 */
    s8 kind;                  /* +0x12 */
} G10StageObjMeta;

typedef struct G10StageObjCfg {
    u8 trig_0[8];             /* +0x00..+0x07 */
    u8 trig_1[8];             /* +0x08..+0x0f */
    u8 trig_2[8];             /* +0x10..+0x17 */
    u8 trig_3[8];             /* +0x18..+0x1f */
    s8 action_param;          /* +0x20 */
} G10StageObjCfg;

typedef struct G10StageTriggerParams {
    int words[11];            /* +0x00..+0x2b */
    u16 angle;                /* +0x2c */
    u8 state;                 /* +0x2e */
    u8 pad_2f;                /* +0x2f */
} G10StageTriggerParams;

typedef struct G10SwitchVariantParams {
    VecFx32 pos;              /* +0x00..+0x0b */
    u16 angle;                /* +0x0c */
    int id;                   /* +0x10 */
    int first_variant;        /* +0x14 */
    int second_variant;       /* +0x18 */
    int zero_1c;              /* +0x1c */
    int mode;                 /* +0x20 */
    int zero_24;              /* +0x24 */
    int flags;                /* +0x28 */
    u16 end_pad;              /* +0x2c */
} G10SwitchVariantParams;

typedef struct G10StageDoorObj {
    void *vtable;             /* +0x00 */
    G10StageObjMeta *meta;    /* +0x04 (also G10StageObjCfg ** at +0x04) */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 */
    u32 reserved_28;          /* +0x28 */
    u16 angle;                /* +0x2c */
    u8 state;                 /* +0x2e */
    u8 pad_2f;                /* +0x2f */
    void *sub_vtable;         /* +0x30 (s + 48) */
    u8 pad_34[0x08];          /* +0x34..+0x3b */
    u16 gate_timer_0;         /* +0x3c (60) */
    u16 gate_timer_1;         /* +0x3e (62) */
    u32 reserved_40;          /* +0x40 */
    int state_val;            /* +0x44 (68) */
    G10StageObjCfg *cfg;      /* +0x48 (72) */
    u8 body_76[0x8c];         /* +0x4c..+0xd7 (s + 76) */
    int model_timer;          /* +0xd8 (216) */
    u8 pad_dc[0x48];          /* +0xdc..+0x123 */
    u8 trig_slot_0[8];        /* +0x124 (292) */
    u8 trig_slot_1[8];        /* +0x12c (300) */
    u8 trig_slot_2[8];        /* +0x134 (308) */
    u8 trig_slot_3[8];        /* +0x13c (316) */
    int flags_0;              /* +0x144 (324) */
    int flags_1;              /* +0x148 (328) */
} G10StageDoorObj;

typedef struct G10StageGateObj {
    void *vtable;             /* +0x00 */
    G10StageObjCfg **cfg_ptr; /* +0x04 */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 */
    u32 reserved_28;          /* +0x28 */
    u16 angle;                /* +0x2c */
    u8 state;                 /* +0x2e */
    u8 pad_2f;                /* +0x2f */
    void *sub_vtable;         /* +0x30 (48) */
    u8 pad_34[0x08];          /* +0x34..+0x3b */
    u16 timer_a;              /* +0x3c (60) */
    u16 timer_b;              /* +0x3e (62) */
    u32 reserved_40;          /* +0x40 */
    int variant_state;        /* +0x44 (68) */
    G10StageObjCfg *cfg;      /* +0x48 (72) */
    u8 *state_ptr;            /* +0x4c (76) */
    u8 model_ctrl[0x20];      /* +0x50..+0x6f (80) */
    VecFx32 sw_pos;           /* +0x70..+0x7b (112) */
    u16 sw_angle;             /* +0x7c (124) */
    u16 sw_pad_7e;            /* +0x7e */
    int sw_id;                /* +0x80 (128) */
    int sw_first;             /* +0x84 (132) */
    int sw_second;            /* +0x88 (136) */
    int sw_zero;              /* +0x8c (140) */
    int sw_mode;              /* +0x90 (144) */
    int sw_zero2;             /* +0x94 (148) */
    int sw_flags;             /* +0x98 (152) */
    u16 sw_end;               /* +0x9c (156) */
    u8 pad_9e[0x8a];          /* +0x9e..+0x127 */
    u8 trig_slot_0[8];        /* +0x128 (296) */
    u8 trig_slot_1[8];        /* +0x130 (304) */
    u8 trig_slot_2[8];        /* +0x138 (312) */
    u8 trig_slot_3[8];        /* +0x140 (320) */
    int gate_flags;           /* +0x148 (328) */
    u16 gate_state_0;         /* +0x14c (332) */
    u16 gate_state_1;         /* +0x14e (334) */
} G10StageGateObj;

#define G10_DEREF_STAGE_CFG(obj)        (**(G10StageObjCfg ***)(&(obj)->meta))
#define G10_DEREF_STAGE_SETUP(obj)      (**(G10StageSetup24 **)(&(obj)->cfg_ptr))
#define G10_SETUP_KIND_BYTE(setup_var)  (((s8 *)&(setup_var))[18])
#define G10_CFG_MODE_BYTE(cfg_ptr)      (*((s8 *)(cfg_ptr) + 24))

#define G10_DoorVtableMain              DAT_020fbecc
#define G10_DoorVtableSub               DAT_020fbefc
#define G10_GateVtableMain              DAT_020fb4f8
#define G10_GateVtableSub               DAT_020fb528
#define G10_GateModelName               DAT_020fb4e4
#define G10_SwitchModelKind0            UNK_020fb438
#define G10_SwitchModelOther            UNK_020fb42c

#define G10_StageObjBaseInit            FUN_0203020c
#define G10_StageObjGetId               FUN_0203068c
#define G10_StageObjGetModelName        FUN_02030540
#define G10_StageObjGetStateHandle      FUN_02030dd0
#define G10_StageObjBindTrigger         FUN_020306e4
#define G10_StageSubInit                FUN_0209a3d4
#define G10_StageSubSetParam            FUN_0209a478
#define G10_StageModelInit              FUN_02099ec8
#define G10_StageParamsInit             FUN_020926d0
#define G10_StageParamsApply            FUN_02092700
#define G10_StageModelLoad              FUN_02044c08
#define G10_StageModelRegister          FUN_0209a33c

#define StageObj_InitDoorSwitch         FUN_020a3384
#define StageObj_InitGateMechanism      FUN_0209d0b4
#define StageObj_ConfigureSwitchVariant FUN_0209b934

extern char DAT_020fbecc[];
extern char DAT_020fbefc[];
extern char DAT_020fb4f8[];
extern char DAT_020fb528[];
extern char DAT_020fb4e4[];
extern char UNK_020fb438[];
extern char UNK_020fb42c[];
extern void FUN_0203020c(void *obj, void *input, int obj_type);
extern int FUN_0203068c(void *obj);
extern void *FUN_02030540(void *obj);
extern u8 *FUN_02030dd0(void *obj);
extern void FUN_020306e4(void *slot, void *src, int a, int b);
extern void FUN_0209a3d4(void *sub, int obj_id);
extern void FUN_0209a478(void *sub, int val);
extern void FUN_02099ec8(void *model, VecFx32 *pos, u16 angle);
extern void FUN_020926d0(G10StageTriggerParams *out, VecFx32 *pos, int angle, int id, int first, int flags);
extern void FUN_02092700(void *model, G10StageTriggerParams params);
extern void FUN_02044c08(void *model, void *name, int flag);
extern void FUN_0209a33c(void *model, int obj_id);

/* Wi-Fi Friend Pending Notice Poll (FUN_020bdf28) */
#define G10_WIFI_NOTICE_SLOTS           64
#define G10_WIFI_NOTICE_DEBOUNCE_FRAMES 1800
#define G10_WIFI_NOTICE_PRIO_HIGH       4
#define G10_WIFI_NOTICE_PRIO_LOW        3

typedef struct G10FriendProfileWords {
    u16 words[7];             /* +0x00..+0x0d */
} G10FriendProfileWords;

typedef struct G10FriendProfileTemp {
    u8 b0;                    /* +0x00 */
    u8 b1;                    /* +0x01 */
    G10FriendProfileWords words; /* +0x02..+0x0f */
    u32 tail;                 /* +0x10 */
} G10FriendProfileTemp;       /* 20 bytes */

typedef struct G10FriendNoticeSlot {
    s8 notice_kind;           /* +0x00 */
    s8 ready_flag;            /* +0x01 */
    s8 notified;              /* +0x02 */
    u8 pad_03;                /* +0x03 */
    u8 profile_b0;            /* +0x04 */
    u8 profile_b1;            /* +0x05 */
    G10FriendProfileWords words; /* +0x06..+0x13 */
    u32 reserved_14;          /* +0x14 */
} G10FriendNoticeSlot;        /* 24 bytes */

typedef struct G10WifiNoticeMgr {
    u8 pad_00[3920];          /* +0x000..+0xf4f */
    G10FriendNoticeSlot *slots; /* +0xf50 (3920) */
    u32 reserved_f54;         /* +0xf54 */
    int last_slot;            /* +0xf58 (3928) */
    s8 last_kind;             /* +0xf5c (3932) */
    u8 pad_f5d;               /* +0xf5d */
    u16 debounce_timer;       /* +0xf5e (3934) */
} G10WifiNoticeMgr;

#define G10_FriendProfileIsEmpty        FUN_020c4578
#define G10_FriendGetKeyArray           FUN_020c072c
#define G10_FriendProfileInitTemp       FUN_020c4434
#define G10_DwcGetFriendStatusData      FUN_020e2534
#define G10_WifiNoticeCopyOut           FUN_020bd57c

#define WifiFriend_PollPendingNotice    FUN_020bdf28

extern int FUN_020c4578(const void *profile);
extern G10FriendKey12 *FUN_020c072c(void);
extern void FUN_020c4434(void *temp);
extern void FUN_020e2534(const void *key, void *out_data, int *out_aux);
extern void FUN_020bd57c(void *dst, const void *src);

/* Mag / Partner Auto-Action Controller (FUN_020a909c) */
#define G10_MAG_ACTION_SLOTS            6
#define G10_MAG_HP_ALERT_THRESHOLD      10000
#define G10_MAG_PERCENT_SCALE           100

typedef struct G10MagEquipWords {
    int words[4];             /* +0x00..+0x0f */
} G10MagEquipWords;

typedef struct G10MagActionEntry {
    s8 action_id;             /* +0x00 */
    s8 rate_weight;           /* +0x01 */
    s8 action_arg;            /* +0x02 */
    s8 condition_id;          /* +0x03 */
    s8 extra;                 /* +0x04 */
} G10MagActionEntry;

typedef struct G10MagActionState {
    int reserved_00;          /* +0x00 */
    int tick_delta;           /* +0x04 */
    int timers[6];            /* +0x08..+0x1f */
    int flags[6];             /* +0x20..+0x37 */
    int pad_38[2];            /* +0x38..+0x3f */
    int state_40;             /* +0x40 */
} G10MagActionState;

typedef struct G10MagPlayerActor {
    u8 pad_00[156];           /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 */
    u8 pad_a8[172];           /* +0xa8..+0x153 */
    s16 hp_ratio;             /* +0x154 (340) */
    u8 pad_156[74];           /* +0x156..+0x19f */
    G10MagEquipWords equip;   /* +0x1a0..+0x1af (416) */
} G10MagPlayerActor;

#define G10_LocalPlayerActorPtr         DAT_02108d04
#define G10_MagCanTick                  FUN_020a91f0
#define G10_MagGetActionEntry           FUN_0204579c
#define G10_MagCheckSlotReady           FUN_020a92d4
#define G10_MagExecuteAction            FUN_020a94b0
#define G10_MagNotifyTriggered          FUN_020a8e10
#define G10_MagResetSlotTimer           FUN_020a96f0
#define G10_VfxSpawnAtPos               FUN_0204a8c4

#define MagAutoAction_Update            FUN_020a909c

extern char *DAT_02108d04;
extern int FUN_020a91f0(G10MagActionState *state);
extern int FUN_0204579c(G10MagActionEntry *out_entry, int category, int slot);
extern int FUN_020a92d4(G10MagActionState *state, int slot);
extern int FUN_020a94b0(G10MagActionState *state, int action_id, int action_arg);
extern int FUN_020a8e10(void);
extern void FUN_020a96f0(G10MagActionState *state, G10MagActionEntry *entry, int slot);
extern void FUN_0204a8c4(int kind, int effect_id, VecFx32 *pos, int arg);

#define G10_AS_MAG_PLAYER(p)            ((G10MagPlayerActor *)(char *volatile)(p))

/* Combat Attack Trigger & Item Record Builder (FUN_020b49dc, FUN_02094338) */
#define G10_ITEM_EMPTY_BYTE             255
#define G10_ITEM_ARMOR_MAX_SLOTS        4

typedef struct G10ItemRecord {
    G10ItemKey key;           /* +0x00..+0x03 */
    u32 words[3];             /* +0x04..+0x0f */
} G10ItemRecord;

#define G10_DefaultAttackVec            UNK_020f5884
#define G10_LocalAttackComboFlag        UNK_0211b274
#define G10_CombatMgrGetInstance        FUN_0204f3b8
#define G10_ActorGetWeaponRecord        FUN_020b4b30
#define G10_CombatResolveAttackKind     FUN_020b5a24
#define G10_CombatApplyAttackKind       FUN_020b5a50
#define G10_ItemHasCategoryFlag         FUN_0203a1a8
#define G10_ActorCalcAttackVec          FUN_02046724
#define G10_CombatClearTargetLock       FUN_0208092c
#define G10_ActorIsPartyMember          FUN_0204dac4
#define G10_CombatSpawnSpecialEffect    FUN_020b5200
#define G10_CombatDispatchAttack        FUN_020b4d28
#define G10_ItemSetWeaponAttr           FUN_020944ac
#define G10_ItemSetArmorAttr            FUN_02094520
#define G10_ItemSetStackCount           FUN_02084a1c

#define CombatAction_TriggerAttack      FUN_020b49dc
#define ItemRecord_BuildFromPreset      FUN_02094338

extern const VecFx32 UNK_020f5884;
extern int UNK_0211b274;
extern void *FUN_0204f3b8(void);
extern void FUN_020b4b30(void *component, G10ItemRecord *out_rec);
extern int FUN_020b5a24(void *mgr, int actor_id, G10ItemRecord *rec);
extern void FUN_020b5a50(void *mgr, int kind, void *component);
extern int FUN_0203a1a8(G10ItemKey *item, int cat_flag);
extern void FUN_02046724(VecFx32 *out_vec, int actor_id, G10ItemRecord *rec, int special);
extern void FUN_0208092c(int actor_id);
extern int FUN_0204dac4(int actor_id);
extern void FUN_020b5200(void *mgr, int actor_id, G10ItemRecord *rec, int arg, VecFx32 *vec);
extern void FUN_020b4d28(void *mgr, int actor_id, int mode, int arg2, int arg3, G10ItemRecord *rec, VecFx32 *vec);
extern void FUN_020944ac(G10ItemRecord *rec, int attr_idx, int val);
extern void FUN_02094520(G10ItemRecord *rec, int attr_idx, int val);
extern void FUN_02084a1c(G10ItemRecord *rec, int count);

/* Stage Spawn Table Builder & Multi-Target Nearest Search (FUN_0209aa0c, FUN_020b7d2c) */
#define G10_SPAWN_LIST_GROUPS           2
#define G10_SPAWN_LIST_MAX_ENTRIES      32
#define G10_SPAWN_RECORD_STRIDE         6

typedef struct G10SpawnQueryEntry {
    int offset;               /* +0x00 */
    int spawn_type;           /* +0x04 */
} G10SpawnQueryEntry;

typedef struct G10StageSpawnMgr {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    char *records;            /* +0x0c */
    int group_counts[2];      /* +0x10..+0x17 */
    u8 pad_18[0x8c];          /* +0x18..+0xa3 */
    char *spawn_data;         /* +0xa4 */
} G10StageSpawnMgr;

#define G10_StageZoneInfoPtr            DAT_02108c64
#define G10_SpawnListQuery              FUN_02051b3c
#define G10_SpawnRecordInit             FUN_0209aba8
#define G10_SpawnRecordDtor             FUN_0209ab6c
#define G10_SpawnGetEntryPtr            FUN_0209ab74
#define G10_HeapFreeBlock               FUN_020ba8b4
#define G10_HeapAllocArray              FUN_0200c2dc

#define StageSpawn_BuildEntryTable      FUN_0209aa0c
#define FieldObj_FindNearestTargets     FUN_020b7d2c

extern char *DAT_02108c64;
extern int FUN_02051b3c(void *mgr, int zone_id, int group_idx, G10SpawnQueryEntry *out_entries);
extern int FUN_0209aba8(G10StageSpawnMgr *mgr, void *entry_ptr, int spawn_type, void *dst_slot);
extern void FUN_0209ab6c(void *ptr);
extern void *FUN_0209ab74(char *spawn_data, int offset, int idx);
extern void FUN_020ba8b4(void *ptr);
#pragma thumb off
extern void *FUN_0200c2dc(int count, int elem_size, int align, void *ctor_cb, void *arg);
#pragma thumb reset
extern void FUN_0209aa0c(G10StageSpawnMgr *mgr);
extern int FUN_020b7d2c(int exclude_id, const void *origin, const int *max_dist, int *out_ids, int *out_dists, int max_count);

/* Preset Cooldown Scheduler (FUN_0209edf0) */
#define G10_PRESET_COOLDOWN_COUNT       72
#define G10_PRESET_QUEUE_SLOTS          3
#define G10_PRESET_POLL_INTERVAL        15
#define G10_PRESET_POST_WAIT_FRAMES     90
#define G10_PRESET_COOLDOWN_FRAMES      5400
#define G10_PRESET_EXEMPT_SUB_ID        21

typedef struct G10PresetEntry {
    s16 id;                   /* +0x00 */
    s16 sub;                  /* +0x02 */
} G10PresetEntry;

typedef struct G10PresetQueued {
    G10PresetEntry entry;     /* +0x00..+0x03 */
    int timer;                /* +0x04 */
} G10PresetQueued;

typedef struct G10PresetSched {
    G10PresetEntry cur;       /* +0x00..+0x03 */
    int timer;                /* +0x04 */
    int state;                /* +0x08 */
    G10PresetEntry cand[3];   /* +0x0c..+0x17 */
    G10PresetQueued queue[3]; /* +0x18..+0x2f */
    s16 *cooldowns;           /* +0x30 */
    void *ctx;                /* +0x34 */
} G10PresetSched;

#define G10_PresetMsgTable              UNK_020f4b3c
#define G10_PresetIsValid               FUN_0209ed38
#define G10_PresetCanActivate           FUN_0209f014
#define G10_PresetFindCooldownIdx       FUN_0209efa8
#define G10_AiMgrLookupEntityIdx        FUN_0209685c
#define G10_PresetCountPending          FUN_0209ef64
#define G10_PresetEnqueue               FUN_0209ecc4
#define G10_PresetClearEntry            FUN_0209ede8
#define G10_PresetCopyEntry             FUN_0209ecf0
#define G10_PresetEmitVoiceLine         FUN_02080e34

#define PresetScheduler_Tick            FUN_0209edf0

extern u8 UNK_020f4b3c[][24];
extern int FUN_0209ed38(void *entry);
extern int FUN_0209f014(void *sched, void *entry);
extern int FUN_0209efa8(void *sched, void *entry);
extern int FUN_0209685c(void *ai_mgr, int id);
extern u32 FUN_0209ef64(void *sched);
extern void FUN_0209ecc4(void *sched, void *entry);
extern void FUN_0209ede8(void *entry);
extern void FUN_0209ecf0(void *dst, void *src);
extern void FUN_02080e34(int entity_idx, int msg_id, void *ctx);

/* 2D AABB Overlap & Minimum Separation Vector (FUN_020bfa28) */
#define G10_RECT_EPSILON                4
#define G10_RECT_UNIT_FX32              4096

typedef struct G10Rect2D {
    int min_x;                /* +0x00 */
    int min_y;                /* +0x04 */
    int max_x;                /* +0x08 */
    int max_y;                /* +0x0c */
} G10Rect2D;

#define G10_Vec2DotSelf                 FUN_020bf7d8
#define G10_IntAbs                      FUN_020c1334

#define Rect2D_ComputeSeparation        FUN_020bfa28

extern int FUN_020bf7d8(G10ColPoint *vec);
extern int FUN_020c1334(int val);

/* Save Task Constructor (FUN_020c45bc) */
#define G10_CRC32_POLY_REV              0xedb88320u
#define G10_SAVE_ERR_OVERFLOW           0x68
#define G10_SAVE_ERR_LOCK_FAIL          0x65
#define G10_SAVE_STATE_ERROR            3
#define G10_SAVE_LOCK_INVALID           (-3)
#define G10_SAVE_HEADER_BYTES           0x10

#define G10_SaveVtable                  DAT_020fcb90
#define G10_SaveTaskSingleton           DAT_0211ceec
#define G10_SaveHeaderSpec              DAT_020fcb80
#define G10_MathInitCrc32Table          FUN_0205fdd8
#define G10_SaveRegisterLayout          FUN_020c4758
#define G10_OsGetLockId                 FUN_020661c4
#define G10_CardIdentifyBackup          FUN_020562c0
#define G10_SaveReadHeaderSync          FUN_020c4bfc
#define G10_SaveCheckHeader             FUN_020c472c
#define G10_SaveProbeFormat             FUN_020c45a8
#define G10_WifiSyncRelease             FUN_020c5cec

#define SaveTask_Create                 FUN_020c45bc

extern int DAT_020fcb90;
extern void *DAT_0211ceec;
extern const char DAT_020fcb80[];
extern void FUN_0205fdd8(void *table, u32 poly);
extern void FUN_020c4758(G10SaveTask *task, const void *spec, int count, u32 *io_offset);
extern int FUN_020661c4(void);
extern int FUN_020562c0(int backup_type);
extern int FUN_020c4bfc(G10SaveTask *task, int offset, void *dst, int len);
extern int FUN_020c472c(G10SaveTask *task, void *hdr_buf);
extern int FUN_020c45a8(int arg);
extern void FUN_020c5cec(int arg);

/* =========================================================================
 * Wave 4 (61..80): Mag, Shop, Traps, Nav, Photon Blast, GP Status/Reset & AI
 * ========================================================================= */

/* Mag Evolution & Feeding Filter (FUN_020a78b8, FUN_020a8c38) */
#define G10_MAG_EVOLVE_MIN_LEVEL        60
#define G10_MAG_STAGE_MASK              0xf00u
#define G10_MAG_SUB_MASK                0xe0u

typedef struct G10MagRecord {
    u32 header_00;            /* +0x00 */
    s32 stats_word;           /* +0x04 */
    s32 stage_word;           /* +0x08 */
} G10MagRecord;

#define G10_MAG_STAGE_U32(mag)          (*(u32 *)&(mag)->stage_word)

#define G10_MagGetTotalLevel            FUN_0208a094
#define G10_ItemIsCategory              FUN_0203a820
#define G10_ItemEntryHasFlag            FUN_0204edc8
#define G10_ItemLookupEntryPtr          FUN_02084638

#define Mag_TryEvolveStage3             FUN_020a78b8
#define Mag_CanFeedItem                 FUN_020a8c38

extern int FUN_0208a094(G10MagRecord *mag);
extern int FUN_0203a820(G10ItemKey *item, int category);
extern int FUN_0204edc8(void *entry, int flag);
extern void *FUN_02084638(G10ItemKey *item);

static inline int G10_ItemCheckCatByVal(G10ItemKey k, int cat)
{
    return FUN_0203a820(&k, cat);
}

static inline int G10_ItemCheckSubByVal(G10ItemKey k, int sub)
{
    return FUN_0203a1a8(&k, sub);
}

static inline void *G10_ItemGetEntryByVal(G10ItemKey k)
{
    return FUN_02084638(&k);
}

/* Shop Inventory Loader (FUN_02099620) */
#define G10_SHOP_MIN_LEVEL              1
#define G10_SHOP_MAX_LEVEL              100
#define G10_SHOP_GROUPS                 5
#define G10_SHOP_WEAPONS_PER_GROUP      3
#define G10_SHOP_ARMOR_PER_GROUP        5

typedef struct G10ShopRow8 {
    u8 *data;                 /* +0x00 */
    u8 kinds[4];              /* +0x04..+0x07 */
} G10ShopRow8;

typedef struct G10ShopRow12 {
    u8 *data;                 /* +0x00 */
    u8 kinds[8];              /* +0x04..+0x0b */
} G10ShopRow12;

typedef struct G10ShopStock {
    void *allocator;          /* +0x00 */
    int pad_04[6];            /* +0x04..+0x1b */
    G10ItemKey *weapons;      /* +0x1c */
    G10ItemKey *gear;         /* +0x20 */
    int pad_24;               /* +0x24 */
    int group_counts[5];      /* +0x28..+0x3b */
} G10ShopStock;

#define G10_ShopFreePtr                 FUN_02099498
#define G10_ItemKeyClear                FUN_02045848
#define G10_ItemKeyCopy                 FUN_02045990
#define G10_PoolFree                    FUN_020c13ec
#define G10_PoolAllocAligned            FUN_020c13c8
#define G10_RelResolveTable             FUN_020ba440

#define ShopStock_LoadForLevel          FUN_02099620

extern void FUN_02099498(void *shop, void *ptr);
extern void FUN_02045848(G10ItemKey *item);
extern void FUN_02045990(G10ItemKey *dst, G10ItemKey *src);
extern void FUN_020c13ec(void *alloc, void *ptr);
extern void *FUN_020c13c8(void *alloc, int size, int align);
extern void *FUN_020ba440(void *buf);

#define G10_READ_S16_AT(ptr, off)       (*(s16 *)((ptr) + (off)))

/* Rotating Stage Trap Sweep Arc (FUN_020a3edc) */
#define G10_TRAP_STATE_ACTIVE           2
#define G10_TRAP_STATE_COOLDOWN         3
#define G10_TRAP_FULL_CIRCLE_DEG        360
#define G10_TRAP_HALF_TURN              0x8000
#define G10_TRAP_ARM_RADIUS             0x3000
#define G10_TRAP_COOLDOWN_LIMIT         60

typedef struct G10TrapCfg {
    u8 pad_00[40];            /* +0x00..+0x27 */
    s16 pause_frames;         /* +0x28 (40) */
    s16 arc_deg;              /* +0x2a (42) */
} G10TrapCfg;

typedef struct G10StageTrapObj {
    u8 pad_00[44];            /* +0x00..+0x2b */
    u16 angle;                /* +0x2c (44) */
    u8 state;                 /* +0x2e (46) */
    u8 pad_2f[25];            /* +0x2f..+0x47 */
    G10TrapCfg *cfg;          /* +0x48 (72) */
    u8 body_76[268];          /* +0x4c..+0x157 (76..343) */
    int pivot_x;              /* +0x158 (344) */
    int pivot_y;              /* +0x15c (348) */
    int pivot_z;              /* +0x160 (352) */
    u16 pad_164;              /* +0x164 (356) */
    u16 start_angle;          /* +0x166 (358) */
    int sweep_dir;            /* +0x168 (360) */
    u16 step_speed;           /* +0x16c (364) */
    u16 pad_16e;              /* +0x16e (366) */
    int pause_timer;          /* +0x170 (368) */
    int trap_flags;           /* +0x174 (372) */
    int end_timer;            /* +0x178 (376) */
} G10StageTrapObj;

#define G10_StageIsPaused               FUN_02033704
#define G10_StageObjSetAngle            FUN_0203067c
#define G10_StageObjSetPos              FUN_02030658
#define G10_StageObjSyncTransform       FUN_020304c8
#define G10_StageModelSyncTransform     FUN_02044c34
#define G10_StageTrapUpdateBeam         FUN_02099f50
#define G10_StageObjPostTick            FUN_0203041c

#define StageTrap_UpdateSweepArc        FUN_020a3edc

extern int FUN_02033704(void);
extern void FUN_0203067c(void *obj, int angle);
extern void FUN_02030658(void *obj, VecFx32 *pos);
extern void FUN_020304c8(void *obj, VecFx32 *pos, int angle);
extern void FUN_02044c34(void *model, VecFx32 *pos, int angle);
extern void FUN_02099f50(void *model);
extern void FUN_0203041c(void *obj);

/* Enemy Obstacle Steering (FUN_020ac104) */
typedef struct G10EnemyNavActor {
    u8 pad_00[0x9c];          /* +0x000..+0x09b */
    VecFx32 pos;              /* +0x09c..+0x0a7 */
    u8 pad_a8[0x1a];          /* +0x0a8..+0x0c1 */
    u16 move_yaw;             /* +0x0c2 */
    u8 pad_c4[0x40];          /* +0x0c4..+0x103 */
    int forward_speed;        /* +0x104 */
    u8 pad_108[0x14];         /* +0x108..+0x11b */
    int push_x;               /* +0x11c */
    int push_y;               /* +0x120 */
    int push_z;               /* +0x124 */
} G10EnemyNavActor;

#define G10_FloorCheckValid             FUN_02034b8c
#define G10_NavProbeTurnAngle           FUN_020ac06c

#define EnemyNav_SteerAroundObstacle    FUN_020ac104

extern int FUN_02034b8c(VecFx32 *pos, int radius);
extern int FUN_020ac06c(void *actor, VecFx32 *pos, int yaw, int delta_yaw, u16 *out_yaw);

/* GameSpy GP Status, Callback Free, Reset, NewUser, Buddy Remove & Peer Session
 * (FUN_020c8f64, FUN_020cb890, FUN_020c9344, FUN_020cc280, FUN_020cae6c, FUN_020ce8dc) */
#define G10_GP_CDKEY_RNG_SEED           0x79707367u
#define G10_GP_PEER_SESSION_INIT        100
#define G10_GP_PEER_SESSION_CONNECTING  101
#define G10_GP_PEER_SESSION_NAT         102
#define G10_GP_PEER_SESSION_WAIT_CONN   103
#define G10_GP_PEER_SESSION_WAIT_AUTH   104
#define G10_GP_PEER_SESSION_READY       105
#define G10_GP_PEER_SESSION_CLOSED      106

#define G10_GP_PAYLOAD_PTR(d, off)      (*(void **)((d) + (off)))
#define G10_GP_PAYLOAD_ARR(d, off)      (*(void ***)((d) + (off)))
#define G10_GP_PAYLOAD_INT(d, off)      (*(int *)((d) + (off)))
#define G10_PEER_WORD_AT(addr, off)     (*(u32 *)((u32)(addr) + (off)))

#define G10_GpErrDisconnected           DAT_020fcda4
#define G10_GpErrNullStatusStr          DAT_020fce60
#define G10_GpErrNullLocStr             DAT_020fce78
#define G10_GpTagStatus                 DAT_020fce90
#define G10_GpTagSessKey                DAT_020fcdf0
#define G10_GpTagStatusStr              DAT_020fce9c
#define G10_GpTagLocStr                 DAT_020fceac
#define G10_GpTagStatusFinal            DAT_020fce18
#define G10_GpAssertCbFn                UNK_020fd570
#define G10_GpAssertCbMsg               UNK_020fd508
#define G10_GpAssertCbFile              UNK_020fd4cc
#define G10_GpAssertCbPayload           UNK_020fd590
#define G10_GpTagNewUser                DAT_020fd8dc
#define G10_GpTagEmail                  DAT_020fd8e8
#define G10_GpTagNick                   DAT_020fd8f0
#define G10_GpTagPassEnc                DAT_020fd8f8
#define G10_GpTagProductId              DAT_020fd88c
#define G10_GpTagGameName               DAT_020fd898
#define G10_GpGameNameStr               DAT_0211cfc8
#define G10_GpTagNamespaceId            DAT_020fd8a4
#define G10_GpTagUniquenick             DAT_020fd82c
#define G10_GpTagCdKeyEnc               DAT_020fd908
#define G10_GpTagPartnerId              DAT_020fd860
#define G10_GpTagNewUserId              DAT_020fd8cc
#define G10_GpErrBuddyNotFound          UNK_020fd244
#define G10_GpTagDelBuddy               UNK_020fd284
#define G10_GpTagDelSessKey             UNK_020fd0d4
#define G10_GpTagDelProfileId           UNK_020fd290
#define G10_GpTagDelFinal               UNK_020fd0f8
#define G10_GpAssertBuddyIdx            UNK_020fd2a0
#define G10_GpAssertBuddyMsg            UNK_020fd2ac
#define G10_GpAssertBuddyFile           UNK_020fd0b8
#define G10_GpAssertBuddyCount          UNK_020fd2b8
#define G10_GpErrPeerProfileMissing     DAT_020fde7c
#define G10_GpErrPeerAuthRetryMax       DAT_020fdec8
#define G10_GpErrPeerAuthBadResp        DAT_020fdef4

#define G10_GpFreeProfileTable          FUN_020ce110
#define G10_GpInitProfileTable          FUN_020ce0dc
#define G10_GpDestroyConn               FUN_020c92e4
#define G10_GpBuddyResetCb              FUN_020c9334
#define G10_GpEncryptPassword           FUN_020d1b84
#define G10_GsSeedRng                   FUN_020c78b8
#define G10_GsRandRange                 FUN_020c78d4
#define G10_GsBase64Encode              FUN_020c7af0
#define G10_GpProfileIsEmpty            FUN_020cfa00
#define G10_GpProfileRemove             FUN_020cf8a0
#define G10_DArrayFree                  FUN_020c6de0
#define G10_GpBuddyReindexCb            FUN_020cae44

#define GpConn_SetStatus                FUN_020c8f64
#define GpCallback_InvokeAndFree        FUN_020cb890
#define GpConn_Reset                    FUN_020c9344
#define GpConn_SendNewUser              FUN_020cc280
#define GpBuddy_RemoveProfile           FUN_020cae6c
#define GpPeer_UpdateSession            FUN_020ce8dc

extern const char DAT_020fcda4[], DAT_020fce60[], DAT_020fce78[];
extern const char DAT_020fce90[], DAT_020fcdf0[], DAT_020fce9c[], DAT_020fceac[], DAT_020fce18[];
extern const char UNK_020fd570[], UNK_020fd508[], UNK_020fd4cc[], UNK_020fd590[];
extern const char DAT_020fd8dc[], DAT_020fd8e8[], DAT_020fd8f0[], DAT_020fd8f8[];
extern const char DAT_020fd88c[], DAT_020fd898[], DAT_0211cfc8[], DAT_020fd8a4[], DAT_020fd82c[];
extern const char DAT_020fd908[], DAT_020fd860[], DAT_020fd8cc[];
extern const char UNK_020fd244[], UNK_020fd284[], UNK_020fd0d4[], UNK_020fd290[], UNK_020fd0f8[];
extern const char UNK_020fd2a0[], UNK_020fd2ac[], UNK_020fd0b8[], UNK_020fd2b8[];
extern const char DAT_020fde7c[], DAT_020fdec8[], DAT_020fdef4[];
extern void FUN_020ce110(G10GpConn *conn);
extern int FUN_020ce0dc(G10GpConnInner **inner_ptr);
extern void FUN_020c92e4(G10GpConnInner **inner_ptr);
extern int FUN_020c9334(G10GpConn *conn, void *profile, void *arg);
extern void FUN_020d1b84(const char *plain, char *out_enc);
extern void FUN_020c78b8(u32 seed);
extern u32 FUN_020c78d4(u32 lo, u32 hi);
extern void FUN_020c7af0(const char *src, char *dst, int len, int variant);
extern int FUN_020cfa00(void *profile);
extern void FUN_020cf8a0(void *conn, void *profile);
extern void FUN_020c6de0(void *darray);
extern void FUN_020cae44(void);
extern int FUN_020cae6c(void *conn, int profile_id, int send_del);

/* Photon Blast Effect Actor & Joint VFX (FUN_020b100c, FUN_020b1210, FUN_020b15bc) */
#define G10_PB_VFX_DURATION             0xbb8000
#define G10_PB_SCALE_ONE                4096
#define G10_PB_VFX_SLOT(pb, idx)        (((int *)&(pb)->vfx_0)[(idx)])

typedef struct G10Mat3x3 {
    int m[9];                 /* +0x00..+0x23 */
} G10Mat3x3;

typedef struct G10PbModelObj {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    u32 render_flags;         /* +0x18 (24) */
    u8 pad_1c[0xd0];          /* +0x1c..+0xeb */
    u32 anim_state;           /* +0xec (236) */
} G10PbModelObj;

typedef struct G10PbAttachedVfx {
    u8 pad_00[0x48];          /* +0x00..+0x47 */
    int lifetime;             /* +0x48 */
    u8 pad_4c[0x10];          /* +0x4c..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 */
    u8 pad_68[0x08];          /* +0x68..+0x6f */
    G10Mat3x3 rot;            /* +0x70..+0x93 */
} G10PbAttachedVfx;

typedef struct G10PhotonBlast {
    void *vtable;             /* +0x00 */
    u8 pad_04[8];             /* +0x04..+0x0b */
    void *type_tag;           /* +0x0c (12) */
    u8 pad_10[16];            /* +0x10..+0x1f */
    G10PbModelObj *model;     /* +0x20 (32) */
    int reserved_24;          /* +0x24 (36) */
    u16 slot_id_a;            /* +0x28 (40) */
    u16 slot_id_b;            /* +0x2a (42) */
    int owner_id;             /* +0x2c (44) */
    u8 party_slot;            /* +0x30 (48) */
    u8 sub_flag;              /* +0x31 (49) */
    u8 pad_32[2];             /* +0x32..+0x33 (50) */
    VecFx32 pos;              /* +0x34..+0x3f (52..63) */
    VecFx32 prev_pos;         /* +0x40..+0x4b (64..75) */
    VecFx32 joint_pos;        /* +0x4c..+0x57 (76..87) */
    u16 yaw;                  /* +0x58 (88) */
    u16 pitch;                /* +0x5a (90) */
    s16 blast_kind;           /* +0x5c (92) */
    s16 power_val;            /* +0x5e (94) */
    int move_speed;           /* +0x60 (96) */
    int scale_x;              /* +0x64 (100) */
    int scale_y;              /* +0x68 (104) */
    int reserved_6c;          /* +0x6c (108) */
    u32 pb_state;             /* +0x70 (112) */
    u16 frame_timer;          /* +0x74 (116) */
    u16 active_delay;         /* +0x76 (118) */
    u16 phase_aux;            /* +0x78 (120) */
    u16 max_lifetime;         /* +0x7a (122) */
    G10PbAttachedVfx *vfx_0;  /* +0x7c (124) */
    G10PbAttachedVfx *vfx_6;  /* +0x80 (128) */
    G10PbAttachedVfx *vfx_4;  /* +0x84 (132) */
    int reserved_88;          /* +0x88 (136) */
    int reserved_8c;          /* +0x8c (140) */
    int reserved_90;          /* +0x90 (144) */
    int reserved_94;          /* +0x94 (148) */
    u8 pad_98[88];            /* +0x98..+0xef */
    int active_target;        /* +0xf0 (240) */
    int target_ids[8];        /* +0xf4..+0x113 (244..275) */
    int tail_114;             /* +0x114 (276) */
    int tail_118;             /* +0x118 (280) */
} G10PhotonBlast;

typedef void (*G10CameraZoomFn)(void *camera, int dist);

typedef struct G10CameraVtable {
    u8 pad_00[0x20];          /* +0x00..+0x1f */
    G10CameraZoomFn set_zoom; /* +0x20 (32) */
} G10CameraVtable;

typedef struct G10CameraObj {
    G10CameraVtable *vtable;  /* +0x00 */
    u8 params[0x14];          /* +0x04..+0x17 */
    VecFx32 eye;              /* +0x18..+0x23 */
    VecFx32 target;           /* +0x24..+0x2f */
} G10CameraObj;

typedef struct G10CameraMgr {
    u8 pad_00[0x40];          /* +0x00..+0x3f */
    G10CameraObj *cameras[9]; /* +0x40..+0x63 */
    int active_idx;           /* +0x64 (100) */
} G10CameraMgr;

#define G10_PbMgrUnk                    UNK_02108d08
#define G10_PbMgrDat                    DAT_02108d08
#define G10_PbTypeTag                   UNK_020fc620
#define G10_PbVtable                    UNK_020fc654
#define G10_CamMgrUnk                   UNK_02108c84
#define G10_CamMgrDat                   DAT_02108c84
#define G10_PbBaseCtor                  FUN_020b9cb0
#define G10_PbConfigureKind             FUN_020b0cc8
#define G10_PbMgrRegister               FUN_0203efe0
#define G10_PbMgrIsReady                FUN_0203f1cc
#define G10_PbAudioReset                FUN_020c189c
#define G10_PbAudioPlay                 FUN_020c1a78
#define G10_ActorFindPlayerById         FUN_0208555c
#define G10_ActorGetRaceClass           FUN_0203b820
#define G10_PbReleaseModel              FUN_020b0b7c
#define G10_PbLoadModel                 FUN_020b0aa0
#define G10_PbModelStartAnim            FUN_0204267c
#define G10_PbModelStopAnim             FUN_020426b8
#define G10_PbQueryMemDebug             FUN_020ba8cc
#define G10_PbSpawnVfx                  FUN_020b0ee0
#define G10_PbIsIntroRunning            FUN_020b0eb4
#define G10_PbUpdateIntro               FUN_020b13e8
#define G10_PbUpdateActive              FUN_020b1504
#define G10_PbUpdateCommon              FUN_020b0bd8
#define G10_PbUpdateCollision           FUN_020b0d90
#define G10_PbVfxOnEndCb                FUN_020b1cfc
#define G10_VfxSetEndCallback           FUN_0204b3ac
#define G10_VfxStop                     FUN_020472bc
#define G10_ModelGetJointTransform      FUN_0204260c
#define G10_ModelHasRootMotion          FUN_02042460
#define G10_ModelSetPos                 FUN_0203807c
#define G10_ModelSetYaw                 FUN_020380a8
#define G10_ScreenMgrGetInstance        FUN_02090c20
#define G10_WorldToScreen2D             FUN_02090f74
#define G10_SfxPlayAtScreen             FUN_020c193c
#define G10_LocalPlayerGetId            FUN_0208546c
#define G10_ActorGetWorldPos            FUN_020866b4

#define PhotonBlast_InitActor           FUN_020b100c
#define PhotonBlast_UpdateState         FUN_020b1210
#define PhotonBlast_UpdateJointEffects  FUN_020b15bc

extern void *UNK_02108d08;
extern void *DAT_02108d08;
extern void *UNK_020fc620;
extern char UNK_020fc654[];
extern G10CameraMgr *UNK_02108c84;
extern G10CameraMgr *DAT_02108c84;
extern void FUN_020b9cb0(void *pb, void *mgr);
extern void FUN_020b0cc8(void *pb, int kind);
extern void FUN_0203efe0(void *mgr, int slot, int kind);
extern int FUN_0203f1cc(void *mgr, int slot);
extern void FUN_020c189c(int a, int owner_id);
extern void FUN_020c1a78(int sfx_id, int owner_id);
extern void *FUN_0208555c(int owner_id);
extern int FUN_0203b820(void *actor);
extern void FUN_020b0b7c(void *pb);
extern void FUN_020b0aa0(void *pb);
extern void FUN_0204267c(void *model);
extern void FUN_020426b8(void *model);
extern void FUN_020ba8cc(u32 *a, u32 *b, u32 *c, u32 *d);
extern void *FUN_020b0ee0(void *pb, int vfx_id, void *pos, int scale);
extern int FUN_020b0eb4(void *pb);
extern void FUN_020b13e8(void *pb);
extern void FUN_020b1504(void *pb);
extern void FUN_020b0bd8(void *pb);
extern void FUN_020b0d90(void *pb, void *pos);
extern void FUN_020b1cfc(void *vfx, u32 idx);
extern void FUN_0204b3ac(void *vfx, void (*cb)(void *, u32), void *ctx, u32 idx);
extern void FUN_020472bc(void *vfx);
extern int FUN_0204260c(void *model, int joint_idx, void *out_mtx43, void *out_rot33);
extern int FUN_02042460(void *model, int arg);
extern void FUN_0203807c(void *model, u32 x, u32 y, u32 z);
extern void FUN_020380a8(void *model, u16 yaw);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_xy, void *screen_mgr, VecFx32 *world_pos, int arg);
extern void FUN_020c193c(int sfx_id, int chan, int x, int y, int owner_id);
extern int FUN_0208546c(void);
extern int FUN_020866b4(int actor_id, VecFx32 *out_pos);

/* Mag / Pet Follower & Manager (FUN_020b37c8, FUN_020b3258) */
#define G10_FOLLOWER_RUB_DIST_SQ        25
#define G10_FOLLOWER_RUB_TRIGGER_FRAMES 90
#define G10_FOLLOWER_SPIN_STEP          0xf00
#define G10_FOLLOWER_FALL_STEP          0x52
#define G10_FOLLOWER_FALL_MIN_Y         (-4096)
#define G10_FOLLOWER_COOLDOWN_FRAMES    60

typedef struct G10MagFollower {
    u32 reserved_00;          /* +0x00 */
    void *model;              /* +0x04 */
    u8 pad_08[0x08];          /* +0x08..+0x0f */
    VecFx32 prev_pos;         /* +0x10..+0x1b */
    VecFx32 offset_vec;       /* +0x1c..+0x27 (y at +0x20) */
    VecFx32 anchor_pos;       /* +0x28..+0x33 */
    u8 pad_34[0x10];          /* +0x34..+0x43 */
    int spin_yaw;             /* +0x44 */
    int reserved_48;          /* +0x48 */
    int move_mode;            /* +0x4c */
    s16 state;                /* +0x50 */
    s16 rub_frames;           /* +0x52 */
    u16 last_touch_x;         /* +0x54 */
    u16 last_touch_y;         /* +0x56 */
} G10MagFollower;             /* 0x58 bytes */

typedef struct G10MagFollowerMgr {
    u8 pad_00[0x34];          /* +0x00..+0x33 */
    G10MagFollower *followers;/* +0x34 */
    int count;                /* +0x38 */
    int prev_dist;            /* +0x3c */
    int dist;                 /* +0x40 */
    VecFx32 prev_pos;         /* +0x44..+0x4f */
    VecFx32 pos;              /* +0x50..+0x5b */
    int state;                /* +0x5c */
    int timer;                /* +0x60 */
} G10MagFollowerMgr;

#define G10_FollowerUpdateIdle          FUN_020b3988
#define G10_FollowerUpdateChase         FUN_020b36a0
#define G10_VecApproachTarget           FUN_020bc078
#define G10_Vec3Add                     FUN_0203647c
#define G10_FollowerSetPos              FUN_020348e4
#define G10_FollowerSetYaw              FUN_02034904
#define G10_FollowerHide                FUN_0203497c
#define G10_FxAtan2Idx                  FUN_0205c9e4
#define G10_TouchGetScreenPos           FUN_020bc26c

#define MagFollower_Update              FUN_020b37c8
#define MagFollowerMgr_Update           FUN_020b3258

extern void FUN_020b3988(G10MagFollower *flw, int started);
extern void FUN_020b36a0(G10MagFollower *flw, int started);
extern void FUN_020bc078(VecFx32 *out, VecFx32 *cur, VecFx32 *target, int *mode);
extern void FUN_0203647c(VecFx32 *out, VecFx32 *a, VecFx32 *b);
extern void FUN_020348e4(void *model, VecFx32 *pos);
extern void FUN_02034904(void *model, u16 yaw);
extern void FUN_0203497c(void *model);
extern u16 FUN_0205c9e4(int y, int x);
extern int FUN_020bc26c(u16 *out_x, u16 *out_y);
extern void FUN_020b37c8(G10MagFollower *flw, VecFx32 *target_pos, int started);

#define G10_LOCAL_PLAYER_MAG()          ((G10MagPlayerActor *)DAT_02108d04)

/* Field Actor Camera Frustum Culling (FUN_02097650) */
typedef struct G10CullActor {
    u8 pad_00[0x08];          /* +0x00..+0x07 */
    int actor_id;             /* +0x08 */
    u8 pad_0c[0x04];          /* +0x0c..+0x0f */
    s16 actor_kind;           /* +0x10 */
    u8 pad_12[0x2e];          /* +0x12..+0x3f */
    VecFx32 pos;              /* +0x40..+0x4b */
} G10CullActor;

typedef struct G10CamFrustumParams {
    int reserved_00;          /* +0x00 */
    int cos_fov;              /* +0x04 */
    int reserved_08;          /* +0x08 */
    int reserved_0c;          /* +0x0c */
    int near_plane;           /* +0x10 */
} G10CamFrustumParams;

#define G10_CullInitFlags               UNK_0211a604
#define G10_CullThreshUnk               UNK_020fb1d4
#define G10_CullThreshDat               DAT_020fb1d4
#define G10_CullThreshDefault           UNK_020fb1d8
#define G10_ActorIsVisibleKind          FUN_02098dcc
#define G10_FxMulOut                    FUN_020bc5cc

#define FieldActor_IsOutsideCameraFrustum FUN_02097650

extern u32 UNK_0211a604[];
extern int UNK_020fb1d4[];
extern int DAT_020fb1d4[];
extern int UNK_020fb1d8[];
extern int FUN_02098dcc(int actor_id, int flag);
extern void FUN_020bc5cc(int *out, int *a, int *b);

#define G10_VEC_PTR_BARRIER(ref)        ((VecFx32 *)((u64)(u32)&(ref) & 0xFFFFFFFFFFFFFFFFULL))
#define G10_VEC_PTR_VOL(ref)            ((VecFx32 *)(VecFx32 *volatile)&(ref))
#define G10_CAM_FRUSTUM_PARAMS(cam)     ((G10CamFrustumParams *)(cam)->params)

/* Ranged Combat Projectile Spawner (FUN_020b4b54) */
typedef struct G10ProjectileDesc {
    u32 header[4];            /* +0x00..+0x0f */
    int target_idx;           /* +0x10 */
    int target_val;           /* +0x14 */
    int scale;                /* +0x18 */
    u32 flags;                /* +0x1c */
    VecFx32 pos;              /* +0x20..+0x2b */
    u32 pad_2c[5];            /* +0x2c..+0x3f */
    int origin_joint;         /* +0x40 */
    int first_arg;            /* +0x44 */
    int second_arg;           /* +0x48 */
    int owner_stat;           /* +0x4c */
    int reserved_50;          /* +0x50 */
    int proj_kind;            /* +0x54 */
    int owner_id;             /* +0x58 */
    int reserved_5c;          /* +0x5c */
    int mode_id;              /* +0x60 */
} G10ProjectileDesc;

typedef struct G10ProjectileObj {
    u8 pad_00[0x130];         /* +0x000..+0x12f */
    int hit_val_b;            /* +0x130 */
    int hit_val_a;            /* +0x134 */
} G10ProjectileObj;

#define G10_ProjDescInit                FUN_0203666c
#define G10_ActorGetMuzzlePos           FUN_02046020
#define G10_ActorGetAttackStat          FUN_02046828
#define G10_ActorGetProjParam           FUN_0204630c
#define G10_ProjSpawnObject             FUN_02046d94

#define CombatRanged_SpawnProjectiles   FUN_020b4b54

extern void FUN_0203666c(void *desc);
extern void FUN_02046020(int owner, VecFx32 *out_pos, G10ItemKey *key, int alt_hand);
extern int FUN_02046828(int owner);
extern int FUN_0204630c(int owner, G10ItemKey *key);
extern G10ProjectileObj *FUN_02046d94(void *desc, int category, int proj_param);

/* Wi-Fi Session Manager Constructor (FUN_020bced4) */
#define G10_WIFI_DWC_HEAP_SIZE          240640
#define G10_WIFI_TEMP_BUF_SIZE          1792
#define G10_WIFI_TEMP_BUF_ALIGN         32

typedef struct G10WifiSessionMgr {
    void *vtable;             /* +0x000 */
    int init_flags;           /* +0x004 */
    u8 pad_08[20];            /* +0x008..+0x01b */
    s8 state_1c;              /* +0x01c (28) */
    s8 sub_state_1d;          /* +0x01d (29) */
    u8 pad_1e[2];             /* +0x01e..+0x01f */
    int send_queues[4];       /* +0x020..+0x02f (32) */
    int peer_limit;           /* +0x030 (48) */
    int prime_seed;           /* +0x034 (52) */
    int recv_bufs[4];         /* +0x038..+0x047 (56) */
    int reserved_48;          /* +0x048 (72) */
    int reserved_4c;          /* +0x04c (76) */
    int reserved_50;          /* +0x050 (80) */
    u8 area_84[3600];         /* +0x054..+0xe63 (84..3683) */
    u8 area_3684[100];        /* +0xe64..+0xec7 (3684..3783) */
    int session_id;           /* +0xec8 (3784) */
    u8 area_3788[52];         /* +0xecc..+0xeff (3788..3839) */
    u8 local_profile[20];     /* +0xf00..+0xf13 (3840..3859) */
    int region_code;          /* +0xf14 (3860) */
    s8 mode_byte;             /* +0xf18 (3864) */
    s8 local_slot;            /* +0xf19 (3865) */
    s8 leader_slot;           /* +0xf1a (3866) */
    u8 pad_f1b;               /* +0xf1b */
    int status_3868;          /* +0xf1c (3868) */
    u8 pad_f20[16];           /* +0xf20..+0xf2f */
    int active_flag;          /* +0xf30 (3888) */
    int dwc_init_res;         /* +0xf34 (3892) */
    void *dwc_heap;           /* +0xf38 (3896) */
    int mtu_limit;            /* +0xf3c (3900) */
    int key_hi;               /* +0xf40 (3904) */
    int key_lo;               /* +0xf44 (3908) */
    int key_hash;             /* +0xf48 (3912) */
    int reserved_f4c;         /* +0xf4c (3916) */
    void *notice_slots;       /* +0xf50 (3920) */
    int hash_seed;            /* +0xf54 (3924) */
    int last_notice_slot;     /* +0xf58 (3928) */
    s8 last_notice_kind;      /* +0xf5c (3932) */
    u8 pad_f5d;               /* +0xf5d */
    s16 debounce_timer;       /* +0xf5e (3934) */
    int reserved_f60;         /* +0xf60 (3936) */
} G10WifiSessionMgr;

#define G10_WifiMgrVtable               UNK_020fc9f4
#define G10_WifiMgrGlobalSlots          UNK_0211b3bc
#define G10_WifiBaseCtor                FUN_020bcdb4
#define G10_WifiHeapCreate              FUN_020c133c
#define G10_WifiNoticeSlotCtor          FUN_020bceb4
#define G10_WifiFeatureCheckA           FUN_020bce84
#define G10_WifiFeatureCheckB           FUN_020bce98
#define G10_DwcInitWork                 FUN_020dd154
#define G10_WifiAllocCallback           FUN_020bd2d4
#define G10_WifiFreeCallback            FUN_020bd2fc
#define G10_DwcSetMemFunc               FUN_020e05a0
#define G10_WifiPostInitHook            FUN_020be3a8
#define G10_WifiResetNoticeSlots        FUN_020bd1e8
#define G10_FriendCacheInit             FUN_020c0c18

#define WifiSessionMgr_Create           FUN_020bced4

extern char UNK_020fc9f4[];
extern void *UNK_0211b3bc[];
extern void *FUN_020bcdb4(void *mgr);
extern void *FUN_020c133c(void *heap_obj, u32 size);
extern void *FUN_020bceb4(void *slot);
extern int FUN_020bce84(void *arg);
extern int FUN_020bce98(void *arg);
extern int FUN_020dd154(void *buf);
extern void *FUN_020bd2d4(void *alloc, u32 size, int align);
extern void FUN_020bd2fc(void *alloc, void *ptr);
extern void FUN_020e05a0(void *(*alloc_fn)(void *, u32, int), void (*free_fn)(void *, void *));
extern void FUN_020be3a8(void);
extern void FUN_020bd1e8(void *mgr);
extern void FUN_020c0c18(void);

/* Party AI Manager Tick (FUN_02097de8) */
#define G10_PARTY_TRAIL_CAP             4
#define G10_PARTY_TRAIL_DIST_SQ         16384
#define G10_PARTY_AI_SLOTS              5
#define G10_PARTY_AI_REFRESH_PERIOD     10

typedef struct G10PartyAiMgr {
    int slot_active[5];       /* +0x00..+0x13 (0..19) */
    void *slot_ai[5];         /* +0x14..+0x27 (20..39) */
    u8 pad_28[68];            /* +0x28..+0x6b (40..107) */
    int pending_cmd;          /* +0x6c (108) */
    s16 refresh_timer;        /* +0x70 (112) */
    s16 trail_tick;           /* +0x72 (114) */
    s16 trail_epoch;          /* +0x74 (116) */
    s16 cmd_timer;            /* +0x76 (118) */
    u8 target_cache[120];     /* +0x78..+0xef (120..239) */
    int trail_head;           /* +0xf0 (240) */
    int trail_count;          /* +0xf4 (244) */
    VecFx32 trail_pts[4];     /* +0xf8..+0x127 (248..295) */
    G10PresetSched *preset_sched; /* +0x128 (296) */
} G10PartyAiMgr;

#define G10_PartyAiApplyCommand         FUN_02097fd0
#define G10_PartyTargetCacheBegin       FUN_0209c5cc
#define G10_PartySlotRefresh            FUN_02096fa4
#define G10_PartySlotTick               FUN_02096da4
#define G10_PartyTargetCacheEnd         FUN_0209c6b8

#define PartyAiMgr_Update               FUN_02097de8

extern void FUN_02097fd0(G10PartyAiMgr *mgr, int cmd);
extern void FUN_0209c5cc(void *cache);
extern void FUN_02096fa4(void *ai_slot);
extern void FUN_02096da4(void *ai_slot);
extern void FUN_0209c6b8(void *cache);
extern void FUN_0209edf0(G10PresetSched *sched);

/* =========================================================================
 * Wave 5A (81..90): Stage Breakables, PB Spin/Ascent, 3D->2D, Touch UI & GP
 * ========================================================================= */

/* Stage Breakable Crate Object & Events (FUN_020a2d2c, FUN_020a29b0) */
#define G10_STAGE_TYPE_BREAKABLE        33

typedef struct G10BreakableCfg {
    u8 trig_0[8];             /* +0x00..+0x07 */
    u8 trig_1[8];             /* +0x08..+0x0f */
    s8 sub_param;             /* +0x10 (16) */
    s8 variant_type;          /* +0x11 (17) */
    s8 hits_needed;           /* +0x12 (18) */
} G10BreakableCfg;

typedef struct G10BreakableObj {
    void *vtable;             /* +0x00 */
    G10BreakableCfg **cfg_ptr;/* +0x04 */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 (28) */
    u32 reserved_28;          /* +0x28 */
    u16 angle;                /* +0x2c (44) */
    u16 pad_2e;               /* +0x2e */
    void *sub_vtable;         /* +0x30 (48) */
    int sub_flags;            /* +0x34 (52) */
    u32 reserved_38;          /* +0x38 */
    s16 timer_a;              /* +0x3c (60) */
    s16 timer_b;              /* +0x3e (62) */
    u32 reserved_40;          /* +0x40 */
    int variant_val;          /* +0x44 (68) */
    G10BreakableCfg *cfg;     /* +0x48 (72) */
    u8 *state_ptr;            /* +0x4c (76) */
    u8 trig_0[8];             /* +0x50 (80) */
    u8 trig_1[8];             /* +0x58 (88) */
    u8 model_ctrl[0xd8];      /* +0x60..+0x137 (96..311) */
    int sync_flags;           /* +0x138 (312) */
    int slot_vals[4];         /* +0x13c..+0x14b (316..331) */
    int hit_counter;          /* +0x14c (332) */
    VecFx32 slot_vecs[4];     /* +0x150..+0x17f (336..383) */
    s8 max_hits;              /* +0x180 (384) */
    s8 broken_flag;           /* +0x181 (385) */
    u8 pad_182[2];            /* +0x182..+0x183 */
    int difficulty_hp;        /* +0x184 (388) */
} G10BreakableObj;

typedef struct G10DebrisEffectDesc {
    u8 pad_00[32];            /* +0x00..+0x1f */
    VecFx32 pos;              /* +0x20..+0x2b (32) */
    VecFx32 scale;            /* +0x2c..+0x37 (44) */
    u32 reserved_38;          /* +0x38 */
    s16 yaw;                  /* +0x3c (60) */
    u16 pad_3e;               /* +0x3e */
    u8 pad_40[20];            /* +0x40..+0x53 */
    int effect_id;            /* +0x54 (84) */
    u8 pad_58[12];            /* +0x58..+0x63 */
} G10DebrisEffectDesc;        /* 100 bytes */

#define G10_BreakableAnimName           DAT_020fbe4c
#define G10_LcgStateDat                 DAT_0211c844
#define G10_BreakableVtableMain         DAT_020fbe6c
#define G10_BreakableVtableSub          DAT_020fbe9c
#define G10_BreakableModelName          DAT_020fbe58
#define G10_DifficultyTable             DAT_0211a3c4
#define G10_LcgRandBound                FUN_020a2f34
#define G10_StageObjReadCode            FUN_02030da8
#define G10_BreakableBuildPacket        FUN_020a2978
#define G10_NetQueueStagePacket         FUN_020bce3c
#define G10_StageObjPlayAnim            FUN_020304b8
#define G10_StagePlayPosSfx             FUN_02033658
#define G10_BreakableClearState         FUN_020a3218
#define G10_ZoneGetPeerCount            FUN_02085750
#define G10_ZoneHasLocalPlayer          FUN_020857fc

#define StageBreakable_OnEvent          FUN_020a2d2c
#define StageBreakable_Init             FUN_020a29b0

extern char DAT_020fbe4c[];
extern char DAT_0211c844[];
extern int DAT_020fbe6c[];
extern int DAT_020fbe9c[];
extern int DAT_020fbe58[];
extern s8 DAT_0211a3c4[];
extern u32 FUN_020a2f34(void *lcg, u32 bound);
extern void FUN_02030da8(void *out_code, void *obj);
extern void FUN_020a2978(void *out_pkt, void *code, int obj_id, int cmd);
extern void FUN_020bce3c(void *pkt);
extern void FUN_020304b8(void *obj, void *anim_name);
extern void FUN_02033658(int bank, int sfx_id, VecFx32 *pos);
extern void FUN_020a3218(void *obj);
extern int FUN_02085750(void *zone_group);
extern int FUN_020857fc(void *zone_group, int player_id);

/* Photon Blast Spin Attack & Ascent (FUN_020b18c0, FUN_020b1ac8) */
#define G10_PbSpinParams                DAT_020fc620
#define G10_ActorGetPartyRole           FUN_020855bc
#define G10_PbApplySpinBuff             FUN_020b1d10
#define G10_ActorSetWorldPos            FUN_02038000
#define G10_ActorApplyAreaEffect        FUN_0204e0d8
#define G10_PbSpawnAscentVfx            FUN_020b0f2c
#define G10_PbApplyBuffFinish           FUN_020b1df0

#define PhotonBlast_UpdateSpinAttack    FUN_020b18c0
#define PhotonBlast_UpdateAscent        FUN_020b1ac8

extern const int DAT_020fc620[];
extern int FUN_020855bc(int owner_id);
extern void FUN_020b1d10(void *pb, int owner_id, int amount);
extern void FUN_02038000(void *actor, int x, int y, int z);
extern void FUN_0204e0d8(int owner_id, int effect_type, int power, u32 radius);
extern void FUN_020b0f2c(void *pb, int vfx_id, VecFx32 *pos);
extern void FUN_020b1df0(void *pb);

#define G10_PB_PLAY_SFX(pb, sfx_id, vol) do { \
    VecFx32 _pos; \
    s16 _xy[2]; \
    vec3_copy(&_pos, &(pb)->pos); \
    G10_WorldToScreen2D(_xy, G10_ScreenMgrGetInstance(), &_pos, 0); \
    G10_SfxPlayAtScreen((sfx_id), (vol), _xy[0], _xy[1], (pb)->owner_id); \
} while (0)

/* GameSpy GP Profile Info Expansion, KV Serialization & Transport Init
 * (FUN_020ccd44, FUN_020ce250, FUN_020cbb28) */
#define G10_GP_PORT_SCAN_START          0x1964
#define G10_GP_PORT_SCAN_END            0x19c8
#define G10_GP_LOGIN_PORT_BE            0xcc74

typedef struct G10GpCachedProfile {
    const char *nick;         /* +0x00 */
    const char *uniquenick;   /* +0x04 */
    const char *email;        /* +0x08 */
    const char *firstname;    /* +0x0c */
    const char *lastname;     /* +0x10 */
    const char *homepage;     /* +0x14 */
    u32 icquin;               /* +0x18 */
    char zipcode[11];         /* +0x1c..+0x26 */
    char countrycode[3];      /* +0x27..+0x29 */
    u16 pad_2a;               /* +0x2a */
    u32 longitude;            /* +0x2c */
    u32 latitude;             /* +0x30 */
    char place[128];          /* +0x34..+0xb3 */
    u32 birthday;             /* +0xb4 */
    u32 birthmonth;           /* +0xb8 */
    u32 birthyear;            /* +0xbc */
    u32 sex;                  /* +0xc0 */
    u32 publicmask;           /* +0xc4 */
    const char *aimname;      /* +0xc8 */
    u32 pic;                  /* +0xcc */
    u32 occupationid;         /* +0xd0 */
    u32 industryid;           /* +0xd4 */
    u32 incomeid;             /* +0xd8 */
    u32 marriedid;            /* +0xdc */
    u32 connectionid;         /* +0xe0 */
    u32 zipcode_ext;          /* +0xe4 */
    u32 reserved_e8;          /* +0xe8 */
    u32 reserved_ec;          /* +0xec */
} G10GpCachedProfile;

typedef struct G10GpExpandedInfo {
    u32 result;               /* +0x000 */
    u32 profile_id;           /* +0x004 */
    char nick[31];            /* +0x008..+0x026 */
    char uniquenick[21];      /* +0x027..+0x03b */
    char email[51];           /* +0x03c..+0x06e */
    char firstname[31];       /* +0x06f..+0x08d */
    char lastname[31];        /* +0x08e..+0x0ac */
    char homepage[76];        /* +0x0ad..+0x0f8 */
    u8 pad_f9[3];             /* +0x0f9..+0x0fb */
    u32 icquin;               /* +0x0fc */
    char zipcode[11];         /* +0x100..+0x10a */
    char countrycode[3];      /* +0x10b..+0x10d */
    u16 pad_10e;              /* +0x10e */
    u32 longitude;            /* +0x110 */
    u32 latitude;             /* +0x114 */
    char place[128];          /* +0x118..+0x197 */
    u32 birthday;             /* +0x198 */
    u32 birthmonth;           /* +0x19c */
    u32 birthyear;            /* +0x1a0 */
    u32 sex;                  /* +0x1a4 */
    u32 publicmask;           /* +0x1a8 */
    char aimname[51];         /* +0x1ac..+0x1de */
    u8 pad_1df;               /* +0x1df */
    u32 pic;                  /* +0x1e0 */
    u32 occupationid;         /* +0x1e4 */
    u32 industryid;           /* +0x1e8 */
    u32 incomeid;             /* +0x1ec */
    u32 marriedid;            /* +0x1f0 */
    u32 connectionid;         /* +0x1f4 */
    u32 zipcode_ext;          /* +0x1f8 */
    u32 reserved_1fc;         /* +0x1fc */
    u32 reserved_200;         /* +0x200 */
} G10GpExpandedInfo;

typedef struct G10GpKvPair {
    const char *key;          /* +0x00 */
    const char *value;        /* +0x04 */
} G10GpKvPair;

#define G10_B64_ENCODED_LEN(len) \
    (((len) % 3) ? ((4 - ((len) % 3)) + (((len) * 4) / 3)) : (((len) * 4) / 3))

#define G10_StrCat                      FUN_02003da4
#define G10_Gt2IsStarted                FUN_020c830c
#define G10_Gt2GetBoundPort             FUN_020c86b0
#define G10_Gt2RegisterPeer             FUN_020c86c4
#define G10_SockInetAddr                FUN_020c7590
#define G10_GpPeerOnConnectCb           FUN_020cf4a4
#define G10_GpPeerOnCloseCb             FUN_020cf3ec
#define G10_GpPeerOnPingCb              FUN_020cf4c4
#define G10_GpKvHeaderFmt               DAT_020fdda0
#define G10_GpErrOutOfMemKv             DAT_020fdd68
#define G10_GpKvDelim                   DAT_020fddac
#define G10_GpDefaultCookie             DAT_020fd644
#define G10_GpErrGt2Init                DAT_020fd650
#define G10_GpErrGt2Register            DAT_020fd678
#define G10_GpErrCmSockCreate           DAT_020fd6a4
#define G10_GpErrCmSockNonBlock         DAT_020fd6cc
#define G10_GpCmHostName                DAT_020fd5c4
#define G10_GpErrCmDnsLookup            DAT_020fd700
#define G10_GpAssertCmAddr              DAT_020fd734
#define G10_GpAssertCmMsg               DAT_020fd754
#define G10_GpAssertCmFile              DAT_020fd5a4
#define G10_GpErrCmConnect              DAT_020fd764

#define GpProfile_ExpandCachedInfo      FUN_020ccd44
#define GpStatus_SerializeKeyValues     FUN_020ce250
#define GpConn_StartTransport           FUN_020cbb28

extern char *FUN_02003da4(char *dst, const char *src);
extern int FUN_020c830c(void);
extern u16 FUN_020c86b0(void);
extern int FUN_020c86c4(void *cookie_a, void *cookie_b, int flags, void *on_conn, void *on_close, void *on_ping, void *on_recv, void *ctx);
extern u32 FUN_020c7590(const char *host);
extern u32 *FUN_020cf4a4(u32 a, u32 b, u32 c, u32 d, void *ctx);
extern u32 *FUN_020cf3ec(u32 a, u32 b, u32 c, void *ctx);
extern void FUN_020cf4c4(void);
extern void FUN_020cf404(int ip, s16 port, const void *payload, int len, int flags, void *conn_ptr);
extern int FUN_020c8318(u16 port, int out_buf, int in_buf, int on_unrec, int on_conn, int on_closed, int on_ping, int on_recv, int on_err, int on_attempt, int user_data);
extern const char DAT_020fdda0[], DAT_020fdd68[], DAT_020fddac[];
extern const char DAT_020fd644[], DAT_020fd650[], DAT_020fd678[], DAT_020fd6a4[];
extern const char DAT_020fd6cc[], DAT_020fd5c4[], DAT_020fd700[], DAT_020fd734[];
extern const char DAT_020fd754[], DAT_020fd5a4[], DAT_020fd764[];

/* 3D World-to-Screen Projection (FUN_020b8118) */
#define G10_DS_SCREEN_MAX_Y             191
#define G10_GX_WRITE_MMIO(addr, val)    (*(volatile u32 *)(addr) = (val))
#define G10_GX_MTX_MODE_REG             0x04000444u
#define G10_GX_MTX_PUSH_REG             0x04000448u

#define G10_ProjMatrix44                DAT_02105724
#define G10_ViewMatrix43                DAT_02105768
#define G10_MtxPerspectiveCustom        FUN_0205eacc
#define G10_G2dGetViewport              FUN_02019968

#define Screen_ProjectWorldTo2D         FUN_020b8118

extern MtxFx44 DAT_02105724;
extern MtxFx43 DAT_02105768;
#pragma thumb off
extern void FUN_0205eacc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 scale, s32 flag, MtxFx44 *out);
extern void FUN_02019968(u32 *left, u32 *bottom, u32 *right, u32 *top);
#pragma thumb reset

typedef const volatile MtxFx44 *G10VolMtx44Ptr;
#define G10_AS_VOL_MTX44(ref)           ((G10VolMtx44Ptr)&(ref))
#define G10_CAM_PERSP_WORDS(cam)        ((s32 *)(cam))

static inline s32 G10_FxMul32x64c(s32 v32, s64 v64c)
{
    return (s32)((v64c * v32 + 0x80000000LL) >> 32);
}

static inline s32 G10_Mtx44DotCol(const VecFx32 *v, const volatile MtxFx44 *mat, int col)
{
    s32 acc = (s32)((((s64)v->x * mat->m[0][col] + (s64)v->y * mat->m[1][col] + (s64)v->z * mat->m[2][col]) >> 12));
    return acc + mat->m[3][col];
}

/* Touch-Screen Button & Drag Manager (FUN_020a4ce4) */
#define G10_TOUCH_DRAG_THRESHOLD        8

typedef struct G10TouchBtnEntry {
    u8 x;                     /* +0x00 */
    u8 y;                     /* +0x01 */
    u8 w;                     /* +0x02 */
    u8 h;                     /* +0x03 */
    u8 pad_04[9];             /* +0x04..+0x0c */
    u8 flags;                 /* +0x0d (13) */
    s8 release_mode;          /* +0x0e (14) */
    s8 press_sfx;             /* +0x0f (15) */
    u8 pad_10[4];             /* +0x10..+0x13 */
} G10TouchBtnEntry;           /* 20 bytes */

typedef struct G10TouchBtnMgr {
    u8 pad_00[68];            /* +0x00..+0x43 */
    int enabled;              /* +0x44 (68) */
    int reserved_48;          /* +0x48 (72) */
    G10TouchBtnEntry *entries;/* +0x4c (76) */
    int entry_count;          /* +0x50 (80) */
    u16 slot_flags[64];       /* +0x54..+0xd3 (84..211) */
    int active_idx;           /* +0xd4 (212) */
    int reserved_d8;          /* +0xd8 (216) */
    int press_x;              /* +0xdc (220) */
    int press_y;              /* +0xe0 (224) */
    int drag_src_idx;         /* +0xe4 (228) */
    int drag_dst_idx;         /* +0xe8 (232) */
    int drop_ready;           /* +0xec (236) */
    int drag_enabled;         /* +0xf0 (240) */
} G10TouchBtnMgr;

#define G10_UiIsInputBlocked            FUN_020c2e38
#define G10_TouchIsHeld                 FUN_020bc288
#define G10_TouchIsPressedAlt           FUN_020bc260
#define G10_UiCanAcceptTouch            FUN_020c4848
#define G10_TouchGetEdgePosAlt          FUN_020bc244
#define G10_TouchGetEdgePos             FUN_020bc204
#define G10_TouchBtnOnRelease           FUN_020a4c9c
#define G10_TouchBtnCancelDrag          FUN_020a4ef4
#define G10_TouchBtnSelect              FUN_020a5330

#define TouchButtonMgr_Update           FUN_020a4ce4

extern int FUN_020c2e38(void);
extern int FUN_020bc288(void);
extern int FUN_020bc260(void);
extern int FUN_020c4848(void);
extern int FUN_020bc244(u16 *out_x, u16 *out_y);
extern int FUN_020bc204(u16 *out_x, u16 *out_y);
extern void FUN_020a4c9c(G10TouchBtnMgr *mgr, G10TouchBtnEntry *entry, u16 *flags);
extern void FUN_020a4ef4(G10TouchBtnMgr *mgr);
extern void FUN_020a5330(G10TouchBtnMgr *mgr, int idx);

/* Combat Special Weapon Effect Dispatch (FUN_020b5200) */
#define G10_ActorApplySpecialStatus     FUN_0204e700
#define G10_WeaponFxCat8Mode2           FUN_020b5460
#define G10_WeaponFxCat9Mode3           FUN_020b551c
#define G10_WeaponFxCat11Mode2          FUN_020b559c
#define G10_WeaponFxCat13Mode1          FUN_020b56b4
#define G10_WeaponFxCat13Mode2          FUN_020b5718
#define G10_WeaponFxCat15Mode2          FUN_020b57d4
#define G10_WeaponFxCat15Mode3          FUN_020b588c
#define G10_DivS32Helper                FUN_0200a3a0

#define CombatSpecial_DispatchWeaponEffect FUN_020b5200

extern void FUN_0204e700(int actor_id, int status_id, int arg);
extern void FUN_020b5460(void *ctx, int actor_id, const VecFx32 *input, int divisor);
extern void FUN_020b551c(void *ctx, int actor_id, int divisor);
extern void FUN_020b559c(void *ctx, int actor_id, int divisor);
extern void FUN_020b56b4(void *ctx, int actor_id, G10ItemRecord *rec, int divisor);
extern void FUN_020b5718(void *ctx, int actor_id, const VecFx32 *input, int divisor);
extern void FUN_020b57d4(void *ctx, int actor_id, const VecFx32 *input, int divisor);
extern void FUN_020b588c(void *ctx, int actor_id, int extra, int divisor);
extern void FUN_020b5940(void *caller, int actor_id, int anim_param, const VecFx32 *input_vec, int divisor);
#pragma thumb off
extern int FUN_0200a3a0(int numer, int denom);
#pragma thumb reset

/* =========================================================================
 * Wave 5B (91..100): Circle/Rect, Friend Card, PictoChat, Stage Objs & GP
 * ========================================================================= */

/* 2D Circle-vs-AABB Separation (FUN_020bfb84) */
typedef struct G10Circle2D {
    int x;                    /* +0x00 */
    int y;                    /* +0x04 */
    int radius;               /* +0x08 */
} G10Circle2D;

#define G10_VOL_CIRCLE_X(c)             (((volatile G10Circle2D *)(c))->x)
#define G10_CircleClosestPtOnRect       FUN_020c03d0
#define G10_Vec2Copy                    FUN_02034e8c
#define G10_Vec2Normalize               FUN_020bfa04
#define G10_CircleRayIntersect          FUN_020bf584

#define CircleRect2D_ComputeSeparation  FUN_020bfb84

extern void FUN_020c03d0(G10Circle2D *circle, G10Rect2D rect, G10ColPoint *out_closest);
extern void FUN_02034e8c(G10ColPoint *dst, const void *src);
extern void FUN_020bfa04(G10ColPoint *vec);
extern void FUN_020bf584(G10Circle2D *circle, G10ColPoint *normal, G10Circle2D *corner_circle, G10ColPoint *out_pt);

/* Friend Card Status & Packed Date Renderer (FUN_020aecec) */
#define G10_GLYPH_STEP_X                0x8000
#define G10_GLYPH_DIGIT_BASE            7
#define G10_GLYPH_SLASH                 17

typedef struct G10UiIconSprite {
    u16 glyph;                /* +0x00 */
    u16 a;                    /* +0x02 */
    u16 b;                    /* +0x04 */
    u16 pad;                  /* +0x06 */
    int x;                    /* +0x08 */
    int y;                    /* +0x0c */
} G10UiIconSprite;

typedef struct G10FriendCardPanel {
    u8 pad_00[0x78];          /* +0x00..+0x77 */
    int origin_x;             /* +0x78 */
    int origin_y;             /* +0x7c */
} G10FriendCardPanel;

typedef struct G10FriendCardData {
    s8 online_flag;           /* +0x00 */
    u8 pad_01[3];             /* +0x01..+0x03 */
    u16 packed_date;          /* +0x04 (bits 9..15=year, 5..8=month, 0..4=day) */
} G10FriendCardData;

#define G10_ICON_ZERO(ptr)              vec16_zero((VecFx16 *)(ptr))
#define G10_VOL_STATUS_AT(arr, idx)     (((volatile int *)(arr))[(idx)])
#define G10_IconApplyDefaults           FUN_02090b44
#define G10_IconDraw                    FUN_020c32b4

#define FriendCard_DrawStatusAndDate    FUN_020aecec

extern void FUN_02090b44(G10UiIconSprite *icon);
extern void FUN_020c32b4(G10UiIconSprite *icon, void *renderer);

/* PictoChat / Drawing Canvas UI Controller (FUN_020a54fc) */
#define G10_PICTO_CANVAS_BUF_SIZE       4096
#define G10_PICTO_REGION_MODE           ((u8)UNK_020fc048[0])
#define G10_U16_SHIFT_R4(v)             ((u16)(v) >> 4)
#define G10_CPU_FILL_FAST(val, dst, sz) MI_CpuFillFast((void *)(val), (u32)(dst), (u32)(sz))
#define G10_PICTO_DEF_POS_PTR           ((u32 *)UNK_020f4da8)
#define G10_ROW_WORD_AT(tbl, idx)       (((u32 *)(tbl))[(idx)])

typedef struct G10PictoRow20 {
    int words[5];             /* +0x00..+0x13 */
} G10PictoRow20;

typedef struct G10PictoGlobalState {
    u8 active_slot;           /* +0x00 */
    u8 pad_01[3];             /* +0x01..+0x03 */
    void *instance;           /* +0x04 */
    u8 *pending_card;         /* +0x08 */
    u32 clear_flag;           /* +0x0c */
} G10PictoGlobalState;

typedef struct G10PictoChatUi {
    void *vtable;             /* +0x0000 */
    u8 pad_04[28];            /* +0x0004..+0x001f */
    void *sub_vtable;         /* +0x0020 (32) */
    u8 pad_24[20];            /* +0x0024..+0x0037 */
    int res_handle;           /* +0x0038 (56) */
    u32 reserved_3c;          /* +0x003c */
    u16 affine_handle;        /* +0x0040 (64) */
    u8 pad_42[42];            /* +0x0042..+0x006b */
    u8 sprite_slots[2][8];    /* +0x006c..+0x007b (108) */
    u8 pad_7c[80];            /* +0x007c..+0x00cb */
    u32 sprite_count;         /* +0x00cc (204) */
    u8 pad_d0[36];            /* +0x00d0..+0x00f3 */
    u8 draw_ctx[4];           /* +0x00f4 (244) */
    u8 card_buf[6152];        /* +0x00f8..+0x18ff (248..6399) */
    u16 cursor_x;             /* +0x1900 */
    u16 cursor_y;             /* +0x1902 */
    u32 state_1904;           /* +0x1904 */
    u32 state_1908;           /* +0x1908 */
    u32 reserved_190c;        /* +0x190c */
    void *canvas_buf;         /* +0x1910 */
    u8 stamp_ctrl[0x304];     /* +0x1914..+0x1c17 */
    u32 ui_mode;              /* +0x1c18 */
    u16 pen_icon_id;          /* +0x1c1c */
    u16 pad_1c1e;             /* +0x1c1e */
    u32 reserved_1c20;        /* +0x1c20 */
    u32 pen_pos_x;            /* +0x1c24 */
    u32 pen_pos_y;            /* +0x1c28 */
    u32 dirty_flag;           /* +0x1c2c */
    u8 closed_flag;           /* +0x1c30 */
} G10PictoChatUi;

#define G10_PictoVtableMain             UNK_020fc054
#define G10_PictoVtableSub              UNK_020fc070
#define G10_PictoGlobal                 ((G10PictoGlobalState *)UNK_0211a984)
#define G10_PictoLayoutMain             UNK_020fc14c
#define G10_PictoLayoutAlt              UNK_020fc164
#define G10_PictoPaletteSpec            UNK_020fc0e8
#define G10_PictoPaletteRows            UNK_020f4d6c
#define G10_PictoAssetAltA              UNK_020fc17c
#define G10_PictoAssetAltB              UNK_020fc194
#define G10_PictoAssetMainA             UNK_020fc1ac
#define G10_PictoAssetMainB             UNK_020fc1c4
#define G10_PictoBtnTableEdit           UNK_020f4d94
#define G10_PictoDefaultPenPos          UNK_020f4da8
#define G10_PictoBtnTableView           UNK_020fc084
#define G10_SubScreenOamMgr             UNK_0211c90c
#define G10_PictoRegionFlag             UNK_020fc048
#define G10_PictoBaseCtor               FUN_020a49e4
#define G10_PictoDrawCtxInit            FUN_020a7580
#define G10_PictoStampCtrlInit          FUN_020963b0
#define G10_PictoSetupLayout            FUN_020c2ad4
#define G10_PictoApplyPalette           FUN_020a57a0
#define G10_GfxMgrGetInstance           FUN_020c1fc8
#define G10_GfxLoadSubAsset             FUN_020c2438
#define G10_PictoRegisterButtons        FUN_020a4c3c
#define G10_PictoGetCardSlot            FUN_020a52d4
#define G10_PictoLoadCardData           FUN_02080d34
#define G10_PictoSyncPreview            FUN_020a52dc
#define G10_PictoResetBrush             FUN_0208bcf0
#define G10_PictoClearCanvas            FUN_020a75d0
#define G10_PictoDisableBtn             FUN_020a53b8
#define G10_OamRegisterAffine           FUN_02013024
#define G10_PictoInitCanvasSprite       FUN_020a5424
#define G10_PictoSetPenMode             FUN_020a5398
#define G10_PictoSelectTab              FUN_020a5fb4
#define G10_PictoStampLoad              FUN_02080d10
#define G10_PictoRefreshAll             FUN_020a5cdc

#define PictoChatUi_Create              FUN_020a54fc

extern char UNK_020fc054[], UNK_020fc070[], UNK_0211a984[], UNK_020fc14c[], UNK_020fc164[], UNK_020fc0e8[];
extern char UNK_020fc17c[], UNK_020fc194[], UNK_020fc1ac[], UNK_020fc1c4[], UNK_020f4d94[], UNK_020f4da8[];
extern char UNK_020fc084[], UNK_0211c90c[], UNK_020fc048[];
extern G10PictoRow20 UNK_020f4d6c[];
extern void FUN_020a49e4(void *ui, void *parent);
extern void FUN_020a7580(void *draw_ctx);
extern void FUN_020963b0(void *stamp_ctrl);
extern void FUN_020c2ad4(void *sub, void *layout, u32 a, u32 b, u32 c);
extern void FUN_020a57a0(void *spec, G10PictoRow20 *row);
extern void *FUN_020c1fc8(void);
extern int FUN_020c2438(void *gfx_mgr, void *asset_a, void *asset_b, u32 slot);
extern void FUN_020a4c3c(void *ui, void *btn_tbl, int count);
extern u8 *FUN_020a52d4(void *ui);
extern void FUN_02080d34(void *src_card, void *dst_buf);
extern void FUN_020a52dc(void *ui);
extern void FUN_0208bcf0(void);
extern void FUN_020a75d0(void *draw_ctx);
extern void FUN_020a53b8(void *ui, u32 btn_idx);
extern u16 FUN_02013024(void *oam_mgr, int *mtx);
extern void FUN_020a5424(void *slot, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k);
extern void FUN_020a5398(void *ui, u32 mode);
extern void FUN_020a5fb4(void *ui, int tab_idx);
extern void FUN_02080d10(void *stamp_ctrl);
extern void FUN_020a5cdc(void *ui);

/* Stage Gate Sequence, Warp Portal & Barrier Events (FUN_0209d38c, FUN_0209e424, FUN_02093634) */
#define G10_STAGE_TYPE_WARP             20

typedef struct G10GateDebrisDesc {
    u16 h0;                   /* +0x00 */
    u16 h2;                   /* +0x02 */
    u16 h4[5];                /* +0x04..+0x0d */
    u16 pad_0e;               /* +0x0e */
    int w10;                  /* +0x10 */
    int w14;                  /* +0x14 */
    int w18;                  /* +0x18 */
    int flags;                /* +0x1c */
    VecFx32 pos;              /* +0x20..+0x2b */
    VecFx32 scale;            /* +0x2c..+0x37 */
    u16 rot[4];               /* +0x38..+0x3f */
    int w40;                  /* +0x40 */
    int w44;                  /* +0x44 */
    int w48;                  /* +0x48 */
    int w4c;                  /* +0x4c */
    int w50;                  /* +0x50 */
    int effect_id;            /* +0x54 */
    int w58;                  /* +0x58 */
    int w5c;                  /* +0x5c */
    int w60;                  /* +0x60 */
} G10GateDebrisDesc;

typedef struct G10StageWarpCfg {
    u8 trig_0[8];             /* +0x00..+0x07 */
    u8 trig_1[8];             /* +0x08..+0x0f */
    u8 trig_2[8];             /* +0x10..+0x17 */
    u8 trig_3[8];             /* +0x18..+0x1f */
    s8 warp_kind_idx;         /* +0x20 (32) */
    s8 sub_param;             /* +0x21 (33) */
} G10StageWarpCfg;

typedef struct G10StageWarpObj {
    void *vtable;             /* +0x00 */
    G10StageWarpCfg **cfg_ptr;/* +0x04 */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 (28) */
    u32 reserved_28;          /* +0x28 */
    u16 angle;                /* +0x2c (44) */
    u16 pad_2e;               /* +0x2e */
    void *sub_vtable;         /* +0x30 (48) */
    u8 pad_34[16];            /* +0x34..+0x43 */
    int state_val;            /* +0x44 (68) */
    u8 model_ctrl[208];       /* +0x48..+0x117 (72..279) */
    int warp_timer;           /* +0x118 (280) */
    u32 reserved_11c;         /* +0x11c (284) */
    G10StageWarpCfg *cfg;     /* +0x120 (288) */
    u8 trig_0[8];             /* +0x124 (292) */
    u8 trig_1[8];             /* +0x12c (300) */
    u8 trig_2[8];             /* +0x134 (308) */
    u8 trig_3[8];             /* +0x13c (316) */
    int flags_324;            /* +0x144 (324) */
    u8 alt_portal[44];        /* +0x148..+0x173 (328..371) */
    VecFx32 lane_pts[4];      /* +0x174..+0x1a3 (372..419) */
    int flags_420;            /* +0x1a4 (420) */
} G10StageWarpObj;

typedef struct G10ZoneMapTable {
    u8 pad_00[36];            /* +0x00..+0x23 */
    int base_lane;            /* +0x24 (36) */
} G10ZoneMapTable;

typedef struct G10StageBarrierObj {
    u8 pad_00[28];            /* +0x00..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 (28) */
    u8 pad_28[44];            /* +0x28..+0x53 */
    int flag_84;              /* +0x54 (84) */
    u8 pad_58[8];             /* +0x58..+0x5f */
    int move_vel_y;           /* +0x60 (96) */
    int base_y;               /* +0x64 (100) */
    int drop_height;          /* +0x68 (104) */
    u32 reserved_6c;          /* +0x6c (108) */
    int move_state;           /* +0x70 (112) */
    u8 beam_ctrl[4];          /* +0x74 (116) */
} G10StageBarrierObj;

#define G10_SCREEN_MGR_FLAG_44(mgr)     (*(int *)((char *)(mgr) + 44))
#define G10_ZONE_INFO_CUR_ID(p)         (((s8 *)(p))[22])
#define G10_STAGE_PARAM_FLAG_E(p)       ((p).words[7])
#define G10_StageTriggerIsActive        FUN_02030700
#define G10_GateRandBound               FUN_0209d630
#define G10_GateBuildPacket             FUN_0209d5f8
#define G10_StageTriggerSetState        FUN_02030808
#define G10_WarpVtableMain              DAT_020fb6cc
#define G10_WarpVtableSub               DAT_020fb6fc
#define G10_MapLayoutMgrPtr             DAT_02108d64
#define G10_WarpKindMap                 DAT_020fb624
#define G10_WarpTypeConstants           DAT_020fb604
#define G10_WarpModelName               DAT_020fb618
#define G10_WarpAltNameA                DAT_020fb638
#define G10_WarpAltNameB                DAT_020fb664
#define G10_ZoneGetMapTable             FUN_02032ca0
#define G10_MapGetLanePoints            FUN_02041b2c
#define G10_MapLaneIsOpen               FUN_0208e1d4
#define G10_Vec2NormalizeFx             FUN_0208e1f4
#define G10_Vec2ScaleFx                 FUN_0208e25c
#define G10_WarpMgrGetInstance          FUN_0209f170
#define G10_WarpMgrSetKind              FUN_0209f2d0
#define G10_WarpMgrSetState             FUN_0209f3d0
#define G10_WarpInitAltPortal           FUN_0209e6c4
#define G10_BarrierRandBound            FUN_020938d0
#define G10_Vec3AddInPlace              FUN_02036848

#define StageGate_UpdateSequence        FUN_0209d38c
#define StageWarp_Init                  FUN_0209e424
#define StageBarrier_OnEvent            FUN_02093634

extern int FUN_02030700(void *trig);
extern u32 FUN_0209d630(void *lcg, u32 bound);
extern void FUN_0209d5f8(void *pkt, void *key, int val);
extern void FUN_02030808(void *trig, int a, int b);
extern u32 DAT_020fb6cc[];
extern u32 DAT_020fb6fc[];
extern void *DAT_02108d64;
extern int DAT_020fb624[];
extern int DAT_020fb604[];
extern char DAT_020fb618[];
extern char DAT_020fb638[];
extern char DAT_020fb664[];
extern G10ZoneMapTable *FUN_02032ca0(void *zone_info, int zone_id);
extern int **FUN_02041b2c(void *map_mgr);
extern int FUN_0208e1d4(G10ZoneMapTable *tbl, int lane);
extern void FUN_0208e1f4(int *vec2);
extern void FUN_0208e25c(int *vec2, int *scale);
extern void *FUN_0209f170(void);
extern void FUN_0209f2d0(void *warp_mgr, int kind);
extern void FUN_0209f3d0(void *warp_mgr, int state);
extern void FUN_0209e6c4(void *portal, char *name);
extern u32 FUN_020938d0(void *lcg, u32 bound);
extern void FUN_02036848(VecFx32 *dst, const VecFx32 *add);

/* GameSpy GP FailOp, MainSocket, SetInfoInt, KeysResponse (FUN_020ce474,
 * FUN_020c9500, FUN_020cd5c4, FUN_020caaf4) */
#define G10_BUILTIN_CLEAR(p, n)         __builtin__clear((p), (n))
#define G10_GP_KEEPALIVE_MS             120000u
#define G10_GP_PEER_OP_GET_KEYS         0x68
#define G10_GP_FAIL_ERR_DUP_LOGIN       0x201
#define G10_GP_CHECK_RET(expr)          do { int _rc = (expr); if (_rc) return _rc; } while (0)

typedef struct G10GpFailGenericArg {
    u32 result;               /* +0x00 */
} G10GpFailGenericArg;

typedef struct G10GpFailLoginArg {
    u32 result;               /* +0x00 */
    u32 profile_id;           /* +0x04 */
    u32 pad_08[6];            /* +0x08..+0x1f */
} G10GpFailLoginArg;          /* 0x20 bytes */

typedef struct G10GpFailSearchArg {
    u32 result;               /* +0x00 */
    u32 reserved_04;          /* +0x04 */
    u32 reserved_08;          /* +0x08 */
    u32 more;                 /* +0x0c */
} G10GpFailSearchArg;         /* 0x10 bytes */

typedef struct G10GpKeysArg {
    int profile_id;           /* +0x00 */
    char **keys;              /* +0x04 */
    char **values;            /* +0x08 */
    int num;                  /* +0x0c */
} G10GpKeysArg;

#define G10_GpAssertConnPtr             DAT_020fddec
#define G10_GpAssertConnDeref           DAT_020fde10
#define G10_GpAssertOpPtr               DAT_020fde24
#define G10_GpAssertFileFail            DAT_020fddc4
#define G10_GpErrOutOfMemFail           DAT_020fde38
#define G10_GpMainSendKey               DAT_020fced8
#define G10_GpErrMainSockRead           DAT_020fcedc
#define G10_GpTagFinalMain              DAT_020fcf08
#define G10_GpErrOutOfMemMsg            DAT_020fcf10
#define G10_GpTagIdSearch               DAT_020fcf20
#define G10_GpPrefixBm                  DAT_020fcf28
#define G10_GpPrefixKa                  DAT_020fcf30
#define G10_GpPrefixLt                  DAT_020fcf38
#define G10_GpPrefixBlk                 DAT_020fcf40
#define G10_GpErrServerClosed           DAT_020fcf48
#define G10_GpKeepAliveMsg              DAT_020fcf70
#define G10_GpFlushQueuedSends          FUN_020cd4b0
#define G10_GpHandleBuddyMsg            FUN_020c995c
#define G10_GpHandleBlockList           FUN_020ca330
#define G10_GpHasBlockingOps            FUN_020ce838
#define G10_GpSetInfoStrField           FUN_020cd564
#define G10_GpSetInfoBitField           FUN_020cd594
#define G10_GpPeerRemoveOp              FUN_020cf4f4
#define G10_GpReadNextKv                FUN_020d1a30
#define G10_GsStrDup                    FUN_020c77cc
#define G10_GpKvFindKey                 FUN_020ce1f4
#define G10_GpKvInsert                  FUN_020ce138
#define G10_GpKvUpdate                  FUN_020ce18c
#define G10_GpErrBuddyMissingDat        DAT_020fd244
#define G10_GpTagKeysNone               DAT_020fd240
#define G10_GpTagKeysHeader             DAT_020fd258
#define G10_GpErrKeysBadResp            DAT_020fd260
#define G10_GpKeyIcqUin                 DAT_020fdb0c
#define G10_GpKeyZipCode                DAT_020fdb24
#define G10_GpKeySex                    DAT_020fdb64
#define G10_GpKeyPic                    DAT_020fdb7c
#define G10_GpKeyOcc                    DAT_020fdb84
#define G10_GpKeyInd                    DAT_020fdb8c
#define G10_GpKeyInc                    DAT_020fdb94
#define G10_GpKeyMar                    DAT_020fdb9c
#define G10_GpKeyChc                    DAT_020fdba4
#define G10_GpKeyI1                     DAT_020fdbac
#define G10_GpErrInvalidZipCode         DAT_020fdc1c
#define G10_GpFmtDecimal                DAT_020fdc30
#define G10_GpValSexMale                DAT_020fdc34
#define G10_GpValSexFemale              DAT_020fdc38
#define G10_GpValSexPat                 DAT_020fdc3c
#define G10_GpErrInvalidSex             DAT_020fdc40
#define G10_GpKeyCpuBrandId             DAT_020fdc50
#define G10_GpKeyCpuSpeed               DAT_020fdc60
#define G10_GpKeyMemory                 DAT_020fdc6c
#define G10_GpKeyVideoCard1Ram          DAT_020fdc78
#define G10_GpKeyVideoCard2Ram          DAT_020fdc88
#define G10_GpKeyConnectionId           DAT_020fdc98
#define G10_GpKeyConnectionSpeed        DAT_020fdca8
#define G10_GpKeyHasNetwork             DAT_020fdcbc
#define G10_GpErrInvalidInfo            DAT_020fdccc

#define GpOp_ReportFailure              FUN_020ce474
#define GpConn_ProcessMainSocket        FUN_020c9500
#define GpProfile_SetInfoFieldInt       FUN_020cd5c4
#define GpPeer_HandleKeysResponse       FUN_020caaf4

extern const char DAT_020fddec[], DAT_020fddc4[], DAT_020fde10[], DAT_020fde24[], DAT_020fde38[];
extern const char DAT_020fced8[], DAT_020fcedc[], DAT_020fcf08[], DAT_020fcf10[], DAT_020fcf20[];
extern const char DAT_020fcf28[], DAT_020fcf30[], DAT_020fcf38[], DAT_020fcf40[], DAT_020fcf48[], DAT_020fcf70[];
extern const char DAT_020fdb0c[], DAT_020fdb24[], DAT_020fdb64[], DAT_020fdb7c[], DAT_020fdb84[];
extern const char DAT_020fdb8c[], DAT_020fdb94[], DAT_020fdb9c[], DAT_020fdba4[], DAT_020fdbac[];
extern const char DAT_020fdc1c[], DAT_020fdc30[], DAT_020fdc34[], DAT_020fdc38[], DAT_020fdc3c[];
extern const char DAT_020fdc40[], DAT_020fdc50[], DAT_020fdc60[], DAT_020fdc6c[], DAT_020fdc78[];
extern const char DAT_020fdc88[], DAT_020fdc98[], DAT_020fdca8[], DAT_020fdcbc[], DAT_020fdccc[];
extern const char DAT_020fd244[], DAT_020fd240[], DAT_020fd258[], DAT_020fd260[];
extern int FUN_020cd4b0(G10GpConn *conn, G10GpNetBuf *send_buf);
extern int FUN_020c995c(G10GpConn *conn, const char *msg);
extern int FUN_020ca330(G10GpConn *conn, const char *msg);
extern int FUN_020ce838(G10GpConn *conn);
extern int FUN_020cd564(void *conn, const char *key, const char *val);
extern int FUN_020cd594(void *conn, const char *key, const char *val);
extern void FUN_020cf4f4(G10GpPeerNode *peer, G10GpPeerOp *op);
extern void FUN_020d1a30(void *conn, const char *msg, int *io_idx, char *out_key, char *out_val);
extern char *FUN_020c77cc(const char *str);
extern int FUN_020ce1f4(void *conn, void *kv_tbl, char *key, int *out_exists);
extern void FUN_020ce138(void *conn, void *kv_tbl, char *key, char *val);
extern void FUN_020ce18c(void *conn, void *kv_tbl, char *key, char *val);

#ifdef __cplusplus
}

/* C++ Virtual Interface for FUN_020b7c7c */
struct G10FieldTargetInfo {
    u8 pad_00[0x2c];          /* +0x00..+0x2b */
    u32 flags;                /* +0x2c */
};

struct G10FieldTargetObj {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual int get_target_pos(int *out_pos, int *out_aux, int requester_id);
    u8 pad_04[0x0c];          /* +0x04..+0x0f */
    G10FieldTargetInfo *info; /* +0x10 */
};

#define G10_AS_FIELD_TARGET(p) ((G10FieldTargetObj *)(p))
#endif

#endif /* PSZ_GAME_V10_H */
