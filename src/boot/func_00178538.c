/* sceGifPkTerminate -- 88 bytes.
 *
 * A function of the boot executable at 0x00178538; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ends the open DMA tag of a packet: fills the packet with zero words up to a
 * quadword boundary, adds the number of quadwords after the tag to the tag and
 * forgets the tag. Returns the write position.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    unsigned int *current;    /* 0x00 */
    unsigned int *base;       /* 0x04 */
    unsigned int *tag;        /* 0x08 */
} Packet;

unsigned int *sceGifPkTerminate(Packet *packet)
{
    unsigned int *current = packet->current;
    unsigned int *tag = packet->tag;

    while ((unsigned int)current & 0xC)
        *current++ = 0;
    if (tag != 0) {
        int count = (u128 *)current - (u128 *)tag - 1;

        *tag += count;
    }
    packet->current = current;
    packet->tag = 0;
    return current;
}
