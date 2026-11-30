// FUN_overlay_31__0219b0a0 @ 0x0219b0a0 (0x20, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch13.json; original draft retained for referenced provenance.
// FUN_overlay_31__0219b0a0 @ 0x0219b0a0 (code 0x1a, pool extent 0x20, thumb)
// check: vers=2.0/sp2p3 target=0x20 candidate=0x20 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 31 reconstruction from extracted module bytes, 2026-11-04.
 * Copy module three-word default then clear owner flag through resident helper.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_31__0219cf28[];
typedef struct Triple { unsigned int x,y,z; } Triple;
extern void FUN_02037568(void *);
void FUN_overlay_31__0219b0a0(char *p) { *(Triple *)(p+0x38)=*(Triple *)((unsigned int)DAT_overlay_31__0219cf28); FUN_02037568(p); }
