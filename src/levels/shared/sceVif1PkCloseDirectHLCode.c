/* sceVif1PkCloseDirectHLCode -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open DIRECTHL code: adds the quadword count of its data to the
 * VIF code word and forgets the code.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
} sceVif1Packet;

void sceVif1PkCloseDirectHLCode(sceVif1Packet *packet)
{
    unsigned int size;
    unsigned int *p = packet->pCurrent;

    p--;
    size = p - packet->pVifCode;

    *packet->pVifCode += size / 4;
    packet->pVifCode = 0;
}
