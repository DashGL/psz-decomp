// FUN_020e05a0 @ 0x020e05a0 (0xc, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch49-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0xc candidate=0xc words=0 exact_bytes=0 bad_relocs=0
// USA instruction-derived state/runtime leaf.
extern unsigned int DAT_0211dc94[];
void FUN_020e05a0(unsigned int a,unsigned int b){unsigned int *g=DAT_0211dc94;g[1]=a;g[0]=b;}
