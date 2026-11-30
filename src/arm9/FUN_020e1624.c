// FUN_020e1624 @ 0x020e1624 (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch42-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// USA instruction-derived state/runtime leaf.
extern unsigned int DAT_0211dcc4[];
int FUN_020e1624(void){unsigned int *p=DAT_0211dcc4;int i=0;do{if(!*p)return i;p++;i++;}while(i<32);return -1;}
