/* Shared types & vtable for Phantasy Star Zero Desktop Hardware 3D GPU Backends
 * (DirectX 11, DirectX 12, Vulkan, OpenGL, Metal) with automatic CPU fallback.
 */
#ifndef PSZ_GPU_TYPES_H
#define PSZ_GPU_TYPES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* User-selectable graphics backend IDs (persisted in settings.ini / prefs) */
#define PSZ_GPU_AUTO     0
#define PSZ_GPU_D3D11    1
#define PSZ_GPU_D3D12    2
#define PSZ_GPU_VULKAN   3
#define PSZ_GPU_OPENGL   4
#define PSZ_GPU_METAL    5
#define PSZ_GPU_SOFTWARE 6
#define PSZ_GPU_GLES3    7
#define PSZ_GPU_WEBGL    8

/* Texture addressing modes per axis */
#define PSZ_GPU_ADDR_CLAMP  0
#define PSZ_GPU_ADDR_REPEAT 1
#define PSZ_GPU_ADDR_MIRROR 2

/* Texture cache & draw list limits */
#define PSZ_GPU_MAX_TEX_SLOTS  1024
#define PSZ_GPU_MAX_3D_VERTS   65536u
#define PSZ_GPU_MAX_3D_BATCHES 4096u
#define PSZ_GPU_MAX_TRANS_TRIS 12288u

/* 28-byte tightly packed 3D vertex (homogeneous clip-space + UV + RGBA8888) */
typedef struct {
    float    x, y, z, w;
    float    u, v;
    uint32_t col; /* RGBA8888: R=bits 0..7, G=8..15, B=16..23, A=24..31 */
} PszGpuVert;

/* Contiguous draw call sharing texture + pipeline pass state */
typedef struct {
    int16_t  tex_slot;    /* -1 = untextured (1x1 white), 0..PSZ_GPU_MAX_TEX_SLOTS-1 */
    uint8_t  pass_mode;   /* 0 = opaque + alpha-test (discard a==0), 1 = premul alpha blend */
    uint8_t  depth_write; /* 1 = write Z buffer, 0 = read-only Z test */
    uint32_t first_vert;
    uint32_t vert_count;
} PszGpuBatch;

typedef struct {
    int  id;
    const char *name;       /* Short tag for window title / logs (e.g. "D3D11") */
    const char *label;      /* Human label for Setup UI (e.g. "DIRECTX 11") */
    const char *sdl_driver; /* Preferred SDL_HINT_RENDER_DRIVER or NULL */
    int  (*init)(void);
    void (*shutdown)(void);
    void (*upload_texture)(int slot, int w, int h, const uint32_t *rgba,
                           int addr_u, int addr_v);
    void (*clear_textures)(void);
    int  (*render_frame)(int w, int h, uint32_t clear_argb,
                         const PszGpuVert *verts, uint32_t vert_cnt,
                         const PszGpuBatch *batches, uint32_t batch_cnt,
                         uint32_t *out_argb);
} PszGpuOps;

/* Platform backend singletons (each compiled only on its supported OSes) */
#ifdef _WIN32
extern const PszGpuOps g_psz_gpu_d3d11;
extern const PszGpuOps g_psz_gpu_d3d12;
#endif
#ifdef __APPLE__
extern const PszGpuOps g_psz_gpu_metal;
#endif
#ifdef __ANDROID__
extern const PszGpuOps g_psz_gpu_gles3;
extern const PszGpuOps g_psz_gpu_vulkan;
#elif defined(__wasm__)
extern const PszGpuOps g_psz_gpu_webgl;
#else
extern const PszGpuOps g_psz_gpu_vulkan;
extern const PszGpuOps g_psz_gpu_opengl;
#endif

#ifdef __cplusplus
}
#endif

#endif /* PSZ_GPU_TYPES_H */
