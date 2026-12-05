/* Native Apple Metal Hardware 3D Backend for Phantasy Star Zero (macOS).
 *
 * Uses MTLCreateSystemDefaultDevice() with MTLPixelFormatBGRA8Unorm + MTLStorageModeShared
 * for zero-copy UMA readback on Apple Silicon, hardware depth test (Depth32Float),
 * hardware alpha-test Pass 0, and premultiplied SrcOver Pass 1.
 */
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include "psz_gpu_types.h"
#include <string.h>

static const char *k_psz_metal_msl =
    "#include <metal_stdlib>\n"
    "using namespace metal;\n"
    "struct VIn {\n"
    "    float4 pos [[attribute(0)]];\n"
    "    float2 uv  [[attribute(1)]];\n"
    "    float4 col [[attribute(2)]];\n"
    "};\n"
    "struct VOut {\n"
    "    float4 pos [[position]];\n"
    "    float2 uv;\n"
    "    float4 col;\n"
    "};\n"
    "vertex VOut psz_vs(VIn in [[stage_in]]) {\n"
    "    VOut o;\n"
    "    o.pos = float4(in.pos.x, in.pos.y, 0.5f * (in.pos.z + in.pos.w), in.pos.w);\n"
    "    o.uv  = in.uv;\n"
    "    o.col = in.col;\n"
    "    return o;\n"
    "}\n"
    "fragment float4 psz_fs(VOut in [[stage_in]],\n"
    "                       texture2d<float> tex [[texture(0)]],\n"
    "                       sampler samp [[sampler(0)]]) {\n"
    "    float4 c = tex.sample(samp, in.uv) * in.col;\n"
    "    if (c.a < 0.004f) discard_fragment();\n"
    "    return float4(c.rgb * c.a, c.a);\n"
    "}\n";

typedef struct {
    int inited;
    id<MTLDevice>              device;
    id<MTLCommandQueue>        queue;
    id<MTLRenderPipelineState> pso_opaque;
    id<MTLRenderPipelineState> pso_blend;
    id<MTLDepthStencilState>   ds_rw;
    id<MTLDepthStencilState>   ds_ro;
    id<MTLSamplerState>        samplers[9];
    id<MTLBuffer>              vbuf;
    id<MTLTexture>             color_tex;
    id<MTLTexture>             depth_tex;
    int                        rt_w;
    int                        rt_h;
    id<MTLTexture>             white_tex;
    id<MTLTexture>             tex_slots[PSZ_GPU_MAX_TEX_SLOTS];
    uint8_t                    tex_samp[PSZ_GPU_MAX_TEX_SLOTS];
} PszMetalState;

static PszMetalState s_mtl;

static MTLSamplerAddressMode mtl_addr(int m) {
    if (m == PSZ_GPU_ADDR_REPEAT) return MTLSamplerAddressModeRepeat;
    if (m == PSZ_GPU_ADDR_MIRROR) return MTLSamplerAddressModeMirrorRepeat;
    return MTLSamplerAddressModeClampToEdge;
}

static int mtl_ensure_rt(int w, int h) {
    if (s_mtl.color_tex && s_mtl.depth_tex && s_mtl.rt_w == w && s_mtl.rt_h == h) return 1;
    @autoreleasepool {
        MTLTextureDescriptor *cd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                      width:(NSUInteger)w
                                                                                     height:(NSUInteger)h
                                                                                  mipmapped:NO];
        cd.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
        cd.storageMode = MTLStorageModeShared;
        s_mtl.color_tex = [s_mtl.device newTextureWithDescriptor:cd];

        MTLTextureDescriptor *dd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float
                                                                                      width:(NSUInteger)w
                                                                                     height:(NSUInteger)h
                                                                                  mipmapped:NO];
        dd.usage = MTLTextureUsageRenderTarget;
        dd.storageMode = MTLStorageModePrivate;
        s_mtl.depth_tex = [s_mtl.device newTextureWithDescriptor:dd];
        if (!s_mtl.color_tex || !s_mtl.depth_tex) return 0;
        s_mtl.rt_w = w;
        s_mtl.rt_h = h;
    }
    return 1;
}

static void mtl_shutdown(void) {
    @autoreleasepool {
        for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) s_mtl.tex_slots[i] = nil;
        s_mtl.white_tex = nil;
        s_mtl.color_tex = nil;
        s_mtl.depth_tex = nil;
        s_mtl.vbuf = nil;
        for (int i = 0; i < 9; i++) s_mtl.samplers[i] = nil;
        s_mtl.ds_rw = nil;
        s_mtl.ds_ro = nil;
        s_mtl.pso_opaque = nil;
        s_mtl.pso_blend = nil;
        s_mtl.queue = nil;
        s_mtl.device = nil;
    }
    s_mtl.rt_w = s_mtl.rt_h = 0;
    s_mtl.inited = 0;
}

