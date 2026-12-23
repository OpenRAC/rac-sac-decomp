/* sceVif1PkAlign -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pads the packet with zero words up to the next position that lies the given
 * number of words after a boundary of 2^align words.
 */

typedef struct {
    unsigned int *pCurrent;
} sceVif1Packet;

void sceVif1PkAlign(sceVif1Packet *packet, unsigned int align, unsigned int words)
{
    unsigned int mask = 0xFFFFFFFF >> (32 - ((align + 2) & 31));
    unsigned int end = ((unsigned int)packet->pCurrent & ~mask) + words * 4;

    if (end < (unsigned int)packet->pCurrent) {
        end += mask + 1;
    }
    while ((unsigned int)packet->pCurrent < end) {
        *packet->pCurrent++ = 0;
    }
}
