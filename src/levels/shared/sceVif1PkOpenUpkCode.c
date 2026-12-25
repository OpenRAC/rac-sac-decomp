/* sceVif1PkOpenUpkCode -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an unpack code in a packet: writes the cycle code and the unpack code, remembers where the unpack
 * code is, and prepares the factors that turn the packet size into the number of vectors.
 */

typedef unsigned int u32;

typedef struct sceVif1Packet {
    u32 *pCurrent;                  /* 0x00 */
    u32 *pBase;                     /* 0x04 */
    void *pDmaTag;                  /* 0x08 */
    u32 *pVifCode;                  /* 0x0C */
    u32 numlen;                     /* 0x10 */
} sceVif1Packet;

static __inline__ u32 CycleCode(u32 cl, u32 wl)
{
    u32 code = 0x01000000 | cl;

    return (wl << 8) | code;
}

void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned short address, u32 command, u32 cl, u32 wl)
{
    u32 width;
    u32 write;
    u32 cycle;

    *packet->pCurrent++ = CycleCode(cl, wl);
    packet->pVifCode = packet->pCurrent;
    *packet->pCurrent++ = (command << 24) | address;
    cycle = cl != 0 ? cl : 256;
    write = wl != 0 ? wl : 256;
    width = (32 >> (command & 3)) * (((command >> 2) & 3) + 1);
    if (cycle >= write) {
        packet->numlen = 0x10000 | width;
    } else {
        width *= cycle;
        packet->numlen = (write << 16) | width;
    }
}
