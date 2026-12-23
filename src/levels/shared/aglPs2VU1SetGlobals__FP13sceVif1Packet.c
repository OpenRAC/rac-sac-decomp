/* aglPs2VU1SetGlobals__FP13sceVif1Packet -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads the constants shared by the VU1 programs: the GIF tags and GS
 * register settings, and three light vectors scaled to the GS colour range.
 */

typedef unsigned int u_long128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef union AVec4 {
    struct {
        float x, y, z, w;
    } v;
    u_long128 qword;
} AVec4;

typedef union GifData {
    u_long128 qword;
    unsigned long long part[2];
} GifData;

typedef struct AglVU1Lights {
    AVec3 field_00;  /* 0x00 */
    AVec3 field_10;  /* 0x10 */
    AVec4 field_20;  /* 0x20 */
} AglVU1Lights;

#define GIF_TAG(nloop, eop, pre, prim, flg, nreg)                              \
    ((unsigned long long)(nloop) | ((unsigned long long)(eop) << 15) |         \
     ((unsigned long long)(pre) << 46) | ((unsigned long long)(prim) << 47) |  \
     ((unsigned long long)(flg) << 58) | ((unsigned long long)(nreg) << 60))

extern AglVU1Lights D_FE_00225410;

extern AVec4 *__as__5AVec4RC5AVec3(AVec4 *self, const AVec3 *v);
extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned int addr, unsigned int cmd, unsigned int cl,
                                 unsigned int wl);
extern void sceVif1PkAddUpkData128(sceVif1Packet *packet, u_long128 data);
extern void sceVif1PkAddUpkData128N(sceVif1Packet *packet, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(sceVif1Packet *packet);

void aglPs2VU1SetGlobals__FP13sceVif1Packet(sceVif1Packet *packet)
{
    GifData primTag;
    GifData eopTag;
    GifData adTag;
    GifData nopData;
    GifData context[6];
    AVec4 scaled[3];
    AVec4 light0;
    AVec4 light1;
    AVec4 light2;

    primTag.part[0] = GIF_TAG(0, 1, 1, 0x5D, 0, 3);
    primTag.part[1] = 0x512;

    eopTag.part[0] = GIF_TAG(0, 1, 0, 0, 0, 1);
    eopTag.part[1] = 0xF;
    adTag.part[0] = GIF_TAG(1, 1, 0, 0, 0, 1);
    adTag.part[1] = 0xE;
    nopData.part[0] = 0;
    nopData.part[1] = 0xF;

    context[0].part[0] = GIF_TAG(1, 1, 0, 0, 0, 2);
    context[0].part[1] = 0xEE;
    context[1].part[0] = 0x5C;
    context[1].part[1] = 0x1B;
    context[2].part[0] = 0;
    context[2].part[1] = 0x16;
    context[3].part[0] = GIF_TAG(1, 1, 0, 0, 0, 2);
    context[3].part[1] = 0xEE;
    context[4].part[0] = 0x25C;
    context[4].part[1] = 0x1B;
    context[5].part[0] = 0;
    context[5].part[1] = 0x17;

    __as__5AVec4RC5AVec3(&light0, &D_FE_00225410.field_00);
    __as__5AVec4RC5AVec3(&light1, &D_FE_00225410.field_10);
    light2.qword = D_FE_00225410.field_20.qword;

    scaled[0].v.x = light0.v.x * 128.0f;
    scaled[0].v.y = light0.v.y * 128.0f;
    scaled[0].v.z = light0.v.z * 128.0f;
    scaled[0].v.w = 0.0f;
    scaled[1].v.x = light1.v.x * 128.0f;
    scaled[1].v.y = light1.v.y * 128.0f;
    scaled[1].v.z = light1.v.z * 128.0f;
    scaled[1].v.w = 0.0f;
    scaled[2].v.x = light2.v.x;
    scaled[2].v.y = light2.v.y;
    scaled[2].v.z = light2.v.z;
    scaled[2].v.w = 0.0f;

    sceVif1PkCnt(packet, 0);
    sceVif1PkAddCode(packet, 0x13000000);
    sceVif1PkAddCode(packet, 0);

    sceVif1PkOpenUpkCode(packet, 0x3F2, 0x6C, 4, 4);
    sceVif1PkAddUpkData128(packet, eopTag.qword);
    sceVif1PkAddUpkData128(packet, adTag.qword);
    sceVif1PkAddUpkData128(packet, nopData.qword);
    sceVif1PkAddUpkData128N(packet, context, 6);
    sceVif1PkAddUpkData128N(packet, scaled, 3);
    sceVif1PkCloseUpkCode(packet);

    sceVif1PkOpenUpkCode(packet, 0x3C2, 0x6C, 4, 4);
    sceVif1PkAddUpkData128(packet, primTag.qword);
    sceVif1PkCloseUpkCode(packet);

    sceVif1PkOpenUpkCode(packet, 0x3CF, 0x6C, 4, 4);
    sceVif1PkAddUpkData128(packet, primTag.qword);
    sceVif1PkCloseUpkCode(packet);
}
