/* sceGifPkCnt -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the current DMA tag and starts a new one of type cnt.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned long *pGifTag;
} sceGifPacket;

extern unsigned int *sceGifPkTerminate(sceGifPacket *packet);

void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag)
{
    packet->pDmaTag = sceGifPkTerminate(packet);
    *packet->pCurrent++ = flag | 0x10000000;
    *packet->pCurrent++ = 0;
    *packet->pCurrent++ = opt1;
    *packet->pCurrent++ = opt2;
}
