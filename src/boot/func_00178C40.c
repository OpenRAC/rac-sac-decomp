/* func_00178C40 -- 80 bytes.
 *
 * A function of the boot executable at 0x00178C40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a VIF unpack: works out from the data written since it was opened
 * how many vectors it holds and adds that number to its code.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178C40(Packet *packet)
{
    unsigned int *last = packet->current - 1;
    unsigned int count = ((last - packet->vifCode) * 32) / (packet->numLen & 0xFFFF);

    *packet->vifCode += (packet->numLen & 0xFFFF0000) * count;
    packet->vifCode = 0;
}
