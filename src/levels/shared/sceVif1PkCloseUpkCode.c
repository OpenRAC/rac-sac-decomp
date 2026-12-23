/* sceVif1PkCloseUpkCode -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open UNPACK code: adds the number of unpacked vectors to the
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

void sceVif1PkCloseUpkCode(sceVif1Packet *packet)
{
    unsigned int size;
    unsigned int *p = packet->pCurrent;

    p--;
    size = p - packet->pVifCode;

    *packet->pVifCode += (packet->numlen & 0xFFFF0000) * (size * 32 / (packet->numlen & 0xFFFF));
    packet->pVifCode = 0;
}
