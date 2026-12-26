/* sceGifPkAddGsAD -- 36 bytes.
 *
 * A function of the boot executable at 0x00178780; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a register write to a packet: the 64-bit data, then the register
 * address.
 */

typedef struct {
    unsigned long long *current;    /* 0x00 */
    unsigned int *base;       /* 0x04 */
    unsigned int *dmaTag;     /* 0x08 */
    unsigned long long *gifTag;     /* 0x0C */
} Packet;

void sceGifPkAddGsAD(Packet *packet, unsigned int address, unsigned long long data)
{
    unsigned long long *current = packet->current;

    *current++ = data;
    *current++ = address;
    packet->current = current;
}