static int mtl_init(void) {
    if (s_mtl.inited) return 1;
    @autoreleasepool {
        s_mtl.device = MTLCreateSystemDefaultDevice();
        if (!s_mtl.device) return 0;
        s_mtl.queue = [s_mtl.device newCommandQueue];
        if (!s_mtl.queue) { mtl_shutdown(); return 0; }

        NSError *err = nil;
        NSString *src = [NSString stringWithUTF8String:k_psz_metal_msl];
        id<MTLLibrary> lib = [s_mtl.device newLibraryWithSource:src options:nil error:&err];
        if (!lib) { mtl_shutdown(); return 0; }

        id<MTLFunction> vfn = [lib newFunctionWithName:@"psz_vs"];
        id<MTLFunction> ffn = [lib newFunctionWithName:@"psz_fs"];
        if (!vfn || !ffn) { mtl_shutdown(); return 0; }

        MTLVertexDescriptor *vd = [[MTLVertexDescriptor alloc] init];
        vd.attributes[0].format = MTLVertexFormatFloat4;
        vd.attributes[0].offset = offsetof(PszGpuVert, x);
        vd.attributes[0].bufferIndex = 0;
        vd.attributes[1].format = MTLVertexFormatFloat2;
        vd.attributes[1].offset = offsetof(PszGpuVert, u);
        vd.attributes[1].bufferIndex = 0;
        vd.attributes[2].format = MTLVertexFormatUChar4Normalized;
        vd.attributes[2].offset = offsetof(PszGpuVert, col);
        vd.attributes[2].bufferIndex = 0;
        vd.layouts[0].stride = sizeof(PszGpuVert);
        vd.layouts[0].stepRate = 1;
        vd.layouts[0].stepFunction = MTLVertexStepFunctionPerVertex;

        MTLRenderPipelineDescriptor *pd = [[MTLRenderPipelineDescriptor alloc] init];
        pd.vertexFunction = vfn;
        pd.fragmentFunction = ffn;
        pd.vertexDescriptor = vd;
        pd.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pd.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        pd.colorAttachments[0].blendingEnabled = NO;
        s_mtl.pso_opaque = [s_mtl.device newRenderPipelineStateWithDescriptor:pd error:&err];

        pd.colorAttachments[0].blendingEnabled = YES;
        pd.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
        pd.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
        pd.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorOne;
        pd.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
        pd.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorOne;
        pd.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
        s_mtl.pso_blend = [s_mtl.device newRenderPipelineStateWithDescriptor:pd error:&err];
        if (!s_mtl.pso_opaque || !s_mtl.pso_blend) { mtl_shutdown(); return 0; }

        MTLDepthStencilDescriptor *dsd = [[MTLDepthStencilDescriptor alloc] init];
        dsd.depthCompareFunction = MTLCompareFunctionLessEqual;
        dsd.depthWriteEnabled = YES;
        s_mtl.ds_rw = [s_mtl.device newDepthStencilStateWithDescriptor:dsd];
        dsd.depthWriteEnabled = NO;
        s_mtl.ds_ro = [s_mtl.device newDepthStencilStateWithDescriptor:dsd];

        for (int u = 0; u < 3; u++) {
            for (int v = 0; v < 3; v++) {
                MTLSamplerDescriptor *sd = [[MTLSamplerDescriptor alloc] init];
                sd.minFilter = MTLSamplerMinMagFilterNearest;
                sd.magFilter = MTLSamplerMinMagFilterNearest;
                sd.sAddressMode = mtl_addr(u);
                sd.tAddressMode = mtl_addr(v);
                s_mtl.samplers[u * 3 + v] = [s_mtl.device newSamplerStateWithDescriptor:sd];
            }
        }

        s_mtl.vbuf = [s_mtl.device newBufferWithLength:(NSUInteger)(PSZ_GPU_MAX_3D_VERTS * sizeof(PszGpuVert))
                                               options:MTLResourceStorageModeShared];
        if (!s_mtl.vbuf) { mtl_shutdown(); return 0; }

        MTLTextureDescriptor *wd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                      width:1 height:1 mipmapped:NO];
        wd.storageMode = MTLStorageModeShared;
        s_mtl.white_tex = [s_mtl.device newTextureWithDescriptor:wd];
        uint32_t white = 0xffffffffu;
        [s_mtl.white_tex replaceRegion:MTLRegionMake2D(0, 0, 1, 1) mipmapLevel:0 withBytes:&white bytesPerRow:4];

        s_mtl.inited = 1;
    }
    return 1;
}

static void mtl_upload_texture(int slot, int w, int h, const uint32_t *rgba,
                               int addr_u, int addr_v) {
    if (!s_mtl.inited || slot < 0 || slot >= PSZ_GPU_MAX_TEX_SLOTS) return;
    @autoreleasepool {
        id<MTLTexture> tex = s_mtl.tex_slots[slot];
        if (!tex || (int)tex.width != w || (int)tex.height != h) {
            MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                          width:(NSUInteger)w
                                                                                         height:(NSUInteger)h
                                                                                      mipmapped:NO];
            td.storageMode = MTLStorageModeShared;
            tex = [s_mtl.device newTextureWithDescriptor:td];
            s_mtl.tex_slots[slot] = tex;
        }
        if (tex) {
            [tex replaceRegion:MTLRegionMake2D(0, 0, (NSUInteger)w, (NSUInteger)h)
                   mipmapLevel:0
                     withBytes:rgba
                   bytesPerRow:(NSUInteger)w * 4u];
        }
        int su = (addr_u >= 0 && addr_u <= 2) ? addr_u : 0;
        int sv = (addr_v >= 0 && addr_v <= 2) ? addr_v : 0;
        s_mtl.tex_samp[slot] = (uint8_t)(su * 3 + sv);
    }
}

