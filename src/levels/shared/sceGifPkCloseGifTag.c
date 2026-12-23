/* sceGifPkCloseGifTag -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open GIF tag: adds the loop count computed from the data written
 * since the tag, then pads the packet with zeros to a 16-byte boundary.
 */

typedef struct {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned int *pDmaTag;
    unsigned long *pGifTag;
} sceGifPacket;

void sceGifPkCloseGifTag(sceGifPacket *packet)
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
