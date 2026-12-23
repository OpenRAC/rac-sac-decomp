/* sceVif1PkRef -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the open tag and appends a DMA ref tag with its address and two
 * option words.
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

void sceVif1PkRef(sceVif1Packet *packet, void *addr, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag)
{
    sceVif1PkTerminate(packet);
    size |= 0x30000000;
    *packet->pCurrent++ = flag | size;
    *packet->pCurrent++ = (unsigned int)addr & 0x9FFFFFFF;
    *packet->pCurrent++ = opt1;
    *packet->pCurrent++ = opt2;
}
