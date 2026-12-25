/* func_00178EC8 -- 80 bytes.
 *
 * A function of the boot executable at 0x00178EC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends one quadword to the packet, word by word, so the write position
 * need not be aligned.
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

void func_00178EC8(Packet *packet, u128 value)
{
    unsigned long low = ((unsigned long *) &value)[0];
    unsigned long high = ((unsigned long *) &value)[1];

    *packet->current++ = low;
    *packet->current++ = low >> 32;
    *packet->current++ = high;
    *packet->current++ = high >> 32;
}
