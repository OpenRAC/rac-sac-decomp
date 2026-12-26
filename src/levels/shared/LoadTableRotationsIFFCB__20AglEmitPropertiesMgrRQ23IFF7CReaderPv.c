/* LoadTableRotationsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the rotation of the particles of an emitter: the axis, how much it varies and a table of
 * angles in degrees. The angles are kept in radians, each one as the sum of those before it.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct CReader CReader;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct AglPtlRotator {
    short refCount;                 /* 0x00 */
    const void *vtable;             /* 0x04 */
    AVec3 axis;                     /* 0x10 */
    float variance;                 /* 0x20 */
    unsigned int angleCount;        /* 0x24 */
    float angles[16];               /* 0x28 */
} AglPtlRotator;

typedef struct AglPtlRotatorPtr {
    AglPtlRotator *object;          /* 0x00 */
} AglPtlRotatorPtr;

typedef struct AglEmitProperties {
    char pad_00[0x64];
    AglPtlRotatorPtr rotator;       /* 0x64 */
} AglEmitProperties;

typedef struct RotationRecord {
    Float3 axis;                    /* 0x00 */
    float variance;                 /* 0x0C */
} RotationRecord;

extern const AVec3 _10AVec3Const$UNIT_Z;
extern const char _vt$13AglPtlRotator[];
extern const char D_FE_001295C0[];
extern const char D_FE_001295B0[];
extern const char D_FE_001297C8[];
extern void *memset(void *dst, int value, unsigned int size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(CReader *reader, Float3 *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern unsigned int GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *reader);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglPtlRotatorPtr *__as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(AglPtlRotatorPtr *self, AglPtlRotator *object);
extern AVec3 *__ml__FRC5AVec3f(AVec3 *out, const AVec3 *a, float scale);
extern AVec3 *__as__5AVec3RC5AVec3(AVec3 *self, const AVec3 *a);

static __inline__ AglPtlRotator *Construct(AglPtlRotator *self)
{
    self->refCount = 1;
    self->vtable = _vt$13AglPtlRotator;
    self->variance = 0.0f;
    self->angleCount = 0;
    return self;
}

static __inline__ void Adopt(AglPtlRotatorPtr *ref, AglPtlRotator *object)
{
    __as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(ref, object);
    ref->object->refCount--;
}

static __inline__ void SetUnit(AVec3 *out, const AVec3 *a, float lengthSq)
{
    AVec3 unit;

    __ml__FRC5AVec3f(&unit, a, EeRsqrt(1.0f, lengthSq));
    __as__5AVec3RC5AVec3(out, &unit);
}

static __inline__ void SetAxis(AglPtlRotator *self, const AVec3 *axis)
{
    float lengthSq = Dot(axis, axis);

    if (lengthSq == 0.0f) {
        self->axis.q = _10AVec3Const$UNIT_Z.q;
    } else {
        SetUnit(&self->axis, axis, lengthSq);
    }
}

static __inline__ void SetVariance(AglPtlRotator *self, float variance)
{
    self->variance = MAX(MIN(variance, 1.0f), -1.0f);
}

static __inline__ void AddAngle(AglPtlRotator *self, float angle)
{
    self->angles[self->angleCount++] = angle;
    if (self->angleCount == 1)
        self->angles[1] = angle;
}

/* Turns the table into sums, in radians; the table is closed with a last entry. */
static __inline__ void Finish(AglPtlRotator *self)
{
    float sum = 0.0f;
    unsigned int i;

    self->angleCount = self->angleCount + 1 < 17 ? self->angleCount + 1 : 16;
    for (i = 1; i < self->angleCount; i++) {
        float angle = self->angles[i - 1];

        self->angles[i - 1] = sum * 0.017453294f;
        sum += angle;
    }
    self->angles[i - 1] = sum * 0.017453294f;
}

int LoadTableRotationsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    AglEmitProperties *props = parent;
    AglPtlRotatorPtr *ref = &props->rotator;
    AglPtlRotator *rotator;
    RotationRecord record;
    unsigned char unused;
    unsigned int count;
    unsigned int i;

    memset(&record, 0, sizeof(record));
    Read__Q23IFF7CReaderRUcPCc(reader, &unused, 0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &record.axis, D_FE_001295C0);
    Read__Q23IFF7CReaderRfPCc(reader, &record.variance, D_FE_001295B0);
    Adopt(ref, Construct(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglPtlRotator), 0, 16)));
    {
        AVec3 axis;

        rotator = props->rotator.object;
        AVec3_Set(&axis, record.axis.x, record.axis.y, record.axis.z);
        SetAxis(rotator, &axis);
    }
    SetVariance(props->rotator.object, record.variance);
    count = GetBytesLeftInChunk__CQ23IFF7CReader(reader) / 4;
    for (i = 0; i < count; i++) {
        float angle;

        Read__Q23IFF7CReaderRfPCc(reader, &angle, D_FE_001297C8);
        AddAngle(props->rotator.object, angle);
    }
    rotator = props->rotator.object;
    Finish(rotator);
    return 1;
}
