/* func_00178A50 -- 152 bytes.
 *
 * A function of the boot executable at 0x00178A50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the open DMA tag and appends one that refers to count quadwords
 * at the given address, followed by its two free words.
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

void func_00178A50(Packet *packet, unsigned int *address, unsigned int count, unsigned int opt1, unsigned int opt2,
                   unsigned int flag)
{
    func_00178988(packet);
    *packet->current++ = flag | 0x30000000 | count;
    *packet->current++ = (unsigned int) address & 0x9FFFFFFF;
    *packet->current++ = opt1;
    *packet->current++ = opt2;
}
