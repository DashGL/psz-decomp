// FUN_020622ac @ 0x020622ac (0x24, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch32-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// USA ARM9 supporting resource/runtime leaf reconstructed from actual instructions.
extern unsigned char DAT_02112600[];
void FUN_020622ac(void){unsigned char *p=DAT_02112600;p[0x25]=0;p[0x26]=0;p[0x27]=0;p[0x28]=0;p[0x29]=0;}
