/* sceGifPkAddGsData -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends one 64-bit data word to a GIF packet as two 32-bit halves.
 */

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x0 */
} sceGifPacket;

void sceGifPkAddGsData(sceGifPacket *pPacket, unsigned long data)
{
    *pPacket->pCurrent++ = (unsigned int)data;
    *pPacket->pCurrent++ = (unsigned int)(data >> 32);
}
