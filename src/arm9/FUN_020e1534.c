// FUN_020e1534 @ 0x020e1534 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch47-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// USA instruction-derived state/runtime leaf.
extern unsigned int * DAT_0211dcbc;
unsigned int FUN_020e1534(void){unsigned int *p=DAT_0211dcbc;if(p)return p[9];return 0;}
