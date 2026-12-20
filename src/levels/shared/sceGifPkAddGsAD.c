/* sceGifPkAddGsAD -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends one A+D pair (data, then the GS register address) to a GIF packet.
 */

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x00 */
} sceGifPacket;

void sceGifPkAddGsAD(sceGifPacket *pPacket, unsigned int addr, unsigned long long data)
{
    unsigned int *p = pPacket->pCurrent;

    *(unsigned long long *)p = data;
    p += 2;
    *(unsigned long long *)p = (unsigned long long)addr;
    p += 2;
    pPacket->pCurrent = p;
}
