/* func_001789F8 -- 88 bytes.
 *
 * A function of the boot executable at 0x001789F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the open DMA tag and opens a new one whose data follow it.
 * The caller's flags go into the tag word.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

extern unsigned int *func_00178988(Packet *packet);

void func_001789F8(Packet *packet, unsigned int flag)
{
    packet->dmaTag = func_00178988(packet);
    packet->vifCode = 0;
    *packet->current++ = flag | 0x10000000;
    *packet->current++ = 0;
}
