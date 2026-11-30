// FUN_overlay_28__0219ab2c @ 0x0219ab2c (0x2c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch10.json; original draft retained for referenced provenance.
// FUN_overlay_28__0219ab2c @ 0x0219ab2c (code 0x28, pool extent 0x2c, thumb)
// check: vers=2.0/sp2p3 target=0x2c candidate=0x2c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 28 reconstruction from extracted module bytes, 2026-11-04.
 * Release three owned resources, destroy base and free receiver.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_28__0219c32c[];
extern void FUN_overlay_28__0219b05c(void *);
extern void FUN_overlay_28__0219b07c(void *);
extern void FUN_overlay_28__0219b0f0(void *);
extern void *FUN_02035518(void *);
extern void FUN_020ba8ac(void *);
void *FUN_overlay_28__0219ab2c(unsigned int *p) {p[0]=((unsigned int)DAT_overlay_28__0219c32c);FUN_overlay_28__0219b05c(p);FUN_overlay_28__0219b07c(p);FUN_overlay_28__0219b0f0(p);FUN_02035518(p);FUN_020ba8ac(p);return p;}
