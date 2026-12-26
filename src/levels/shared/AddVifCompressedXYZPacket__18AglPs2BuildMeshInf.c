/* AddVifCompressedXYZPacket__18AglPs2BuildMeshInf -- 1708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the vertex positions of the packet to the display list. When compression is on and the packet has
 * enough vertices in a small box, they are stored as 16-bit or 8-bit offsets from the lowest corner of the
 * box; otherwise as three plain floats.
 *
 * As in the retail code, the number of fraction bits, the sum of the offset and the base, and the mask of the
 * quantizer are stored and never read.
 */

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

typedef unsigned int u32;
struct sceVif1Packet;
struct AgxVertexElement;

typedef struct Box {
    PVec3 low;                              /* 0x00 */
    PVec3 high;                             /* 0x10 */
} Box;

typedef union Bits {
    float value;
    u32 bits;
} Bits;

typedef struct PacketMesh {
    char pad_00[0xC];
    Bits positionBias;                     /* 0x0C */
} PacketMesh;

typedef struct AglPs2BuildMeshInf {
    void *p00;
    struct sceVif1Packet *packet;           /* 0x04 */
    char pad_08[0x10];
    const struct AgxVertexElement *posElement; /* 0x18 */
    char pad_1C[0x20];
    unsigned char compressPositions;        /* 0x3C */
    char pad_3D[3];
    unsigned int vuAddress;                 /* 0x40 */
    unsigned int firstVertex;               /* 0x44 */
    unsigned int vertexCount;               /* 0x48 */
    char pad_4C[0xC];
    PacketMesh *mesh;                       /* 0x58 */
} AglPs2BuildMeshInf;

typedef struct UVec3 {
    u32 x, y, z;
} __attribute__((aligned(16))) UVec3;

typedef union UnpackRow {
    u32 word[4];
    float value[4];
} __attribute__((aligned(16))) UnpackRow;

/* Turns positions into offsets that the unpacker adds back in the mantissa of a float. */
typedef struct Quantizer {
    int fractionBits;                       /* 0x00 */
    float scale;                            /* 0x04 */
    float base;                             /* 0x08 */
    u32 baseBits;                           /* 0x0C */
    float offset;                           /* 0x10 */
    float total;                            /* 0x14 */
    u32 mask;                               /* 0x18 */
    Bits bias;                              /* 0x1C */
    UVec3 low;                              /* 0x20 */
    UnpackRow row;                          /* 0x30 */
} Quantizer;

extern PVec3 _10AVec3Const$ZERO;
extern void sceVif1PkAddCode(struct sceVif1Packet *packet, u32 code);
extern void sceVif1PkAddData(struct sceVif1Packet *packet, u32 data);
extern void sceVif1PkAddUpkData32N(struct sceVif1Packet *packet, const u32 *data, u32 count);
extern void *sceVif1PkReserve(struct sceVif1Packet *packet, u32 words);
extern void CalcPacketBBox__18AglPs2BuildMeshInfR8ApeAABox(AglPs2BuildMeshInf *self, Box *box);

extern void ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(AglPs2BuildMeshInf *self,
    const struct AgxVertexElement *element, unsigned int vertex, float *x, float *y, float *z);

