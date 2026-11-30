// FUN_overlay_15__02131a9c @ 0x02131a9c (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch49.json; original draft retained for referenced provenance.
// FUN_overlay_15__02131a9c @ 0x02131a9c (thumb)
// check: 2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
#pragma thumb off
extern char * DAT_overlay_15__0213e8c4;
extern void FUN_02065774(const void *,void *,unsigned);
#pragma thumb on
void FUN_overlay_15__02131a9c(void *out){FUN_02065774(DAT_overlay_15__0213e8c4+1088,out,32);}
