/* func_00178C90 -- 88 bytes.
 *
 * A function of the boot executable at 0x00178C90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Aligns the packet so that the data behind the next word start on a
 * quadword and opens a VIF DIRECT code there, with the code's interrupt bit
 * when the second argument is set.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

extern void func_00178DD8(Packet *packet, unsigned int bits, unsigned int position);

void func_00178C90(Packet *packet, int stall)
{
    func_00178DD8(packet, 2, 3);
    packet->vifCode = packet->current;
    *packet->current++ = stall ? 0xD0000000 : 0x50000000;
}
