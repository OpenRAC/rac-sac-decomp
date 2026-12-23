/* sceVif1PkCall -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open DMA tag and starts a "call" tag with the given option bits and
 * address. No VIF code is left open.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
} sceVif1Packet;

extern unsigned int *sceVif1PkTerminate(sceVif1Packet *packet);

void sceVif1PkCall(sceVif1Packet *packet, void *addr, unsigned int flag)
{
    packet->pDmaTag = sceVif1PkTerminate(packet);
    *packet->pCurrent++ = flag | 0x50000000;
    *packet->pCurrent++ = (unsigned int)addr & 0x9FFFFFFF;
    packet->pVifCode = 0;
}
