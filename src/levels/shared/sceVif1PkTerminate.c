/* sceVif1PkTerminate -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pads the packet with zero words up to a quadword boundary and adds the
 * quadwords written since the open DMA tag to that tag's count. Closes the tag
 * and returns the current write position.
 */

typedef struct sceVif1Packet {
    unsigned int *pCurrent;         /* 0x00 */
    unsigned int *pBase;            /* 0x04 */
    unsigned int *pDmaTag;          /* 0x08 */
    unsigned int *pVifCode;         /* 0x0C */
} sceVif1Packet;

unsigned int *sceVif1PkTerminate(sceVif1Packet *packet)
{
    unsigned int *current = packet->pCurrent;
    unsigned int *tag = packet->pDmaTag;

    while ((unsigned int)current & 0xC) {
        *current++ = 0;
    }
    if (tag != 0) {
        int count = (((int)current - (int)tag) >> 4) - 1;

        *tag += count;
    }
    packet->pCurrent = current;
    packet->pDmaTag = 0;
    return current;
}
