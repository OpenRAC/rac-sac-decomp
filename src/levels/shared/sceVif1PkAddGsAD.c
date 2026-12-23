/* sceVif1PkAddGsAD -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a GS register write to the packet: the 64-bit value, then the register
 * number.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
} sceVif1Packet;

void sceVif1PkAddGsAD(sceVif1Packet *packet, unsigned int reg, unsigned long value)
{
    *packet->pCurrent++ = value;
    *packet->pCurrent++ = value >> 32;
    *packet->pCurrent++ = reg;
    *packet->pCurrent++ = 0;
}
