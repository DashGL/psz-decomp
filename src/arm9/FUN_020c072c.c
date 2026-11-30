// FUN_020c072c @ 0x020c072c (0x8, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch50-manifest.json; original draft retained for referenced provenance.
// FUN_020c072c @ 0x020c072c
// check: 2.0/sp2p3 target=0x8 candidate=0x8 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Return global record array address.
 * Evidence: scratch/coverage-root/batch2/020c072c.txt.
 * Object identities remain provisional; return contracts follow register flow.
 */
extern unsigned char DAT_0211b444[];
void *FUN_020c072c(void) { return (void *)((unsigned int)DAT_0211b444); }
