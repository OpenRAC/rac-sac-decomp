/* LoadMoverNewtonianIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the force of a Newtonian particle mover, gives the emission properties
 * a new mover and stores the force in it.
 */

typedef unsigned int u32;
typedef struct CReader CReader;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union VEC4 {
    struct {
        float x, y, z, w;
    } f;
    u128 q;
} VEC4;

typedef struct AglPtlMover {
    short refCount;                         /* 0x00 */
    const void *vtable;                     /* 0x04 */
    VEC4 force;                             /* 0x10 */
} AglPtlMover;

typedef struct AglPtlMoverPtr {
    AglPtlMover *object;
} AglPtlMoverPtr;

typedef struct AglEmitProperties {
    char pad_00[0x60];
    AglPtlMoverPtr mover;                   /* 0x60 */
} AglEmitProperties;

extern void *memset(void *dst, int value, u32 size);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(CReader *reader, Float3 *value, const char *name);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int alignment);
extern AglPtlMoverPtr *__as__t10ApeTRefPtr1Z11AglPtlMoverP11AglPtlMover(AglPtlMoverPtr *self, AglPtlMover *object);
extern const char _vt$11AglPtlMover[];
extern const char D_FE_00129588[];

static __inline__ void SetVector(VEC4 *v, float x, float y, float z)
{
    v->f.x = x;
    v->f.y = y;
    v->f.z = z;
}

static __inline__ void ZeroVector(VEC4 *v)
{
    v->f.x = v->f.y = v->f.z = 0.0f;
}

static __inline__ AglPtlMover *ConstructMover(AglPtlMover *self)
{
    self->refCount = 1;
    self->vtable = _vt$11AglPtlMover;
    ZeroVector(&self->force);
    return self;
}

int LoadMoverNewtonianIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    AglEmitProperties *props = parent;
    Float3 value;
    VEC4 force;

    memset(&value, 0, sizeof(Float3));
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &value, D_FE_00129588);
    __as__t10ApeTRefPtr1Z11AglPtlMoverP11AglPtlMover(&props->mover,
        ConstructMover(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglPtlMover), 0, 16)));
    props->mover.object->refCount--;
    SetVector(&force, value.x, value.y, value.z);
    props->mover.object->force.q = force.q;
    return 1;
}
