/* sceVif1PkOpenDirectCode -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a VIF DIRECT code: aligns the packet so that the data after the code
 * starts on a quadword, writes the code, with the interrupt bit when
 * requested, and remembers where it is.
 */

typedef struct sceVif1Packet {
    unsigned int *pCurrent;         /* 0x00 */
    unsigned int *pBase;            /* 0x04 */
    unsigned int *pDmaTag;          /* 0x08 */
    unsigned int *pVifCode;         /* 0x0C */
} sceVif1Packet;

extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);

void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int interrupt)
{
    sceVif1PkAlign(packet, 2, 3);
    packet->pVifCode = packet->pCurrent;
    *packet->pCurrent++ = interrupt ? 0xD0000000 : 0x50000000;
}
