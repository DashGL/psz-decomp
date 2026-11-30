// FUN_overlay_23__0219d08c - full bytes and relocation targets verified by tools/match.py (2.0/sp2p3).
// FUN_overlay_23__0219d08c @ 0x0219d08c (code 0x36, pool extent 0x4c, thumb)
// check: 2.0/sp2p3 target=0x4c candidate=0x4c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 23 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize two fixed-point squared thresholds and final scalar constant.
 * Field identities remain provisional.
 */
extern char DAT_overlay_23__0219d764[]; extern char DAT_overlay_23__0219d768[]; extern char DAT_overlay_23__0219d76c[]; extern char DAT_overlay_23__0219d770[]; extern char DAT_overlay_23__0219d774[];
extern void FUN_02042960(int *,int);
extern void FUN_020bc5cc(int *,const int *,const int *);
void FUN_overlay_23__0219d08c(void) {FUN_02042960((int *)DAT_overlay_23__0219d774,32768);FUN_020bc5cc((int *)DAT_overlay_23__0219d770,(int *)DAT_overlay_23__0219d774,(int *)DAT_overlay_23__0219d774);FUN_02042960((int *)DAT_overlay_23__0219d76c,12288);FUN_020bc5cc((int *)DAT_overlay_23__0219d768,(int *)DAT_overlay_23__0219d76c,(int *)DAT_overlay_23__0219d76c);FUN_02042960((int *)DAT_overlay_23__0219d764,6144);}
