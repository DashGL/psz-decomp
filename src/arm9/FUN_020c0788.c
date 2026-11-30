// FUN_020c0788 @ 0x020c0788 (0x8, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch50-manifest.json; original draft retained for referenced provenance.
// FUN_020c0788 @ 0x020c0788
// check: 2.0/sp2p3 target=0x8 candidate=0x8 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Return global embedded record address.
 * Evidence: scratch/coverage-root/batch2/020c0788.txt.
 * Object identities remain provisional; return contracts follow register flow.
 */
extern unsigned char DAT_0211b3f0[];
void *FUN_020c0788(void) { return (void *)((unsigned int)DAT_0211b3f0); }
