// FUN_overlay_4__0212bb04 @ 0x0212bb04 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch09.json; original draft retained for referenced provenance.
// FUN_overlay_4__0212bb04 @ 0x0212bb04 (code 0x1e, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 4 reconstruction from extracted module bytes, 2026-11-04.
 * Select result from resident record category and index predicates.
 * Field identities remain provisional.
 */
extern unsigned char DAT_0211a51c[];
extern int FUN_02084c1c(void *);
extern unsigned int FUN_02084be4(void *);
int FUN_overlay_4__0212bb04(void) {if(FUN_02084c1c((void *)DAT_0211a51c)&&FUN_02084be4((void *)DAT_0211a51c)==1)return 31;return 28;}
