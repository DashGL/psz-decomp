// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x50, exact bytes and relocation targets.
extern unsigned char DAT_overlay_15__0213c038[];
extern unsigned char DAT_overlay_15__0213c040[];
typedef void (*LogFn)(int, const void *, const void *);

struct LogCtx {
    LogFn log;
    char *state;
};

extern struct LogCtx DAT_overlay_15__0213e8e0;
extern const void *DAT_overlay_15__0213bf58[];

void FUN_overlay_15__02133d2c(int next_state) {
    if (DAT_overlay_15__0213e8e0.log != 0) {
        DAT_overlay_15__0213e8e0.log(0x08000000, (const void *)DAT_overlay_15__0213c038, DAT_overlay_15__0213bf58[*(int *)(DAT_overlay_15__0213e8e0.state + 0x40)]);
    }
    *(int *)(DAT_overlay_15__0213e8e0.state + 0x40) = next_state;
    if (DAT_overlay_15__0213e8e0.log != 0) {
        DAT_overlay_15__0213e8e0.log(0x08000000, (const void *)DAT_overlay_15__0213c040, DAT_overlay_15__0213bf58[*(int *)(DAT_overlay_15__0213e8e0.state + 0x40)]);
    }
}
