/* Serialize__10ApeGeomDefRQ33IFF7GeomDef6Header -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a geometry definition from its file header: bounding box, bounding sphere, name, numbers, the
 * collision definition when there is one, and the distance tolerance with its lower limit.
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

typedef struct ApeGeomDef {
    char pad_00[0x10];
    ApeAABox bounds;                        /* 0x10 */
    ApeSphere sphere;                       /* 0x30 */
    char name[0x20];                        /* 0x40 */
    unsigned int unk_60;                    /* 0x60 */
    unsigned int unk_64;                    /* 0x64 */
    unsigned int unk_68;                    /* 0x68 */
    void *collision;                        /* 0x6C */
    unsigned char lodCount;                 /* 0x70 */
    unsigned char unk_71;                   /* 0x71 */
    unsigned char unk_72;                   /* 0x72 */
    float tolerance;                        /* 0x74 */
    float unk_78;                           /* 0x78 */
} ApeGeomDef;

typedef struct GeomDefHeader {
    float min[3];                           /* 0x00 */
    float max[3];                           /* 0x0C */
    unsigned int unk_18;                    /* 0x18 */
    unsigned int unk_1C;                    /* 0x1C */
    unsigned int unk_20;                    /* 0x20 */
    char name[0x20];                        /* 0x24 */
    unsigned int collisionId;               /* 0x44 */
    float tolerance;                        /* 0x48 */
    float unk_4C;                           /* 0x4C */
    unsigned char unk_50;                   /* 0x50 */
    unsigned char unk_51;                   /* 0x51 */
} GeomDefHeader;

extern ApeSphere *__9ApeSphereRC8ApeAABox(ApeSphere *self, const ApeAABox *box);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *GetApeCollisionDef__10ApePhysicsUi(unsigned int id);

static __inline__ float Max(float a, float b)
{
    return a >= b ? a : b;
}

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

void Serialize__10ApeGeomDefRQ33IFF7GeomDef6Header(ApeGeomDef *self, const GeomDefHeader *header)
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
    if (header->collisionId != 0) {
        self->collision = GetApeCollisionDef__10ApePhysicsUi(header->collisionId);
    }
    self->tolerance = Max(header->tolerance, 1.0e-5f);
    self->unk_78 = header->unk_4C;
    self->unk_71 = header->unk_50;
    self->unk_72 = header->unk_51;
}
