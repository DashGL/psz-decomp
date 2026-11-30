// FUN_020e04a4 @ 0x020e04a4 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch47-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// USA instruction-derived state/runtime leaf.
extern struct { unsigned int f[256]; } DAT_0211dc8c;
unsigned int FUN_020e04a4(unsigned int *out){if(out)*out=DAT_0211dc8c.f[1];return DAT_0211dc8c.f[0];}
