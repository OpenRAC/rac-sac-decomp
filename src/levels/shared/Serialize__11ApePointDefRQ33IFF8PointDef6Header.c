/* Serialize__11ApePointDefRQ33IFF8PointDef6Header -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a point definition from the header of its file chunk: the bounding box, the radius, the name and
 * the hash of the name. The radius is the length of the longer one of the two corners; when the lower corner
 * is not the longer one and the upper one is next to nothing, the radius is zero. The box is put together on
 * the stack first; the copy on the stack is not read again. The fourth components of the corners are copied
 * without being set, as in the retail code.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

/* A vector that is copied as one block. */
typedef union AVec3 {
    struct {
        float x, y, z, w;
    } f;
    u128 block;
} AVec3;

typedef struct ApeAABox {
    AVec3 min;                              /* 0x00 */
    AVec3 max;                              /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    float x, y, z, radius;
} ApeSphere;

typedef struct ApePointDef {
    char pad_00[0x10];
    ApeAABox bounds;                        /* 0x10 */
    ApeSphere sphere;                       /* 0x30 */
    char name[0x20];                        /* 0x40 */
    unsigned int nameHash;                  /* 0x60 */
} ApePointDef;

typedef struct PointDefHeader {
    unsigned int nameHash;                  /* 0x00 */
    char name[0x20];                        /* 0x04 */
    float min[3];                           /* 0x24 */
    float max[3];                           /* 0x30 */
} PointDefHeader;

extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);

static __inline__ void SetVec3(AVec3 *out, float x, float y, float z)
{
    out->f.x = x;
    out->f.y = y;
    out->f.z = z;
}

static __inline__ void CopyVec3(AVec3 *out, const AVec3 *in)
{
    out->block = in->block;
}

static __inline__ void SetBox(ApeAABox *box, const AVec3 *min, const AVec3 *max)
{
    CopyVec3(&box->min, min);
    CopyVec3(&box->max, max);
}

static __inline__ void CopyBox(ApeAABox *out, const ApeAABox *in)
{
    CopyVec3(&out->min, &in->min);
    CopyVec3(&out->max, &in->max);
}

static __inline__ float LengthSquared(const AVec3 *v)
{
    return EeDot3(v->f.x, v->f.y, v->f.z, v->f.x, v->f.y, v->f.z);
}

static __inline__ void SetRadius(ApePointDef *self, const AVec3 *min, const AVec3 *max)
{
    float minSquared = LengthSquared(min);
    float maxSquared = LengthSquared(max);

    if (minSquared > maxSquared)
        self->sphere.radius = EeSqrt(minSquared);
    else if (maxSquared > 0.00001f)
        self->sphere.radius = EeSqrt(maxSquared);
    else
        self->sphere.radius = 0.0f;
}

void Serialize__11ApePointDefRQ33IFF8PointDef6Header(ApePointDef *self, const PointDefHeader *header)
{
    AVec3 min;
    AVec3 max;
    ApeAABox box;

    SetVec3(&min, header->min[0], header->min[1], header->min[2]);
    SetVec3(&max, header->max[0], header->max[1], header->max[2]);
    SetBox(&box, &min, &max);
    CopyBox(&self->bounds, &box);
    SetRadius(self, &min, &max);
    Strcpy__9ApeStringPcPCc(self->name, header->name);
    self->nameHash = header->nameHash;
}
