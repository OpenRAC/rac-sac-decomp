/* func_00178E70 -- 20 bytes.
 *
 * A function of the boot executable at 0x00178E70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends one word to the packet.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178E70(Packet *packet, unsigned int value)
{
    *packet->current++ = value;
}
