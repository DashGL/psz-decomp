// FUN_overlay_26__0219b174 @ 0x0219b174 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_26__0219b174 @ 0x0219b174 (code 0x14, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 26 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize two module globals through reviewed word setter.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_26__0219b6ec[];
extern unsigned char DAT_overlay_26__0219b6e8[];
extern void FUN_02042960(void *,unsigned int);
void FUN_overlay_26__0219b174(void) { FUN_02042960((void *)((unsigned int)DAT_overlay_26__0219b6ec),0x2ab); FUN_02042960((void *)((unsigned int)DAT_overlay_26__0219b6e8),0x333); }
