/* Freestanding WebAssembly runtime shim for wasm2c-generated Phantasy Star Zero. */
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "wasm-rt.h"

__attribute__((import_module("env"), import_name("js_trap")))
extern void js_trap(uint32_t code);

/* ---- Minimal freestanding string/mem primitives ---- */
void *memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (n--) *d++ = *s++;
    return dst;
}

void *memmove(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    if (d < s) {
        while (n--) *d++ = *s++;
    } else if (d > s) {
        d += n;
        s += n;
        while (n--) *--d = *--s;
    }
    return dst;
}

void *memset(void *dst, int c, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    uint8_t v = (uint8_t)c;
    while (n--) *d++ = v;
    return dst;
}

int memcmp(const void *a, const void *b, size_t n) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    while (n--) {
        if (*pa != *pb) return (int)*pa - (int)*pb;
        pa++;
        pb++;
    }
    return 0;
}

size_t strlen(const char *s) {
    size_t n = 0;
    while (s[n]) n++;
    return n;
}

int strcmp(const char *a, const char *b) {
    while (*a && (*a == *b)) { a++; b++; }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

char *strchr(const char *s, int c) {
    char ch = (char)c;
    while (*s) {
        if (*s == ch) return (char *)s;
        s++;
    }
    return ch == '\0' ? (char *)s : NULL;
}

/* ---- Simple 8 MiB scratch bump allocator (only used during ROM boot BLZ decompression) ---- */
static uint8_t g_scratch_pool[8 * 1024 * 1024] __attribute__((aligned(16)));
static size_t g_scratch_pos = 0;

void psz_web_scratch_reset(void) {
    g_scratch_pos = 0;
}

void *malloc(size_t n) {
    size_t aligned = (n + 15u) & ~15u;
    if (aligned == 0) aligned = 16u;
    if (g_scratch_pos + aligned > sizeof(g_scratch_pool)) {
        /* Wrap scratch pool if transient boot buffers fill it */
        g_scratch_pos = 0;
        if (aligned > sizeof(g_scratch_pool)) return NULL;
    }
    void *p = g_scratch_pool + g_scratch_pos;
    g_scratch_pos += aligned;
    return p;
}

void *calloc(size_t count, size_t sz) {
    size_t tot = count * sz;
    void *p = malloc(tot);
    if (p) memset(p, 0, tot);
    return p;
}

void free(void *p) {
    (void)p;
}

__attribute__((noreturn)) void abort(void) {
    js_trap(255u);
    __builtin_trap();
}

/* ---- Static backing store for PSZ's 128 MiB DS linear memory + 16K funcref table ---- */
static uint8_t g_ds_ram[128u * 1024u * 1024u] __attribute__((aligned(16)));
static wasm_rt_funcref_t g_funcref_table[16384];
static bool g_rt_inited = false;

void wasm_rt_init(void) { g_rt_inited = true; }
bool wasm_rt_is_initialized(void) { return g_rt_inited; }
void wasm_rt_free(void) { g_rt_inited = false; }

WASM_RT_NO_RETURN void wasm_rt_trap(wasm_rt_trap_t code) {
    js_trap((uint32_t)code);
    __builtin_trap();
}

void wasm_rt_allocate_memory(wasm_rt_memory_t *mem, uint64_t initial_pages,
                             uint64_t max_pages, bool is64, uint32_t page_size) {
    uint64_t bytes = initial_pages * (uint64_t)page_size;
    if (bytes > sizeof(g_ds_ram)) wasm_rt_trap(WASM_RT_TRAP_OOB);
    memset(g_ds_ram, 0, (size_t)bytes);
    mem->data = g_ds_ram;
    mem->data_end = g_ds_ram + bytes;
    mem->page_size = page_size;
    mem->pages = initial_pages;
    mem->max_pages = max_pages;
    mem->size = bytes;
    mem->is64 = is64;
}

uint64_t wasm_rt_grow_memory(wasm_rt_memory_t *mem, uint64_t pages) {
    (void)mem;
    (void)pages;
    return (uint64_t)-1;
}

void wasm_rt_free_memory(wasm_rt_memory_t *mem) {
    if (mem) memset(mem, 0, sizeof(*mem));
}

void wasm_rt_allocate_funcref_table(wasm_rt_funcref_table_t *table,
                                    uint32_t elements, uint32_t max_elements) {
    if (elements > (sizeof(g_funcref_table) / sizeof(g_funcref_table[0]))) {
        wasm_rt_trap(WASM_RT_TRAP_OOB);
    }
    memset(g_funcref_table, 0, elements * sizeof(wasm_rt_funcref_t));
    table->data = g_funcref_table;
    table->size = elements;
    table->max_size = max_elements;
}

void wasm_rt_free_funcref_table(wasm_rt_funcref_table_t *table) {
    if (table) memset(table, 0, sizeof(*table));
}

uint32_t wasm_rt_grow_funcref_table(wasm_rt_funcref_table_t *table,
                                    uint32_t delta, wasm_rt_funcref_t init) {
    (void)table;
    (void)delta;
    (void)init;
    return 0xffffffffu;
}
