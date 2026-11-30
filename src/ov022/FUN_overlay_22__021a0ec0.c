// FUN_overlay_22__021a0ec0 @ 0x021a0ec0 (0xc4, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch3.json; original draft retained for referenced provenance.
// FUN_overlay_22__021a0ec0 @ 0x021a0ec0 (code 0x94, full extent 0xc4, thumb)
// check: vers=2.0/sp2p3 target=0xc4 candidate=0xc4 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete lifecycle/cleanup logic.
 * ABI evidence: notes/sessions/coverage-overlays-2026-11-05-batch502.md.
 */
extern struct { int f[256]; } DAT_overlay_22__021a10b4;
extern unsigned char DAT_overlay_22__021a106c[];
extern unsigned char DAT_overlay_22__021a1074[];
extern unsigned char DAT_overlay_22__021a107c[];
extern unsigned char DAT_overlay_22__021a1084[];
extern unsigned char DAT_overlay_22__021a108c[];
extern unsigned char DAT_overlay_22__021a1094[];
extern unsigned char DAT_overlay_22__021a109c[];
extern unsigned char DAT_overlay_22__021a10a4[];
extern unsigned char DAT_overlay_22__021a10ac[];
extern unsigned char DAT_020ebb98[];
typedef struct {int x,y;} Pair;extern void FUN_overlay_22__02199f90(void *,int,int);
void FUN_overlay_22__021a0ec0(void) { volatile Pair local;int first,second;FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a106c,-40960,-40960);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a1074,0,-40960);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a107c,40960,-40960);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a1084,-40960,0);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a108c,0,0);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a1094,40960,0);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a109c,-40960,40960);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a10a4,0,40960);FUN_overlay_22__02199f90((void *)DAT_overlay_22__021a10ac,40960,40960);first=((int *)DAT_020ebb98)[0];second=((int *)DAT_020ebb98)[1];local.x=first;DAT_overlay_22__021a10b4.f[0]=first;DAT_overlay_22__021a10b4.f[1]=second;DAT_overlay_22__021a10b4.f[2]=first;DAT_overlay_22__021a10b4.f[3]=second;DAT_overlay_22__021a10b4.f[4]=first;DAT_overlay_22__021a10b4.f[5]=second;DAT_overlay_22__021a10b4.f[8]=first;DAT_overlay_22__021a10b4.f[9]=second;DAT_overlay_22__021a10b4.f[10]=first;DAT_overlay_22__021a10b4.f[11]=second;DAT_overlay_22__021a10b4.f[14]=first;DAT_overlay_22__021a10b4.f[15]=second;DAT_overlay_22__021a10b4.f[20]=first;local.y=second;DAT_overlay_22__021a10b4.f[21]=second; }
