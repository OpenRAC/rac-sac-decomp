/* aglPs2RenderBeginState__FP13sceVif1Packet -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the VIF1 packet for a render pass: counts the packet when its
 * counter is clear, aligns it, opens a direct-code section and writes a
 * one-register GIF tag.
 */

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct sceVif1Packet sceVif1Packet;

struct sceVif1Packet
{
    char pad_00[0x8];
    int count;                                  /* 0x08 */
};

extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 tag);

void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet)
{
    unsigned long long tag[2] __attribute__((aligned(16)));

    if (packet->count == 0)
        sceVif1PkCnt(packet, 0);
    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);
    tag[0] = 0x1000000000008000ULL;
    tag[1] = 0xE;
    sceVif1PkOpenGifTag(packet, *(u_long128 *)tag);
}
