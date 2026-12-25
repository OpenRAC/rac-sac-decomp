/* func_00178F18 -- 48 bytes.
 *
 * A function of the boot executable at 0x00178F18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a GS register write in address and data form: the 64-bit value,
 * the register address and a zero word.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178F18(Packet *packet, unsigned int address, unsigned long data)
{
    *packet->current++ = data;
    *packet->current++ = data >> 32;
    *packet->current++ = address;
    *packet->current++ = 0;
}
