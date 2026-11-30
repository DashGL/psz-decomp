// FUN_overlay_15__021321d4 @ 0x021321d4 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch50.json; original draft retained for referenced provenance.
// FUN_overlay_15__021321d4 @ 0x021321d4 (thumb)
// check: 2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
#pragma thumb off
extern char * DAT_overlay_15__0213e8c8;
extern void FUN_0200d74c(void *,unsigned);
#pragma thumb on
void FUN_overlay_15__021321d4(void){FUN_0200d74c(DAT_overlay_15__0213e8c8+148,0);}
