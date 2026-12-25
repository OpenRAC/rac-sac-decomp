/* func_00178E88 -- 64 bytes.
 *
 * A function of the boot executable at 0x00178E88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends count words to the packet.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178E88(Packet *packet, unsigned int *data, unsigned int count)
{
    while (count-- != 0) {
        *packet->current++ = *data++;
    }
}
