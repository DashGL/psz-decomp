// FUN_0200d664 @ 0x0200d664 (0x1c, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch45-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// USA ARM9 supporting audio/runtime leaf; actual instruction and literal review.
extern unsigned int DAT_02101e24[];
void FUN_0200d664(void){unsigned int *p=DAT_02101e24;p[2]=0;p[0]=0;p[1]=0;}