static __inline__ float Larger(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

static __inline__ u32 FloatBits(float value)
{
    union { float f; u32 u; } bits;

    bits.f = value;
    return bits.u;
}

static __inline__ u32 UnpackUnsigned(u32 count)
{
    return (count << 16) | 0x4000;
}

static __inline__ void Prepare(Quantizer *self, u32 mask)
{
    self->offset = 16384.0f;
    self->total = self->offset + self->base;
    self->mask = mask;
}

static __inline__ void SetLow(Quantizer *self, const PVec3 *low)
{
    PVec3 moved;

    self->bias.value = -(self->offset + self->base);
    moved.v.x = low->v.x + self->offset;
    moved.v.y = low->v.y + self->offset;
    moved.v.z = low->v.z + self->offset;
    self->low.x = (u32)(moved.v.x * self->scale);
    self->low.y = (u32)(moved.v.y * self->scale);
    self->low.z = (u32)(moved.v.z * self->scale);
    self->row.word[0] = self->low.x | self->baseBits;
    self->row.word[1] = self->low.y | self->baseBits;
    self->row.word[2] = self->low.z | self->baseBits;
    self->row.value[3] = 1.0f;
}

static __inline__ void Quantize(const Quantizer *self, UVec3 *out, float x, float y, float z)
{
    x += self->offset;
    y += self->offset;
    z += self->offset;
    out->x = (u32)(x * self->scale) - self->low.x;
    out->y = (u32)(y * self->scale) - self->low.y;
    out->z = (u32)(z * self->scale) - self->low.z;
}

static __inline__ void WriteHalves(unsigned short **out, const Quantizer *quantizer, float x, float y, float z)
{
    UVec3 fixed;

    Quantize(quantizer, &fixed, x, y, z);
    *(*out)++ = fixed.x;
    *(*out)++ = fixed.y;
    *(*out)++ = fixed.z;
}

static __inline__ void WriteBytes(unsigned char **out, const Quantizer *quantizer, float x, float y, float z)
{
    UVec3 fixed;

    Quantize(quantizer, &fixed, x, y, z);
    *(*out)++ = fixed.x;
    *(*out)++ = fixed.y;
    *(*out)++ = fixed.z;
}

static __inline__ void AddRow(AglPs2BuildMeshInf *self, const Quantizer *quantizer)
{
    self->mesh->positionBias = quantizer->bias;
    sceVif1PkAddCode(self->packet, 0x30000000);
    sceVif1PkAddUpkData32N(self->packet, quantizer->row.word, 4);
    sceVif1PkAddCode(self->packet, 0x05000001);
    sceVif1PkAddCode(self->packet, 0x20000000);
    sceVif1PkAddData(self->packet, 0xC0C0C0C0);
}

void AddVifCompressedXYZPacket__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self)
{
    Box box;
    PVec3 size;
    float largest;
    int format;
    Quantizer quantizer;

    box.high.q = box.low.q = _10AVec3Const$ZERO.q;
    CalcPacketBBox__18AglPs2BuildMeshInfR8ApeAABox(self, &box);
    EeVuStore(&size, EeVuSub(EeVuLoad(&box.high), EeVuLoad(&box.low)));
    largest = Larger(size.v.z, Larger(size.v.x, size.v.y));
    format = 0;
    if (self->compressPositions) {
        if (self->vertexCount >= 12 && largest < 255.99f)
            format = 1;
        if (self->vertexCount >= 8 && largest < 0.99f)
            format = 2;
    }
    switch (format) {
    case 0:
    default: {
        float *out;
        unsigned int i;

        self->mesh->positionBias.value = 0.0f;
        sceVif1PkAddCode(self->packet, (self->vuAddress + 2) | (self->vertexCount << 16) | 0x68000000);
        out = sceVif1PkReserve(self->packet, self->vertexCount * 12 >> 2);
        for (i = 0; i < self->vertexCount; i++) {
            float x, y, z;

            ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(self, self->posElement, self->firstVertex + i, &x, &y, &z);
            *out++ = x;
            *out++ = y;
            *out++ = z;
        }
        break;
    }
    case 1: {
        unsigned short *out;
        unsigned int i;

        quantizer.fractionBits = 8;
        quantizer.scale = 256.0f;
        quantizer.base = 32768.0f;
        quantizer.baseBits = FloatBits(32768.0f);
        Prepare(&quantizer, 0xFFFF);
        SetLow(&quantizer, &box.low);
        AddRow(self, &quantizer);
        sceVif1PkAddCode(self->packet, (self->vuAddress + 2) | UnpackUnsigned(self->vertexCount) | 0x79000000);
        out = sceVif1PkReserve(self->packet, (self->vertexCount * 6 + 3) >> 2);
        for (i = 0; i < self->vertexCount; i++) {
            float x, y, z;

            ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(self, self->posElement, self->firstVertex + i, &x, &y, &z);
            WriteHalves(&out, &quantizer, x, y, z);
        }
        sceVif1PkAddCode(self->packet, 0x05000000);
        break;
    }
    case 2: {
        unsigned char *out;
        unsigned int i;

        quantizer.fractionBits = 8;
        quantizer.scale = 256.0f;
        quantizer.base = 32768.0f;
        quantizer.baseBits = FloatBits(32768.0f);
        Prepare(&quantizer, 0xFF);
        SetLow(&quantizer, &box.low);
        AddRow(self, &quantizer);
        sceVif1PkAddCode(self->packet, (self->vuAddress + 2) | UnpackUnsigned(self->vertexCount) | 0x7A000000);
        out = sceVif1PkReserve(self->packet, (self->vertexCount * 3 + 3) >> 2);
        for (i = 0; i < self->vertexCount; i++) {
            float x, y, z;

            ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(self, self->posElement, self->firstVertex + i, &x, &y, &z);
            WriteBytes(&out, &quantizer, x, y, z);
        }
        sceVif1PkAddCode(self->packet, 0x05000000);
        break;
    }
    }
}
