/* sceGifPkRef -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open GIF tag and appends a DMA ref tag, which points at data
 * outside the packet, together with its two VIF codes. The write position that
 * closing the tag returns is not used.
 */

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x00 */
} sceGifPacket;

extern unsigned int *sceGifPkTerminate(sceGifPacket *pPacket);

void sceGifPkRef(sceGifPacket *pPacket, unsigned int addr, unsigned int size,
                 unsigned int opt1, unsigned int opt2, unsigned int flag)
{
    sceGifPkTerminate(pPacket);
    *pPacket->pCurrent++ = 0x30000000 | flag | size;
    *pPacket->pCurrent++ = addr & 0x9FFFFFFF;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}
