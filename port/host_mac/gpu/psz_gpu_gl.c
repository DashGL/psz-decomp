/* OpenGL 3.2/3.3 Core Hardware 3D Backend for Phantasy Star Zero (Windows, Linux, macOS).
 *
 * Uses an isolated hidden SDL_WINDOW_OPENGL context (saving/restoring any active SDL_Renderer
 * GL context) and loads all GL3 entry points dynamically via SDL_GL_GetProcAddress — zero
 * GLEW/GLAD dependency. Renders DS 3D scenes into an offscreen FBO (RGBA8 + D24S8) with
 * hardware alpha-test Pass 0 and premultiplied SrcOver Pass 1, reading back directly as ARGB8888.
 */
#include "psz_gpu_types.h"

#include <SDL.h>
#include <SDL_opengl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef APIENTRYP
#define APIENTRYP APIENTRY *
#endif

/* Ensure GL3 constants are defined across macOS/Linux/MinGW headers */
#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif
#ifndef GL_STREAM_DRAW
#define GL_STREAM_DRAW 0x88E0
#endif
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#endif
#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#endif
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS 0x8B82
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#endif
#ifndef GL_RENDERBUFFER
#define GL_RENDERBUFFER 0x8D41
#endif
#ifndef GL_COLOR_ATTACHMENT0
#define GL_COLOR_ATTACHMENT0 0x8CE0
#endif
#ifndef GL_DEPTH_STENCIL_ATTACHMENT
#define GL_DEPTH_STENCIL_ATTACHMENT 0x821A
#endif
#ifndef GL_DEPTH24_STENCIL8
#define GL_DEPTH24_STENCIL8 0x88F0
#endif
#ifndef GL_FRAMEBUFFER_COMPLETE
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#endif
#ifndef GL_TEXTURE0
#define GL_TEXTURE0 0x84C0
#endif
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#ifndef GL_MIRRORED_REPEAT
#define GL_MIRRORED_REPEAT 0x8370
#endif
#ifndef GL_FUNC_ADD
#define GL_FUNC_ADD 0x8006
#endif
#ifndef GL_BGRA
#define GL_BGRA 0x80E1
#endif
#ifndef GL_UNSIGNED_INT_8_8_8_8_REV
#define GL_UNSIGNED_INT_8_8_8_8_REV 0x8367
#endif

typedef ptrdiff_t PszGLsizeiptr;
typedef char PszGLchar;

typedef void   (APIENTRYP PFN_glGenVertexArrays)(GLsizei, GLuint *);
typedef void   (APIENTRYP PFN_glDeleteVertexArrays)(GLsizei, const GLuint *);
typedef void   (APIENTRYP PFN_glBindVertexArray)(GLuint);
typedef void   (APIENTRYP PFN_glGenBuffers)(GLsizei, GLuint *);
typedef void   (APIENTRYP PFN_glDeleteBuffers)(GLsizei, const GLuint *);
typedef void   (APIENTRYP PFN_glBindBuffer)(GLenum, GLuint);
typedef void   (APIENTRYP PFN_glBufferData)(GLenum, PszGLsizeiptr, const void *, GLenum);
typedef void   (APIENTRYP PFN_glEnableVertexAttribArray)(GLuint);
typedef void   (APIENTRYP PFN_glVertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void *);
typedef GLuint (APIENTRYP PFN_glCreateShader)(GLenum);
typedef void   (APIENTRYP PFN_glDeleteShader)(GLuint);
typedef void   (APIENTRYP PFN_glShaderSource)(GLuint, GLsizei, const PszGLchar *const *, const GLint *);
typedef void   (APIENTRYP PFN_glCompileShader)(GLuint);
typedef void   (APIENTRYP PFN_glGetShaderiv)(GLuint, GLenum, GLint *);
typedef GLuint (APIENTRYP PFN_glCreateProgram)(void);
typedef void   (APIENTRYP PFN_glDeleteProgram)(GLuint);
typedef void   (APIENTRYP PFN_glAttachShader)(GLuint, GLuint);
typedef void   (APIENTRYP PFN_glLinkProgram)(GLuint);
typedef void   (APIENTRYP PFN_glGetProgramiv)(GLuint, GLenum, GLint *);
typedef void   (APIENTRYP PFN_glUseProgram)(GLuint);
typedef GLint  (APIENTRYP PFN_glGetUniformLocation)(GLuint, const PszGLchar *);
typedef void   (APIENTRYP PFN_glUniform1i)(GLint, GLint);
typedef void   (APIENTRYP PFN_glGenFramebuffers)(GLsizei, GLuint *);
typedef void   (APIENTRYP PFN_glDeleteFramebuffers)(GLsizei, const GLuint *);
typedef void   (APIENTRYP PFN_glBindFramebuffer)(GLenum, GLuint);
typedef void   (APIENTRYP PFN_glFramebufferTexture2D)(GLenum, GLenum, GLenum, GLuint, GLint);
typedef void   (APIENTRYP PFN_glFramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint);
typedef GLenum (APIENTRYP PFN_glCheckFramebufferStatus)(GLenum);
typedef void   (APIENTRYP PFN_glGenRenderbuffers)(GLsizei, GLuint *);
typedef void   (APIENTRYP PFN_glDeleteRenderbuffers)(GLsizei, const GLuint *);
typedef void   (APIENTRYP PFN_glBindRenderbuffer)(GLenum, GLuint);
typedef void   (APIENTRYP PFN_glRenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei);
typedef void   (APIENTRYP PFN_glActiveTexture)(GLenum);
typedef void   (APIENTRYP PFN_glBlendFuncSeparate)(GLenum, GLenum, GLenum, GLenum);
typedef void   (APIENTRYP PFN_glBlendEquation)(GLenum);

