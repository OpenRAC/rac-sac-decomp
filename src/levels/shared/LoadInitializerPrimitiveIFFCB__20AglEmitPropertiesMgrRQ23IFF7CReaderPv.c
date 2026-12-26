/* LoadInitializerPrimitiveIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 916 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the "initializer" chunk of an emitter from an effect file: the shape
 * new particles start from, a sphere or a box, filled or only its surface,
 * with the size, the speed and the two angle ranges around the axes. The
 * emitter takes the new shape and its settings; the angles are turned from
 * degrees to radians and only used when one of them is not zero.
 * The leading byte of the chunk is read but not used. The fourth component of the size of a box is never
 * set; its half is stored in the shape with the others. The retail code also stores the halved size in a
 * temporary on the stack that it does not read.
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

/* A vector multiplied by a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

static __inline__ void SetVector(PVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

typedef struct ShapeChunk {
    unsigned char flags;                    /* 0x00, bit 0: only the surface */
    unsigned char type;                     /* 0x01, 0 sphere, 1 box */
    char pad_02[2];
    float speed;                            /* 0x04 */
    float speedVar;                         /* 0x08 */
    float axisOfstX;                        /* 0x0C */
    float axisSpreadX;                      /* 0x10 */
    float axisOfstZ;                        /* 0x14 */
    float axisSpreadZ;                      /* 0x18 */
    VEC3 size;                              /* 0x1C */
} ShapeChunk;

typedef struct PtlInit {
    unsigned short refs;                    /* 0x00 */
    const void *vtable;                     /* 0x04 */
    float speed;                            /* 0x08 */
    float speedVar;                         /* 0x0C */
    unsigned char hasAxis;                  /* 0x10 */
    float minX;                             /* 0x14 */
    float rangeX;                           /* 0x18 */
    float minZ;                             /* 0x1C */
    float rangeZ;                           /* 0x20 */
} PtlInit;

typedef struct PtlInitSphere {
    PtlInit base;                           /* 0x00 */
    float radius;                           /* 0x24 */
} PtlInitSphere;

typedef struct PtlInitBox {
    PtlInit base;                           /* 0x00 */
    PVec3 half;                             /* 0x30 */
} PtlInitBox;

typedef struct EmitProperties {
    char pad_00[0x54];
    PtlInit *init;                          /* 0x54 */
} EmitProperties;

extern const char _vt$23AglPtlInitSphereSurface[];
extern const char _vt$16AglPtlInitSphere[];
extern const char _vt$20AglPtlInitBoxSurface[];
extern const char _vt$13AglPtlInitBox[];
extern const char D_FE_00128888[];
extern const char D_FE_00128298[];
extern const char D_FE_00128920[];
extern const char D_FE_00129538[];
extern const char D_FE_00129548[];
extern const char D_FE_00129558[];
extern const char D_FE_00129568[];
extern const char D_FE_00129578[];
extern const char D_FE_00128DD8[];
extern void *memset(void *dst, int value, unsigned int size);
extern void Read__Q23IFF7CReaderRUcPCc(void *self, unsigned char *out, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(void *self, float *out, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(void *self, VEC3 *out, const char *name);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern PtlInit **__as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(PtlInit **self, PtlInit *object);

static __inline__ void ReadName(void *reader)
{
    unsigned char name;

    Read__Q23IFF7CReaderRUcPCc(reader, &name, 0);
}

static __inline__ void ReadShape(void *reader, ShapeChunk *chunk)
{
    ReadName(reader);
    Read__Q23IFF7CReaderRUcPCc(reader, &chunk->flags, D_FE_00128888);
    Read__Q23IFF7CReaderRUcPCc(reader, &chunk->type, D_FE_00128298);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk->speed, D_FE_00128920);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk->speedVar, D_FE_00129538);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk->axisOfstX, D_FE_00129548);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk->axisSpreadX, D_FE_00129558);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk->axisOfstZ, D_FE_00129568);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk->axisSpreadZ, D_FE_00129578);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &chunk->size, D_FE_00128DD8);
}

static __inline__ void InitBase(PtlInit *self)
{
    self->refs = 1;
    self->speed = 0.0f;
    self->speedVar = 0.0f;
    self->hasAxis = 0;
    self->minX = 0.0f;
    self->rangeX = 0.0f;
    self->minZ = 0.0f;
    self->rangeZ = 0.0f;
}

