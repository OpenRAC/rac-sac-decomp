/* func_00178BB0 -- 144 bytes.
 *
 * A function of the boot executable at 0x00178BB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a VIF unpack: writes the STCYCL code and the UNPACK code, then
 * notes how many bits of data one step takes and how many vectors it
 * writes, for the function that closes it. A cycle length of 0 means 256.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned int *vifCode; /* 0x0C */
    unsigned int numLen;   /* 0x10 */
    unsigned long *gifTag; /* 0x14 */
} Packet;

void func_00178BB0(Packet *packet, unsigned int address, unsigned int command, unsigned int cl, unsigned int wl)
{
    unsigned int length;
    unsigned int vectors;
    unsigned int bits;
    unsigned int step;

    *packet->current++ = (wl << 8) | 0x01000000 | cl;
    packet->vifCode = packet->current;
    *packet->current++ = (command << 24) | (address & 0xFFFF);
    length = cl != 0 ? cl : 256;
    vectors = wl != 0 ? wl : 256;
    bits = (32 >> (command & 3)) * (((command >> 2) & 3) + 1);
    if (length >= vectors) {
        step = 0x10000;
    } else {
        bits *= length;
        step = vectors << 16;
    }
    packet->numLen = step | bits;
}