/* Core GL 1.1 functions loaded via SDL_GL_GetProcAddress so Windows/Linux need ZERO -lGL/-lopengl32 link flags! */
typedef void   (APIENTRYP PFN_glGenTextures)(GLsizei, GLuint *);
typedef void   (APIENTRYP PFN_glDeleteTextures)(GLsizei, const GLuint *);
typedef void   (APIENTRYP PFN_glBindTexture)(GLenum, GLuint);
typedef void   (APIENTRYP PFN_glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *);
typedef void   (APIENTRYP PFN_glTexParameteri)(GLenum, GLenum, GLint);
typedef void   (APIENTRYP PFN_glViewport)(GLint, GLint, GLsizei, GLsizei);
typedef void   (APIENTRYP PFN_glClearColor)(GLclampf, GLclampf, GLclampf, GLclampf);
typedef void   (APIENTRYP PFN_glClearDepth)(GLclampd);
typedef void   (APIENTRYP PFN_glClear)(GLbitfield);
typedef void   (APIENTRYP PFN_glEnable)(GLenum);
typedef void   (APIENTRYP PFN_glDisable)(GLenum);
typedef void   (APIENTRYP PFN_glDepthFunc)(GLenum);
typedef void   (APIENTRYP PFN_glDepthMask)(GLboolean);
typedef void   (APIENTRYP PFN_glDrawArrays)(GLenum, GLint, GLsizei);
typedef void   (APIENTRYP PFN_glReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *);
typedef void   (APIENTRYP PFN_glPixelStorei)(GLenum, GLint);

