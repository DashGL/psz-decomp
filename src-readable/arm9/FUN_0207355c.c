// FUN_0207355c - readable. matched: src/arm9/FUN_0207355c.c
/* Copy an 80-byte network peer profile block (name, comment, metadata, attributes, and stats). */
#include <psz_gameplay_v4.h>

NetPeerProfile *NetPeerProfile_Copy(NetPeerProfile *dst, NetPeerProfile *src)
{
    dst->name = src->name;
    dst->comment = src->comment;
    dst->meta = src->meta;
    dst->attr0 = src->attr0;
    dst->attr1 = src->attr1;
    dst->attr2 = src->attr2;
    dst->attr3 = src->attr3;
    dst->stats = src->stats;
    return dst;
}
