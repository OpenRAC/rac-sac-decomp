/* sceGifPkOpenGifTag -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the current position as the open GIF tag and writes the tag there.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 *pCurrent;
    int pad_04[2];
    u128 *pGifTag;
} sceGifPacket;

void sceGifPkOpenGifTag(sceGifPacket *packet, u128 tag)
{
    packet->pGifTag = packet->pCurrent;
    *packet->pCurrent++ = tag;
}
