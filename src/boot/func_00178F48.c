/* func_00178F48 -- 116 bytes.
 *
 * A function of the boot executable at 0x00178F48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends count quadwords to the packet, word by word, so the write
 * position need not be aligned.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

void func_00178F48(Packet *packet, u128 *values, unsigned int count)
{
    unsigned long *data = (unsigned long *) values;

    while (count-- != 0) {
        *packet->current++ = data[0];
        *packet->current++ = data[0] >> 32;
        *packet->current++ = data[1];
        *packet->current++ = data[1] >> 32;
        data += 2;
    }
}