typedef struct {
    int inited;
    SDL_Window   *win;
    SDL_GLContext ctx;
    GLuint prog;
    GLuint vao;
    GLuint vbo;
    GLuint fbo;
    GLuint color_tex;
    GLuint depth_rb;
    int    rt_w;
    int    rt_h;
    GLuint white_tex;
    GLuint tex_ids[PSZ_GPU_MAX_TEX_SLOTS];

    /* Function pointers */
    PFN_glGenVertexArrays         GenVertexArrays;
    PFN_glDeleteVertexArrays      DeleteVertexArrays;
    PFN_glBindVertexArray         BindVertexArray;
    PFN_glGenBuffers              GenBuffers;
    PFN_glDeleteBuffers           DeleteBuffers;
    PFN_glBindBuffer              BindBuffer;
    PFN_glBufferData              BufferData;
    PFN_glEnableVertexAttribArray EnableVertexAttribArray;
    PFN_glVertexAttribPointer     VertexAttribPointer;
    PFN_glCreateShader            CreateShader;
    PFN_glDeleteShader            DeleteShader;
    PFN_glShaderSource            ShaderSource;
    PFN_glCompileShader           CompileShader;
    PFN_glGetShaderiv             GetShaderiv;
    PFN_glCreateProgram           CreateProgram;
    PFN_glDeleteProgram           DeleteProgram;
    PFN_glAttachShader            AttachShader;
    PFN_glLinkProgram             LinkProgram;
    PFN_glGetProgramiv            GetProgramiv;
    PFN_glUseProgram              UseProgram;
    PFN_glGetUniformLocation      GetUniformLocation;
    PFN_glUniform1i               Uniform1i;
    PFN_glGenFramebuffers         GenFramebuffers;
    PFN_glDeleteFramebuffers      DeleteFramebuffers;
    PFN_glBindFramebuffer         BindFramebuffer;
    PFN_glFramebufferTexture2D    FramebufferTexture2D;
    PFN_glFramebufferRenderbuffer FramebufferRenderbuffer;
    PFN_glCheckFramebufferStatus  CheckFramebufferStatus;
    PFN_glGenRenderbuffers        GenRenderbuffers;
    PFN_glDeleteRenderbuffers     DeleteRenderbuffers;
    PFN_glBindRenderbuffer        BindRenderbuffer;
    PFN_glRenderbufferStorage     RenderbufferStorage;
    PFN_glActiveTexture           ActiveTexture;
    PFN_glBlendFuncSeparate       BlendFuncSeparate;
    PFN_glBlendEquation           BlendEquation;

    PFN_glGenTextures             GenTextures;
    PFN_glDeleteTextures          DeleteTextures;
    PFN_glBindTexture             BindTexture;
    PFN_glTexImage2D              TexImage2D;
    PFN_glTexParameteri           TexParameteri;
    PFN_glViewport                Viewport;
    PFN_glClearColor              ClearColor;
    PFN_glClearDepth              ClearDepth;
    PFN_glClear                   Clear;
    PFN_glEnable                  Enable;
    PFN_glDisable                 Disable;
    PFN_glDepthFunc               DepthFunc;
    PFN_glDepthMask               DepthMask;
    PFN_glDrawArrays              DrawArrays;
    PFN_glReadPixels              ReadPixels;
    PFN_glPixelStorei             PixelStorei;
} PszGlState;

static PszGlState s_gl;

#define PSZ_GL_LOAD(fn) do { \
    s_gl.fn = (PFN_gl##fn)SDL_GL_GetProcAddress("gl" #fn); \
    if (!s_gl.fn) return 0; \
} while (0)

static int gl_load_procs(void) {
    PSZ_GL_LOAD(GenVertexArrays);
    PSZ_GL_LOAD(DeleteVertexArrays);
    PSZ_GL_LOAD(BindVertexArray);
    PSZ_GL_LOAD(GenBuffers);
    PSZ_GL_LOAD(DeleteBuffers);
    PSZ_GL_LOAD(BindBuffer);
    PSZ_GL_LOAD(BufferData);
    PSZ_GL_LOAD(EnableVertexAttribArray);
    PSZ_GL_LOAD(VertexAttribPointer);
    PSZ_GL_LOAD(CreateShader);
    PSZ_GL_LOAD(DeleteShader);
    PSZ_GL_LOAD(ShaderSource);
    PSZ_GL_LOAD(CompileShader);
    PSZ_GL_LOAD(GetShaderiv);
    PSZ_GL_LOAD(CreateProgram);
    PSZ_GL_LOAD(DeleteProgram);
    PSZ_GL_LOAD(AttachShader);
    PSZ_GL_LOAD(LinkProgram);
    PSZ_GL_LOAD(GetProgramiv);
    PSZ_GL_LOAD(UseProgram);
    PSZ_GL_LOAD(GetUniformLocation);
    PSZ_GL_LOAD(Uniform1i);
    PSZ_GL_LOAD(GenFramebuffers);
    PSZ_GL_LOAD(DeleteFramebuffers);
    PSZ_GL_LOAD(BindFramebuffer);
    PSZ_GL_LOAD(FramebufferTexture2D);
    PSZ_GL_LOAD(FramebufferRenderbuffer);
    PSZ_GL_LOAD(CheckFramebufferStatus);
    PSZ_GL_LOAD(GenRenderbuffers);
    PSZ_GL_LOAD(DeleteRenderbuffers);
    PSZ_GL_LOAD(BindRenderbuffer);
    PSZ_GL_LOAD(RenderbufferStorage);
    PSZ_GL_LOAD(ActiveTexture);
    PSZ_GL_LOAD(BlendFuncSeparate);
    PSZ_GL_LOAD(BlendEquation);

    PSZ_GL_LOAD(GenTextures);
    PSZ_GL_LOAD(DeleteTextures);
    PSZ_GL_LOAD(BindTexture);
    PSZ_GL_LOAD(TexImage2D);
    PSZ_GL_LOAD(TexParameteri);
    PSZ_GL_LOAD(Viewport);
    PSZ_GL_LOAD(ClearColor);
    PSZ_GL_LOAD(ClearDepth);
    PSZ_GL_LOAD(Clear);
    PSZ_GL_LOAD(Enable);
    PSZ_GL_LOAD(Disable);
    PSZ_GL_LOAD(DepthFunc);
    PSZ_GL_LOAD(DepthMask);
    PSZ_GL_LOAD(DrawArrays);
    PSZ_GL_LOAD(ReadPixels);
    PSZ_GL_LOAD(PixelStorei);
    return 1;
}