static void mtl_clear_textures(void) {
    @autoreleasepool {
        for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
            s_mtl.tex_slots[i] = nil;
            s_mtl.tex_samp[i] = 0;
        }
    }
}

static int mtl_render_frame(int w, int h, uint32_t clear_argb,
                            const PszGpuVert *verts, uint32_t vert_cnt,
                            const PszGpuBatch *batches, uint32_t batch_cnt,
                            uint32_t *out_argb) {
    if (!s_mtl.inited || w <= 0 || h <= 0 || !out_argb) return 0;
    if (!mtl_ensure_rt(w, h)) return 0;

    @autoreleasepool {
        if (vert_cnt > 0) {
            memcpy([s_mtl.vbuf contents], verts, (size_t)vert_cnt * sizeof(PszGpuVert));
        }

        double ca = (double)(clear_argb >> 24) / 255.0;
        double cr = (double)((clear_argb >> 16) & 0xffu) / 255.0 * ca;
        double cg = (double)((clear_argb >> 8) & 0xffu)  / 255.0 * ca;
        double cb = (double)(clear_argb & 0xffu)         / 255.0 * ca;

        MTLRenderPassDescriptor *rpd = [MTLRenderPassDescriptor renderPassDescriptor];
        rpd.colorAttachments[0].texture = s_mtl.color_tex;
        rpd.colorAttachments[0].loadAction = MTLLoadActionClear;
        rpd.colorAttachments[0].storeAction = MTLStoreActionStore;
        rpd.colorAttachments[0].clearColor = MTLClearColorMake(cr, cg, cb, ca);
        rpd.depthAttachment.texture = s_mtl.depth_tex;
        rpd.depthAttachment.loadAction = MTLLoadActionClear;
        rpd.depthAttachment.storeAction = MTLStoreActionDontCare;
        rpd.depthAttachment.clearDepth = 1.0;

        id<MTLCommandBuffer> cmd = [s_mtl.queue commandBuffer];
        id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:rpd];
        if (!enc) return 0;

        MTLViewport vp = { 0.0, 0.0, (double)w, (double)h, 0.0, 1.0 };
        [enc setViewport:vp];
        [enc setCullMode:MTLCullModeNone];

        if (vert_cnt > 0 && batch_cnt > 0) {
            [enc setVertexBuffer:s_mtl.vbuf offset:0 atIndex:0];
            int cur_pass = -1, cur_dw = -1, cur_samp = -1;
            id<MTLTexture> cur_tex = nil;

            for (uint32_t bi = 0; bi < batch_cnt; bi++) {
                const PszGpuBatch *b = &batches[bi];
                if (b->vert_count == 0) continue;
                if ((int)b->pass_mode != cur_pass) {
                    cur_pass = (int)b->pass_mode;
                    [enc setRenderPipelineState:(cur_pass == 0 ? s_mtl.pso_opaque : s_mtl.pso_blend)];
                }
                if ((int)b->depth_write != cur_dw) {
                    cur_dw = (int)b->depth_write;
                    [enc setDepthStencilState:(cur_dw ? s_mtl.ds_rw : s_mtl.ds_ro)];
                }
                id<MTLTexture> tex = s_mtl.white_tex;
                int samp = 0;
                if (b->tex_slot >= 0 && b->tex_slot < PSZ_GPU_MAX_TEX_SLOTS && s_mtl.tex_slots[b->tex_slot]) {
                    tex = s_mtl.tex_slots[b->tex_slot];
                    samp = (int)s_mtl.tex_samp[b->tex_slot];
                }
                if (tex != cur_tex) {
                    cur_tex = tex;
                    [enc setFragmentTexture:tex atIndex:0];
                }
                if (samp != cur_samp) {
                    cur_samp = samp;
                    [enc setFragmentSamplerState:s_mtl.samplers[samp] atIndex:0];
                }
                [enc drawPrimitives:MTLPrimitiveTypeTriangle
                        vertexStart:(NSUInteger)b->first_vert
                        vertexCount:(NSUInteger)b->vert_count];
            }
        }

        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];

        [s_mtl.color_tex getBytes:out_argb
                      bytesPerRow:(NSUInteger)w * 4u
                       fromRegion:MTLRegionMake2D(0, 0, (NSUInteger)w, (NSUInteger)h)
                      mipmapLevel:0];
    }
    return 1;
}

const PszGpuOps g_psz_gpu_metal = {
    PSZ_GPU_METAL,
    "METAL",
    "METAL",
    "metal",
    mtl_init,
    mtl_shutdown,
    mtl_upload_texture,
    mtl_clear_textures,
    mtl_render_frame,
};
