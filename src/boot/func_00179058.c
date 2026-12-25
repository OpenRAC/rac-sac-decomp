/* func_00179058 -- 20 bytes.
 *
 * A function of the boot executable at 0x00179058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reserves count words in the packet and returns the address of the first.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

unsigned int *func_00179058(Packet *packet, unsigned int count)
{
    unsigned int *reserved = packet->current;

    packet->current += count;
    return reserved;
}