static GLuint gl_compile_shader(GLenum type, const char *src) {
    GLuint sh = s_gl.CreateShader(type);
    if (!sh) return 0;
    s_gl.ShaderSource(sh, 1, &src, NULL);
    s_gl.CompileShader(sh);
    GLint ok = 0;
    s_gl.GetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        s_gl.DeleteShader(sh);
        return 0;
    }
    return sh;
}

static GLint gl_wrap_mode(int addr) {
    if (addr == PSZ_GPU_ADDR_REPEAT) return GL_REPEAT;
    if (addr == PSZ_GPU_ADDR_MIRROR) return GL_MIRRORED_REPEAT;
    return GL_CLAMP_TO_EDGE;
}

static int gl_ensure_fbo(int w, int h) {
    if (s_gl.fbo && s_gl.rt_w == w && s_gl.rt_h == h) return 1;
    if (s_gl.color_tex) { s_gl.DeleteTextures(1, &s_gl.color_tex); s_gl.color_tex = 0; }
    if (s_gl.depth_rb)  { s_gl.DeleteRenderbuffers(1, &s_gl.depth_rb); s_gl.depth_rb = 0; }
    if (!s_gl.fbo)      { s_gl.GenFramebuffers(1, &s_gl.fbo); }

    s_gl.BindFramebuffer(GL_FRAMEBUFFER, s_gl.fbo);

    s_gl.GenTextures(1, &s_gl.color_tex);
    s_gl.BindTexture(GL_TEXTURE_2D, s_gl.color_tex);
    s_gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    s_gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_gl.color_tex, 0);

    s_gl.GenRenderbuffers(1, &s_gl.depth_rb);
    s_gl.BindRenderbuffer(GL_RENDERBUFFER, s_gl.depth_rb);
    s_gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, w, h);
    s_gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, s_gl.depth_rb);

    GLenum status = s_gl.CheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        return 0;
    }
    s_gl.rt_w = w;
    s_gl.rt_h = h;
    return 1;
}

static void gl_shutdown(void) {
    if (!s_gl.inited && !s_gl.win && !s_gl.ctx) return;
    SDL_Window *prev_win = SDL_GL_GetCurrentWindow();
    SDL_GLContext prev_ctx = SDL_GL_GetCurrentContext();
    if (s_gl.win && s_gl.ctx) {
        SDL_GL_MakeCurrent(s_gl.win, s_gl.ctx);
        for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
            if (s_gl.tex_ids[i]) s_gl.DeleteTextures(1, &s_gl.tex_ids[i]);
        }
        if (s_gl.white_tex) s_gl.DeleteTextures(1, &s_gl.white_tex);
        if (s_gl.color_tex) s_gl.DeleteTextures(1, &s_gl.color_tex);
        if (s_gl.depth_rb)  s_gl.DeleteRenderbuffers(1, &s_gl.depth_rb);
        if (s_gl.fbo)       s_gl.DeleteFramebuffers(1, &s_gl.fbo);
        if (s_gl.vbo)       s_gl.DeleteBuffers(1, &s_gl.vbo);
        if (s_gl.vao)       s_gl.DeleteVertexArrays(1, &s_gl.vao);
        if (s_gl.prog)      s_gl.DeleteProgram(s_gl.prog);
        if (prev_ctx && prev_ctx != s_gl.ctx && prev_win) {
            SDL_GL_MakeCurrent(prev_win, prev_ctx);
        } else {
            SDL_GL_MakeCurrent(NULL, NULL);
        }
        SDL_GL_DeleteContext(s_gl.ctx);
    }
    if (s_gl.win) SDL_DestroyWindow(s_gl.win);
    memset(&s_gl, 0, sizeof(s_gl));
}

