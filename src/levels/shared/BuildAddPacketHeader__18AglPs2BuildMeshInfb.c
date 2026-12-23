/* BuildAddPacketHeader__18AglPs2BuildMeshInfb -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a VU1 packet of a mesh: writes the GIF tag for its vertices and, when
 * asked to, the bounding sphere of the packet in front of it.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet {
    u32 *pCurrent;                  /* 0x00 */
} sceVif1Packet;

typedef struct AglPs2BuildMeshInf {
    int unk_00;
    sceVif1Packet *packet;          /* 0x04 */
    char pad_08[0x38];
    u32 vuAddress;                  /* 0x40 */
    u32 firstVert;                  /* 0x44 */
    u32 packetVerts;                /* 0x48 */
    u32 flags;                      /* 0x4C */
    int primType;                   /* 0x50 */
    u32 prim;                       /* 0x54 */
    u32 *gifTag;                    /* 0x58 */
} AglPs2BuildMeshInf;

typedef struct ApeAABox {
    u128 min;                       /* 0x00 */
    u128 max;                       /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    u128 centerRadius;              /* 0x00 */
} ApeSphere;

/* Texture coordinate, color and position. */
#define GIF_REGS_ST_RGBAQ_XYZF2 0x512

extern const u128 _10AVec3Const$ZERO;

extern void sceVif1PkOpenUpkCode(sceVif1Packet *packet, u16 address, u32 command, u32 wl, u32 cl);
extern void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
extern void sceVif1PkAddUpkData64(sceVif1Packet *packet, u64 data);
extern void *sceVif1PkReserve(sceVif1Packet *packet, u32 words);
extern int IsTriMesh__C18AglPs2BuildMeshInf(const AglPs2BuildMeshInf *self);
extern void CalcPacketBBox__18AglPs2BuildMeshInfR8ApeAABox(AglPs2BuildMeshInf *self, ApeAABox *box);
extern ApeSphere *__9ApeSphereRC8ApeAABox(ApeSphere *self, const ApeAABox *box);
extern void *memcpy(void *dst, const void *src, u32 size);

static __inline__ u64 MakeGifTag(u64 nloop, u64 eop, u64 pre, u64 prim, u64 flg, u64 nreg)
{
    return nloop | (eop << 15) | ((pre << 46) | (prim << 47)) | (flg << 58) | (nreg << 60);
}

static __inline__ void WriteData(void *out, const void *data, u32 size)
{
    memcpy(out, data, size);
}

static __inline__ void InitBox(ApeAABox *box)
{
    box->max = box->min = _10AVec3Const$ZERO;
}

void BuildAddPacketHeader__18AglPs2BuildMeshInfb(AglPs2BuildMeshInf *self, int addSphere)
{
    void *sphereOut;

    sceVif1PkOpenUpkCode(self->packet, self->vuAddress, 0x6C, 4, 4);

    sphereOut = 0;
    if (addSphere) {
        sphereOut = sceVif1PkReserve(self->packet, 4);
        self->vuAddress++;
    }

    self->gifTag = self->packet->pCurrent;
    sceVif1PkAddUpkData64(self->packet, MakeGifTag(self->packetVerts, 1, 1, self->prim | 0x58, 0, 3));
    sceVif1PkAddUpkData64(self->packet, GIF_REGS_ST_RGBAQ_XYZF2);
    self->vuAddress++;
    sceVif1PkCloseUpkCode(self->packet);

    if (!IsTriMesh__C18AglPs2BuildMeshInf(self))
        self->flags |= 1;

    if (sphereOut != 0) {
        ApeAABox box;
        ApeSphere sphere;

        InitBox(&box);
        CalcPacketBBox__18AglPs2BuildMeshInfR8ApeAABox(self, &box);
        __9ApeSphereRC8ApeAABox(&sphere, &box);
        WriteData(sphereOut, &sphere, sizeof(sphere));
    }
}
