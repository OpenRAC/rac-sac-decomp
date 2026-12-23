/* sceVif1PkCloseGifTag -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open GIF tag: adds the loop count computed from the data size,
 * format and register count, then pads the packet to a quadword with zeros.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
} sceVif1Packet;

void sceVif1PkCloseGifTag(sceVif1Packet *packet)
{
    unsigned long *tag = packet->pGifTag;
    unsigned int *p;
    unsigned long v = *tag;
    unsigned int size = (unsigned long *)packet->pCurrent - tag - 2;
    unsigned int nreg;
    unsigned long flg = (v >> 58) & 3;

    if (flg != 1) {
        size >>= 1;
    }
    if (flg != 2) {
        nreg = v >> 60;
        if (nreg == 0) {
            nreg = 16;
        }
        size = (size + nreg - 1) / nreg;
    }
    *tag = v + size;
    packet->pGifTag = 0;
    p = packet->pCurrent;
    while ((unsigned int)p & 0xC) {
        *p++ = 0;
    }
    packet->pCurrent = p;
}
