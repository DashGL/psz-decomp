// FUN_overlay_24__0219c194 @ 0x0219c194 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_24__0219c194 @ 0x0219c194 (code 0x16, checked pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 24, 2026-11-04: initialize two module words through reviewed
 * resident setter 02042960. Both addresses and values decoded independently
 * from this module's instructions/pools; symbolic global identities pending.
 */
extern unsigned char DAT_overlay_24__0219c8ac[];
extern unsigned char DAT_overlay_24__0219c8a8[];
extern void FUN_02042960(void *,unsigned int);
void FUN_overlay_24__0219c194(void) {
    FUN_02042960((void *)((unsigned int)DAT_overlay_24__0219c8ac),0x2ab);
    FUN_02042960((void *)((unsigned int)DAT_overlay_24__0219c8a8),0x800);
}
