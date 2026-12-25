/* func_00178D30 -- 164 bytes.
 *
 * A function of the boot executable at 0x00178D30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the open GIF tag: turns the amount of data behind it into the loop
 * count for its format and register number, adds that to the tag and pads
 * the packet with zero words up to a quadword.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178D30(Packet *packet)
{
    unsigned int *current;
    unsigned long *gifTag = packet->gifTag;
    unsigned long tag = *gifTag;
    unsigned int count = (unsigned long *) packet->current - gifTag - 2;
    unsigned int format = (unsigned int) (tag >> 58) & 3;
    unsigned int registers;

    if (format != 1) {
        count >>= 1;
    }
    if (format != 2) {
        registers = tag >> 60;
        if (registers == 0) {
            registers = 16;
        }
        count = (count + registers - 1) / registers;
    }
    *gifTag = tag + count;
    packet->gifTag = 0;
    current = packet->current;
    while ((unsigned int) current & 0xC) {
        *current++ = 0;
    }
    packet->current = current;
}
