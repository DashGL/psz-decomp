/* PS Vita fast wasm2c memory access wrapper.
 * PSZ's 128 MiB DS linear memory is fixed-size and E2E-verified OOB-free; disabling per-op
 * 64-bit software bounds checks on 32-bit ARMv7 Cortex-A9 cuts GM CPU time & code size dramatically.
 */
#ifndef PSZ_VITA_WASM_RT_WRAP_H
#define PSZ_VITA_WASM_RT_WRAP_H
#include_next "wasm-rt.h"
#undef WASM_RT_MEMCHECK_BOUNDS_CHECK
#define WASM_RT_MEMCHECK_BOUNDS_CHECK 0
#undef WASM_RT_MEMCHECK_GUARD_PAGES
#define WASM_RT_MEMCHECK_GUARD_PAGES 1
#endif
