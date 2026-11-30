// FUN_overlay_10__02120f78 @ 0x02120f78 (0x10, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch15.json; original draft retained for referenced provenance.
// FUN_overlay_10__02120f78 @ 0x02120f78 (code 0xc, pool extent 0x10, thumb)
// check: vers=2.0/sp2p3 target=0x10 candidate=0x10 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 10 reconstruction from extracted module bytes, 2026-11-04.
 * Set global mode and active flag; return global state pointer.
 * Field identities and high-level API contracts remain provisional.
 */
extern unsigned int DAT_overlay_10__02122da4[];
void *FUN_overlay_10__02120f78(void) { unsigned int *state=DAT_overlay_10__02122da4; state[13]=2; state[14]=1; return state; }
