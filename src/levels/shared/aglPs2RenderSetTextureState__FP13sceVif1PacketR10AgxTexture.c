/* aglPs2RenderSetTextureState__FP13sceVif1PacketR10AgxTexture -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the default render state and the registers of a texture to a packet.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef union {
    unsigned long long d[2];
    u128 q;
} GifTag;

extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u128 tag);
extern void sceVif1PkAddGsAD(sceVif1Packet *packet, int addr, unsigned long long data);
extern void sceVif1PkCloseGifTag(sceVif1Packet *packet);
extern void sceVif1PkCloseDirectCode(sceVif1Packet *packet);

typedef struct {
    unsigned long long unk_00;
    unsigned long long tex0;      /* 0x08 */
    unsigned long long tex1;      /* 0x10 */
    unsigned long long miptbp1;   /* 0x18 */
} AgxTexture;

void aglPs2RenderSetTextureState__FP13sceVif1PacketR10AgxTexture(sceVif1Packet *packet, AgxTexture *texture)
{
    GifTag tag;

    tag.d[0] = 0x1000000000008000LL;
    tag.d[1] = 0xE;
    sceVif1PkCnt(packet, 0);
    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);
    sceVif1PkOpenGifTag(packet, tag.q);
    sceVif1PkAddGsAD(packet, 0x3F, 1);
    sceVif1PkAddGsAD(packet, 0x1A, 0);
    sceVif1PkAddGsAD(packet, 0x1B, 0x5C);
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000064LL);
    sceVif1PkAddGsAD(packet, 0x47, 0x50000);
    sceVif1PkAddGsAD(packet, 0x08, 0);
    sceVif1PkAddGsAD(packet, 0x06, texture->tex0);
    sceVif1PkAddGsAD(packet, 0x14, texture->tex1);
    sceVif1PkAddGsAD(packet, 0x34, texture->miptbp1);
    sceVif1PkCloseGifTag(packet);
    sceVif1PkCloseDirectCode(packet);
    sceVif1PkAddCode(packet, 0x13000000);
}