static int gl_init(void) {
    if (s_gl.inited) return 1;
    memset(&s_gl, 0, sizeof(s_gl));

    SDL_Window *prev_win = SDL_GL_GetCurrentWindow();
    SDL_GLContext prev_ctx = SDL_GL_GetCurrentContext();

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#ifdef __APPLE__
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#endif
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 0);

    s_gl.win = SDL_CreateWindow("psz_gl_offscreen", 0, 0, 16, 16,
                                SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (!s_gl.win) return 0;

    s_gl.ctx = SDL_GL_CreateContext(s_gl.win);
    if (!s_gl.ctx) {
        SDL_DestroyWindow(s_gl.win);
        s_gl.win = NULL;
        return 0;
    }

    if (!gl_load_procs()) {
        gl_shutdown();
        return 0;
    }

    /* GLSL 150 Core (supported by both OpenGL 3.2 on macOS and OpenGL 3.3+ on Win/Linux).
     * Negate Y so NDC y=+1 (DS top) maps to FBO row 0 -> zero vertical flip on glReadPixels! */
    static const char *k_vs =
        "#version 150 core\n"
        "in vec4 a_pos;\n"
        "in vec2 a_uv;\n"
        "in vec4 a_col;\n"
        "out vec2 v_uv;\n"
        "out vec4 v_col;\n"
        "void main() {\n"
        "    gl_Position = vec4(a_pos.x, -a_pos.y, a_pos.z, a_pos.w);\n"
        "    v_uv = a_uv;\n"
        "    v_col = a_col;\n"
        "}\n";

    static const char *k_fs =
        "#version 150 core\n"
        "uniform sampler2D u_tex;\n"
        "in vec2 v_uv;\n"
        "in vec4 v_col;\n"
        "out vec4 o_col;\n"
        "void main() {\n"
        "    vec4 c = texture(u_tex, v_uv) * v_col;\n"
        "    if (c.a < 0.004) discard;\n"
        "    o_col = vec4(c.rgb * c.a, c.a);\n"
        "}\n";

    GLuint vs = gl_compile_shader(GL_VERTEX_SHADER, k_vs);
    GLuint fs = gl_compile_shader(GL_FRAGMENT_SHADER, k_fs);
    if (!vs || !fs) {
        if (vs) s_gl.DeleteShader(vs);
        if (fs) s_gl.DeleteShader(fs);
        gl_shutdown();
        return 0;
    }
    s_gl.prog = s_gl.CreateProgram();
    s_gl.AttachShader(s_gl.prog, vs);
    s_gl.AttachShader(s_gl.prog, fs);
    s_gl.LinkProgram(s_gl.prog);
    s_gl.DeleteShader(vs);
    s_gl.DeleteShader(fs);

    GLint linked = 0;
    s_gl.GetProgramiv(s_gl.prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        gl_shutdown();
        return 0;
    }

    s_gl.UseProgram(s_gl.prog);
    GLint loc_tex = s_gl.GetUniformLocation(s_gl.prog, "u_tex");
    if (loc_tex >= 0) s_gl.Uniform1i(loc_tex, 0);

    /* Query attribute locations cleanly (GLSL 150 without explicit layout locations) */
    typedef GLint (APIENTRYP PFN_glGetAttribLocation)(GLuint, const PszGLchar *);
    PFN_glGetAttribLocation GetAttribLocation = (PFN_glGetAttribLocation)SDL_GL_GetProcAddress("glGetAttribLocation");
    if (!GetAttribLocation) { gl_shutdown(); return 0; }
    GLint loc_pos = GetAttribLocation(s_gl.prog, "a_pos");
    GLint loc_uv  = GetAttribLocation(s_gl.prog, "a_uv");
    GLint loc_col = GetAttribLocation(s_gl.prog, "a_col");
    if (loc_pos < 0 || loc_uv < 0 || loc_col < 0) {
        gl_shutdown();
        return 0;
    }

    s_gl.GenVertexArrays(1, &s_gl.vao);
    s_gl.BindVertexArray(s_gl.vao);
    s_gl.GenBuffers(1, &s_gl.vbo);
    s_gl.BindBuffer(GL_ARRAY_BUFFER, s_gl.vbo);
    s_gl.BufferData(GL_ARRAY_BUFFER, (PszGLsizeiptr)(PSZ_GPU_MAX_3D_VERTS * sizeof(PszGpuVert)), NULL, GL_STREAM_DRAW);

    s_gl.EnableVertexAttribArray((GLuint)loc_pos);
    s_gl.VertexAttribPointer((GLuint)loc_pos, 4, GL_FLOAT, GL_FALSE, (GLsizei)sizeof(PszGpuVert), (const void *)offsetof(PszGpuVert, x));
    s_gl.EnableVertexAttribArray((GLuint)loc_uv);
    s_gl.VertexAttribPointer((GLuint)loc_uv, 2, GL_FLOAT, GL_FALSE, (GLsizei)sizeof(PszGpuVert), (const void *)offsetof(PszGpuVert, u));
    s_gl.EnableVertexAttribArray((GLuint)loc_col);
    s_gl.VertexAttribPointer((GLuint)loc_col, 4, GL_UNSIGNED_BYTE, GL_TRUE, (GLsizei)sizeof(PszGpuVert), (const void *)offsetof(PszGpuVert, col));

    /* 1x1 white fallback texture for untextured polygons */
    uint32_t white = 0xffffffffu;
    s_gl.GenTextures(1, &s_gl.white_tex);
    s_gl.BindTexture(GL_TEXTURE_2D, s_gl.white_tex);
    s_gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    s_gl.PixelStorei(GL_UNPACK_ALIGNMENT, 4);
    s_gl.PixelStorei(GL_PACK_ALIGNMENT, 4);
    s_gl.inited = 1;

    if (prev_ctx && prev_ctx != s_gl.ctx && prev_win) {
        SDL_GL_MakeCurrent(prev_win, prev_ctx);
    }
    return 1;
}

