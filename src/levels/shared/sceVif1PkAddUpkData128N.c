/* sceVif1PkAddUpkData128N -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an array of 128-bit values to the packet, four words each.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
} sceVif1Packet;

void sceVif1PkAddUpkData128N(sceVif1Packet *packet, unsigned long *data, unsigned int count)
{
    unsigned long lo;
    unsigned long hi;

    while (count--) {
        lo = *data++;
        hi = *data++;
        *packet->pCurrent++ = lo;
        *packet->pCurrent++ = lo >> 32;
        *packet->pCurrent++ = hi;
        *packet->pCurrent++ = hi >> 32;
    }
}
