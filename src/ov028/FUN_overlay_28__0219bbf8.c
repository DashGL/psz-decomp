// FUN_overlay_28__0219bbf8 - full bytes and relocation targets verified by tools/match.py (2.0/sp2p3).
// FUN_overlay_28__0219bbf8 @ 0x0219bbf8 (code 0x2c, pool extent 0x3c, thumb)
// check: 2.0/sp2p3 target=0x3c candidate=0x3c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 28 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize two shared fixed-point constants and their rounded squares.
 * Field identities remain provisional.
 */
extern char DAT_overlay_28__0219bf40[]; extern char DAT_overlay_28__0219bf44[]; extern char DAT_overlay_28__0219bf48[]; extern char DAT_overlay_28__0219bf4c[];
extern void FUN_02042960(int *,int);
extern void FUN_020bc5cc(int *,const int *,const int *);
void FUN_overlay_28__0219bbf8(void) {FUN_02042960((int *)DAT_overlay_28__0219bf4c,32768);FUN_020bc5cc((int *)DAT_overlay_28__0219bf48,(int *)DAT_overlay_28__0219bf4c,(int *)DAT_overlay_28__0219bf4c);FUN_02042960((int *)DAT_overlay_28__0219bf44,20480);FUN_020bc5cc((int *)DAT_overlay_28__0219bf40,(int *)DAT_overlay_28__0219bf44,(int *)DAT_overlay_28__0219bf44);}
