/* sceVif1PkEnd -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open DMA tag and starts an "end" tag with the given option bits.
 * The tag's address word is cleared and no VIF code is left open.
 */

typedef struct sceVif1Packet {
    unsigned int *pCurrent;         /* 0x00 */
    unsigned int *pBase;            /* 0x04 */
    unsigned int *pDmaTag;          /* 0x08 */
    unsigned int *pVifCode;         /* 0x0C */
} sceVif1Packet;

extern unsigned int *sceVif1PkTerminate(sceVif1Packet *packet);

void sceVif1PkEnd(sceVif1Packet *packet, unsigned int option)
{
    packet->pDmaTag = sceVif1PkTerminate(packet);
    packet->pVifCode = 0;
    *packet->pCurrent++ = option | 0x70000000;
    *packet->pCurrent++ = 0;
}
