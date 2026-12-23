/* Serialize__13ApeEmitterDefRQ33IFF10EmitterDef6Header -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the definition from the header of its file chunk: the bounding box, the
 * sphere around it, the name and three parameters.
 */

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

typedef struct ApeEmitterDef {
    char pad_00[0x10];
    ApeAABox bounds;                        /* 0x10 */
    ApeSphere sphere;                       /* 0x30 */
    char name[0x20];                        /* 0x40 */
    unsigned int unk_60;                    /* 0x60 */
    unsigned int unk_64;                    /* 0x64 */
    unsigned int unk_68;                    /* 0x68 */
} ApeEmitterDef;

typedef struct EmitterDefHeader {
    float min[3];                           /* 0x00 */
    float max[3];                           /* 0x0C */
    unsigned int unk_18;                    /* 0x18 */
    unsigned int unk_1C;                    /* 0x1C */
    unsigned int unk_20;                    /* 0x20 */
    char name[0x20];                        /* 0x24 */
} EmitterDefHeader;

extern ApeSphere *__9ApeSphereRC8ApeAABox(ApeSphere *self, const ApeAABox *box);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);

static __inline__ void SetVec3(AVec3 *out, float x, float y, float z)
{
    AVec3 value;

    value.f.x = x;
    value.f.y = y;
    value.f.z = z;
    out->block = value.block;
}

static __inline__ void LoadVec3(AVec3 *out, const float *v)
{
    SetVec3(out, v[0], v[1], v[2]);
}

static __inline__ void CopySphere(ApeSphere *dst, const ApeSphere *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->radius = src->radius;
}

void Serialize__13ApeEmitterDefRQ33IFF10EmitterDef6Header(ApeEmitterDef *self, const EmitterDefHeader *header)
{
    LoadVec3(&self->bounds.min, header->min);
    LoadVec3(&self->bounds.max, header->max);
    {
        ApeSphere sphere;

        __9ApeSphereRC8ApeAABox(&sphere, &self->bounds);
        CopySphere(&self->sphere, &sphere);
    }
    Strcpy__9ApeStringPcPCc(self->name, header->name);
    self->unk_60 = header->unk_18;
    self->unk_64 = header->unk_1C;
    self->unk_68 = header->unk_20;
}
