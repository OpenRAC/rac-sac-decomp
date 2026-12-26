/* sceGifPkCnt -- 116 bytes.
 *
 * A function of the boot executable at 0x001785A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the open DMA tag of a packet and opens a new one that continues with the data after it.
 * The tag gets the given flags, a zero address and the two given words.
 */

typedef struct {
    unsigned int *current;    /* 0x00 */
    unsigned int *base;       /* 0x04 */
    unsigned int *tag;        /* 0x08 */
} Packet;

extern unsigned int *sceGifPkTerminate(Packet *packet);

void sceGifPkCnt(Packet *packet, unsigned int word0, unsigned int word1, unsigned int flags)
{
    packet->tag = sceGifPkTerminate(packet);
    *packet->current++ = flags | 0x10000000;
    *packet->current++ = 0;
    *packet->current++ = word0;
    *packet->current++ = word1;
}
