// FUN_overlay_15__02134e28 @ 0x02134e28 (0x20, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch50.json; original draft retained for referenced provenance.
// FUN_overlay_15__02134e28 @ 0x02134e28 (thumb)
// check: 2.0/sp2p3 target=0x20 candidate=0x20 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
extern char * DAT_overlay_15__0213e8e8;
extern void FUN_overlay_15__02133564(void *,unsigned);
void FUN_overlay_15__02134e28(void){
    char *state=DAT_overlay_15__0213e8e8;
    FUN_overlay_15__02133564(*(void **)(state+2760),*(unsigned short *)(state+1608));
}
