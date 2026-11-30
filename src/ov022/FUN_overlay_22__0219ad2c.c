// FUN_overlay_22__0219ad2c @ 0x0219ad2c (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch13.json; original draft retained for referenced provenance.
// FUN_overlay_22__0219ad2c @ 0x0219ad2c (code 0x18, pool extent 0x1c, thumb)
// check: vers=2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 22 reconstruction from extracted module bytes, 2026-11-04.
 * Release indexed slot when different from default and restore saved default.
 * Field identities remain provisional.
 */
extern unsigned int DAT_020ed0a0;
extern void FUN_02072724(void *,unsigned int);
void FUN_overlay_22__0219ad2c(unsigned int *p) { unsigned int empty=DAT_020ed0a0; if(p[21]!=empty) { FUN_02072724((void *)p[1],p[21]); p[21]=empty; } }
