/* sceVif1PkAddUpkData32N -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an array of words to the packet.
 */

typedef struct {
    unsigned int *pCurrent;
} sceVif1Packet;

void sceVif1PkAddUpkData32N(sceVif1Packet *packet, unsigned int *data, unsigned int count)
{
    while (count--) {
        *packet->pCurrent++ = *data++;
    }
}
