/* sceVif1PkAddUpkData64 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a 64-bit value to the packet as two words, low word first, and
 * advances the cursor past them.
 */

typedef struct sceVif1Packet {
    unsigned int *pCurrent;         /* 0x0 */
} sceVif1Packet;

void sceVif1PkAddUpkData64(sceVif1Packet *pPacket, unsigned long data)
{
    *pPacket->pCurrent++ = (unsigned int)data;
    *pPacket->pCurrent++ = (unsigned int)(data >> 32);
}
