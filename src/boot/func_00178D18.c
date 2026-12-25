/* func_00178D18 -- 24 bytes.
 *
 * A function of the boot executable at 0x00178D18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a GIF tag and remembers it as the open one.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Packet {
    u128 *current;         /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    u128 *gifTag;          /* 0x14 */
} Packet;

void func_00178D18(Packet *packet, u128 tag)
{
    packet->gifTag = packet->current;
    *packet->current++ = tag;
}
