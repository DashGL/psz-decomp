// FUN_overlay_19__0219b268 @ 0x0219b268 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch25.json; original draft retained for referenced provenance.
// FUN_overlay_19__0219b268 @ 0x0219b268 (code 0x24, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 19 reconstruction from extracted module bytes, 2026-11-04.
 * When receiver transition is permitted perform optional global-mode action then update state.
 * Field identities remain provisional.
 */
extern unsigned char DAT_0211a51c[];
extern int FUN_overlay_19__0219b290(void *);
extern int FUN_02084d00(void *);
extern void FUN_overlay_19__0219b3f4(void *);
extern void FUN_overlay_19__0219b2c0(void *);
void FUN_overlay_19__0219b268(void *p) {if(FUN_overlay_19__0219b290(p)!=1){if(FUN_02084d00((void *)((unsigned int)DAT_0211a51c))==1)FUN_overlay_19__0219b3f4(p);FUN_overlay_19__0219b2c0(p);}}
