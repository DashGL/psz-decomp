// FUN_overlay_15__021355e0 @ 0x021355e0 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch04.json; original draft retained for referenced provenance.
// FUN_overlay_15__021355e0 @ 0x021355e0 (thumb)
// check: 2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
extern char * DAT_overlay_15__0213e8ec;
extern void FUN_overlay_15__021366dc(void **),FUN_overlay_15__02135b98(void *,unsigned);
void FUN_overlay_15__021355e0(void *resource){
    char *manager;
    FUN_overlay_15__021366dc(&resource);
    manager=DAT_overlay_15__0213e8ec;
    FUN_overlay_15__02135b98(*(void **)(manager+132),(unsigned)resource);
}
