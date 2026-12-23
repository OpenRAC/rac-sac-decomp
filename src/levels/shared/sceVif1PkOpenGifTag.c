/* sceVif1PkOpenGifTag -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the GIF tag is written and appends the tag to the packet.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 *pCurrent;
    int pad_04[4];
    u128 *pGifTag;
} sceVif1Packet;

void sceVif1PkOpenGifTag(sceVif1Packet *packet, u128 tag)
{
    packet->pGifTag = packet->pCurrent;
    *packet->pCurrent++ = tag;
}
