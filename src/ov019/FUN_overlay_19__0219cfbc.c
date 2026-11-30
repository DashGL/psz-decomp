// FUN_overlay_19__0219cfbc @ 0x0219cfbc (0x30, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch06.json; original draft retained for referenced provenance.
// FUN_overlay_19__0219cfbc @ 0x0219cfbc (code 0x1c, pool extent 0x30, thumb)
// check: vers=2.0/sp2p3 target=0x30 candidate=0x30 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 19 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize three module word constants.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_19__0219d39c[];
extern unsigned char DAT_overlay_19__0219d398[];
extern unsigned char DAT_overlay_19__0219d394[];
extern void FUN_02042960(void *,unsigned int);
void FUN_overlay_19__0219cfbc(void) { FUN_02042960((void *)((unsigned int)DAT_overlay_19__0219d39c),0xffff8000); FUN_02042960((void *)((unsigned int)DAT_overlay_19__0219d398),0); FUN_02042960((void *)((unsigned int)DAT_overlay_19__0219d394),0x2ab); }
