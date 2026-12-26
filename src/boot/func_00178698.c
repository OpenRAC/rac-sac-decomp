/* sceGifPkOpenGifTag -- 24 bytes.
 *
 * A function of the boot executable at 0x00178698; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a graphics interface tag to a packet and keeps its place, so that its
 * size can be filled in later.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    u128 *current;            /* 0x00 */
    unsigned int *base;       /* 0x04 */
    unsigned int *dmaTag;     /* 0x08 */
    u128 *gifTag;             /* 0x0C */
} Packet;

void sceGifPkOpenGifTag(Packet *packet, u128 tag)
{
    packet->gifTag = packet->current;
    *packet->current++ = tag;
}
