/* func_00178DD8 -- 124 bytes.
 *
 * A function of the boot executable at 0x00178DD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pads the packet with zero words until the write position lies the given
 * number of words behind a boundary of 1 << bits words. The mask is only
 * defined when bits + 2 is not a multiple of 32.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178DD8(Packet *packet, unsigned int bits, unsigned int position)
{
    unsigned int mask = 0xFFFFFFFF >> (32 - ((bits + 2) & 31));
    unsigned int current = (unsigned int) packet->current;
    unsigned int end = (current & ~mask) + position * 4;

    if (end < current) {
        end += mask + 1;
    }
    while ((unsigned int) packet->current < end) {
        *packet->current++ = 0;
    }
}
