/* sceGifPkAddGsData -- 40 bytes.
 *
 * A function of the boot executable at 0x00178758; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a 64-bit value to a packet as two words, the low one first.
 */

typedef struct {
    unsigned int *current;    /* 0x00 */
    unsigned int *base;       /* 0x04 */
    unsigned int *dmaTag;     /* 0x08 */
    unsigned int *gifTag;     /* 0x0C */
} Packet;

void sceGifPkAddGsData(Packet *packet, long long value)
{
    *packet->current++ = value;
    *packet->current++ = value >> 32;
}
