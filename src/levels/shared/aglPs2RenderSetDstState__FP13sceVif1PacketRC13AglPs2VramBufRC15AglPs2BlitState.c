/* aglPs2RenderSetDstState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the destination-state GS registers to a VIF1 packet: a fixed register
 * write, then, unless the blit state's flag bit 1 is set, a packed value built
 * from the VRAM buffer fields and the blit state's frame/format byte.
 */

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglPs2VramBuf AglPs2VramBuf;
typedef struct AglPs2BlitState AglPs2BlitState;

extern void sceVif1PkAddGsAD(sceVif1Packet *pkt, int addr, unsigned long long data);

void aglPs2RenderSetDstState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(sceVif1Packet *pkt,
                                                                                    const AglPs2VramBuf *buf,
                                                                                    const AglPs2BlitState *st)
{
    unsigned int v;
    unsigned int w0;
    unsigned int w18;
    unsigned char flags;

    sceVif1PkAddGsAD(pkt, 0x1A, 1);
    flags = *(unsigned char *)((char *)st + 0x4);
    if ((flags & 2) != 0) {
        return;
    }
    v = *(unsigned int *)((char *)buf + 0x4) >> 6;
    if (v == 0) {
        v = 1;
    }
    w0 = *(unsigned int *)((char *)buf + 0x0);
    w18 = *(unsigned int *)((char *)buf + 0x18);
    sceVif1PkAddGsAD(pkt, 0x4C,
                     (unsigned long long)(w0 >> 11) | ((unsigned long long)v << 16) | ((unsigned long long)w18 << 24));
}
