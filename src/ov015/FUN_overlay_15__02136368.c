// FUN_overlay_15__02136368 @ 0x02136368 (code 0x1e, pool extent 0x24, thumb)
// flags: -O4,p
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Set dirty flag corresponding to matching global embedded record.
 * Field identities remain provisional.
 */
extern char * DAT_overlay_15__0213e900;
void FUN_overlay_15__02136368(void *record) {char *p=DAT_overlay_15__0213e900;if(record==p+0x610)p[0x67c]=1;else p[0x67d]=1;}