static void gl_upload_texture(int slot, int w, int h, const uint32_t *rgba,
                              int addr_u, int addr_v) {
    if (!s_gl.inited || slot < 0 || slot >= PSZ_GPU_MAX_TEX_SLOTS) return;
    SDL_Window *prev_win = SDL_GL_GetCurrentWindow();
    SDL_GLContext prev_ctx = SDL_GL_GetCurrentContext();
    if (prev_ctx != s_gl.ctx) SDL_GL_MakeCurrent(s_gl.win, s_gl.ctx);

    if (!s_gl.tex_ids[slot]) {
        s_gl.GenTextures(1, &s_gl.tex_ids[slot]);
    }
    s_gl.ActiveTexture(GL_TEXTURE0);
    s_gl.BindTexture(GL_TEXTURE_2D, s_gl.tex_ids[slot]);
    s_gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, gl_wrap_mode(addr_u));
    s_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, gl_wrap_mode(addr_v));

    if (prev_ctx && prev_ctx != s_gl.ctx && prev_win) {
        SDL_GL_MakeCurrent(prev_win, prev_ctx);
    }
}

static void gl_clear_textures(void) {
    if (!s_gl.inited) return;
    SDL_Window *prev_win = SDL_GL_GetCurrentWindow();
    SDL_GLContext prev_ctx = SDL_GL_GetCurrentContext();
    if (prev_ctx != s_gl.ctx) SDL_GL_MakeCurrent(s_gl.win, s_gl.ctx);

    for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
        if (s_gl.tex_ids[i]) {
            s_gl.DeleteTextures(1, &s_gl.tex_ids[i]);
            s_gl.tex_ids[i] = 0;
        }
    }

    if (prev_ctx && prev_ctx != s_gl.ctx && prev_win) {
        SDL_GL_MakeCurrent(prev_win, prev_ctx);
    }
}