static __inline__ PtlInit *InitSphere(PtlInitSphere *self, float radius)
{
    InitBase(&self->base);
    self->base.vtable = _vt$16AglPtlInitSphere;
    self->radius = radius;
    return &self->base;
}

static __inline__ PtlInit *InitSphereSurface(PtlInitSphere *self, float radius)
{
    InitBase(&self->base);
    self->base.vtable = _vt$23AglPtlInitSphereSurface;
    self->radius = radius;
    return &self->base;
}

static __inline__ PtlInit *InitBox(PtlInitBox *self, const PVec3 *size)
{
    PVec3 half;

    InitBase(&self->base);
    self->base.vtable = _vt$13AglPtlInitBox;
    EeVuStore(&half, EeVuMulFloat(EeVuLoad(size), 0.5f));
    EeVuStore(&self->half, EeVuLoad(&half));
    return &self->base;
}

static __inline__ PtlInit *InitBoxSurface(PtlInitBox *self, const PVec3 *size)
{
    PVec3 half;

    InitBase(&self->base);
    self->base.vtable = _vt$20AglPtlInitBoxSurface;
    EeVuStore(&half, EeVuMulFloat(EeVuLoad(size), 0.5f));
    EeVuStore(&self->half, EeVuLoad(&half));
    return &self->base;
}

static __inline__ PtlInit *NewSphere(const ShapeChunk *chunk)
{
    PtlInitSphere *self = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(PtlInitSphere), 0, 16);

    return InitSphere(self, chunk->size.x);
}

static __inline__ PtlInit *NewSphereSurface(const ShapeChunk *chunk)
{
    PtlInitSphere *self = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(PtlInitSphere), 0, 16);

    return InitSphereSurface(self, chunk->size.x);
}

static __inline__ PtlInit *NewBox(const ShapeChunk *chunk)
{
    PtlInitBox *self = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(PtlInitBox), 0, 16);
    PVec3 size;

    SetVector(&size, chunk->size.x, chunk->size.y, chunk->size.z);
    return InitBox(self, &size);
}

static __inline__ PtlInit *NewBoxSurface(const ShapeChunk *chunk)
{
    PtlInitBox *self = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(PtlInitBox), 0, 16);
    PVec3 size;

    SetVector(&size, chunk->size.x, chunk->size.y, chunk->size.z);
    return InitBoxSurface(self, &size);
}

static __inline__ void Release(PtlInit *self)
{
    self->refs--;
}

static __inline__ void SetSpeed(PtlInit *self, float speed, float speedVar)
{
    self->speed = speed;
    self->speedVar = speedVar;
}

static __inline__ void SetAxis(PtlInit *self, float ofstX, float spreadX, float ofstZ, float spreadZ)
{
    self->hasAxis = ofstX != 0.0f || spreadX != 0.0f || ofstZ != 0.0f || spreadZ != 0.0f;
    self->minX = (ofstX - spreadX * 0.5f) * 0.017453294f;
    self->rangeX = spreadX * 0.017453294f;
    self->minZ = (ofstZ - spreadZ * 0.5f) * 0.017453294f;
    self->rangeZ = spreadZ * 0.017453294f;
}

int LoadInitializerPrimitiveIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(void *reader, EmitProperties *properties)
{
    ShapeChunk chunk;

    memset(&chunk, 0, sizeof(chunk));
    ReadShape(reader, &chunk);
    switch (chunk.type) {
    case 0:
        if (chunk.flags & 1) {
            __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(&properties->init, NewSphereSurface(&chunk));
        } else {
            __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(&properties->init, NewSphere(&chunk));
        }
        break;
    case 1:
        if (chunk.flags & 1) {
            __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(&properties->init, NewBoxSurface(&chunk));
        } else {
            __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(&properties->init, NewBox(&chunk));
        }
        break;
    default:
        return 0;
    }
    Release(properties->init);
    SetSpeed(properties->init, chunk.speed, chunk.speedVar);
    SetAxis(properties->init, chunk.axisOfstX, chunk.axisSpreadX, chunk.axisOfstZ, chunk.axisSpreadZ);
    return 1;
}
