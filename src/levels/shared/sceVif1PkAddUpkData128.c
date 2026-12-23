/* sceVif1PkAddUpkData128 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds one 128-bit value to the packet as four words.
 */

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
} sceVif1Packet;

void sceVif1PkAddUpkData128(sceVif1Packet *packet, u128 data)
{
    unsigned long lo = ((unsigned long *)&data)[0];
    unsigned long hi = ((unsigned long *)&data)[1];

    *packet->pCurrent++ = lo;
    *packet->pCurrent++ = lo >> 32;
    *packet->pCurrent++ = hi;
    *packet->pCurrent++ = hi >> 32;
}
