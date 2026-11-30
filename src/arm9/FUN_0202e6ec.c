// FUN_0202e6ec @ 0x0202e6ec (0x20, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch21-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x20 candidate=0x20 words=0 exact_bytes=0 bad_relocs=0
// USA ARM9 supporting resource/runtime leaf reconstructed from actual instructions.
extern char * DAT_02108c0c;
void FUN_0202e6ec(void){char *p=DAT_02108c0c;*(unsigned int *)(p+0x2264)=0x00aaa082;}
