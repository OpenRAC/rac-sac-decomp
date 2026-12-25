/* func_00178988 -- 88 bytes.
 *
 * A function of the boot executable at 0x00178988; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pads the packet with zero words up to a quadword, adds the number of
 * quadwords behind the open DMA tag to that tag and closes it. Returns the
 * write position.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

unsigned int *func_00178988(Packet *packet)
{
    unsigned int *current = packet->current;
    unsigned int *tag = packet->dmaTag;
    int size;

    while ((unsigned int) current & 0xC) {
        *current++ = 0;
    }
    if (tag != 0) {
        size = ((int) current - (int) tag >> 4) - 1;
        *tag += size;
    }
    packet->current = current;
    packet->dmaTag = 0;
    return current;
}
