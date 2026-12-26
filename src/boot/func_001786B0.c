/* sceGifPkCloseGifTag -- 164 bytes.
 *
 * A function of the boot executable at 0x001786B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the open graphics interface tag of a packet: works out the loop count
 * from the amount of data after the tag, the data format and the number of
 * registers, adds it to the tag, forgets the tag and fills the packet with zero
 * words up to a quadword boundary.
 */

typedef struct {
    unsigned int *current;      /* 0x00 */
    unsigned int *base;         /* 0x04 */
    unsigned int *dmaTag;       /* 0x08 */
    unsigned long long *gifTag; /* 0x0C */
} Packet;

static __inline__ unsigned int *Align(unsigned int *current)
{
    while ((unsigned int)current & 0xC)
        *current++ = 0;
    return current;
}

void sceGifPkCloseGifTag(Packet *packet)
{
    unsigned long long *tag = packet->gifTag;
    unsigned int *current = packet->current;
    unsigned long long value = *tag;
    unsigned int count = (unsigned long long *)current - tag - 2;
    unsigned int format = (unsigned int)(value >> 58) & 3;
    unsigned int registers;

    if (format != 1)
        count >>= 1;
    if (format != 2) {
        registers = value >> 60;
        if (registers == 0)
            registers = 16;
        count = (count + registers - 1) / registers;
    }
    *tag = value + count;
    packet->gifTag = 0;
    packet->current = Align(current);
}
