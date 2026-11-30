// FUN_overlay_31__02199634 @ 0x02199634 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch11.json; original draft retained for referenced provenance.
// FUN_overlay_31__02199634 @ 0x02199634 (code 0x24, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 31 reconstruction from extracted module bytes, 2026-11-04.
 * Restore table, release receiver resource and destroy member then base.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_31__0219cd90[];
extern void FUN_02075068(void *,int);
extern void *FUN_overlay_31__02198738(void *);
extern void *FUN_02035518(void *);
void *FUN_overlay_31__02199634(unsigned int *p) {p[0]=((unsigned int)DAT_overlay_31__0219cd90);FUN_02075068(p,p[59]);FUN_overlay_31__02198738(p+60);FUN_02035518(p);return p;}