static int gl_render_frame(int w, int h, uint32_t clear_argb,
                           const PszGpuVert *verts, uint32_t vert_cnt,
                           const PszGpuBatch *batches, uint32_t batch_cnt,
                           uint32_t *out_argb) {
    if (!s_gl.inited || w <= 0 || h <= 0 || !out_argb) return 0;

    SDL_Window *prev_win = SDL_GL_GetCurrentWindow();
    SDL_GLContext prev_ctx = SDL_GL_GetCurrentContext();
    if (prev_ctx != s_gl.ctx) SDL_GL_MakeCurrent(s_gl.win, s_gl.ctx);

    if (!gl_ensure_fbo(w, h)) {
        if (prev_ctx && prev_ctx != s_gl.ctx && prev_win) SDL_GL_MakeCurrent(prev_win, prev_ctx);
        return 0;
    }

    s_gl.BindFramebuffer(GL_FRAMEBUFFER, s_gl.fbo);
    s_gl.Viewport(0, 0, w, h);

    float ca = (float)(clear_argb >> 24) * (1.0f / 255.0f);
    float cr = (float)((clear_argb >> 16) & 0xffu) * (1.0f / 255.0f) * ca;
    float cg = (float)((clear_argb >> 8) & 0xffu)  * (1.0f / 255.0f) * ca;
    float cb = (float)(clear_argb & 0xffu)         * (1.0f / 255.0f) * ca;
    s_gl.DepthMask(GL_TRUE);
    s_gl.ClearColor(cr, cg, cb, ca);
    s_gl.ClearDepth(1.0);
    s_gl.Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (vert_cnt > 0 && batch_cnt > 0) {
        s_gl.Disable(GL_CULL_FACE);
        s_gl.Enable(GL_DEPTH_TEST);
        s_gl.DepthFunc(GL_LEQUAL);
        s_gl.BlendEquation(GL_FUNC_ADD);
        s_gl.BlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

        s_gl.UseProgram(s_gl.prog);
        s_gl.BindVertexArray(s_gl.vao);
        s_gl.BindBuffer(GL_ARRAY_BUFFER, s_gl.vbo);
        /* Orphan + upload dynamic vertex stream */
        s_gl.BufferData(GL_ARRAY_BUFFER, (PszGLsizeiptr)(vert_cnt * sizeof(PszGpuVert)), verts, GL_STREAM_DRAW);
        s_gl.ActiveTexture(GL_TEXTURE0);

        int cur_pass = -1;
        int cur_dw = -1;
        GLuint cur_tex = 0;

        for (uint32_t bi = 0; bi < batch_cnt; bi++) {
            const PszGpuBatch *b = &batches[bi];
            if (b->vert_count == 0) continue;
            if ((int)b->pass_mode != cur_pass) {
                cur_pass = (int)b->pass_mode;
                if (cur_pass == 0) s_gl.Disable(GL_BLEND);
                else               s_gl.Enable(GL_BLEND);
            }
            if ((int)b->depth_write != cur_dw) {
                cur_dw = (int)b->depth_write;
                s_gl.DepthMask(cur_dw ? GL_TRUE : GL_FALSE);
            }
            GLuint tex = (b->tex_slot >= 0 && b->tex_slot < PSZ_GPU_MAX_TEX_SLOTS && s_gl.tex_ids[b->tex_slot])
                       ? s_gl.tex_ids[b->tex_slot] : s_gl.white_tex;
            if (tex != cur_tex) {
                cur_tex = tex;
                s_gl.BindTexture(GL_TEXTURE_2D, tex);
            }
            s_gl.DrawArrays(GL_TRIANGLES, (GLint)b->first_vert, (GLsizei)b->vert_count);
        }
    }

    s_gl.ReadPixels(0, 0, w, h, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, out_argb);

    if (prev_ctx && prev_ctx != s_gl.ctx && prev_win) {
        SDL_GL_MakeCurrent(prev_win, prev_ctx);
    }
    return 1;
}

const PszGpuOps g_psz_gpu_opengl = {
    PSZ_GPU_OPENGL,
    "GL",
    "OPENGL",
    "opengl",
    gl_init,
    gl_shutdown,
    gl_upload_texture,
    gl_clear_textures,
    gl_render_frame,
};
