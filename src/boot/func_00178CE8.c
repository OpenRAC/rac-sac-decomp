/* func_00178CE8 -- 44 bytes.
 *
 * A function of the boot executable at 0x00178CE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a VIF DIRECT code: adds the number of quadwords written since it
 * was opened.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178CE8(Packet *packet)
{
    unsigned int *last = packet->current - 1;
    unsigned int words = last - packet->vifCode;

    *packet->vifCode += words >> 2;
    packet->vifCode = 0;
}
