/* Serialize__15ApeCollisionDefRQ33IFF12CollisionDef6Header -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a collision definition from the header read from the file.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x, y, z, w;
    } f;
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct CollisionDefHeader {
    u32 nameHash;                           /* 0x00 */
    u32 animHash;                           /* 0x04 */
    char name[31];                          /* 0x08 */
    Float3 xBasis;                          /* 0x28 */
    Float3 yBasis;                          /* 0x34 */
    Float3 zBasis;                          /* 0x40 */
    Float3 position;                        /* 0x4C */
    float mass;                             /* 0x58 */
    unsigned char type;                     /* 0x5C */
    unsigned char shape;                    /* 0x5D */
    Float3 boxExtents;                      /* 0x60 */
    u32 dataCount;                          /* 0x6C */
    float *data;                            /* 0x70 */
} CollisionDefHeader;

typedef struct ApeCollisionDef {
    char pad_00[0x40];
    char name[0x20];                        /* 0x40 */
    u32 nameHash;                           /* 0x60 */
    u32 animHash;                           /* 0x64 */
    char pad_68[8];
    AMtx transform;                    /* 0x70 */
    char pad_B0[4];
    float mass;                             /* 0xB4 */
    void *shapeData;                        /* 0xB8 */
    unsigned char shape;                    /* 0xBC */
    unsigned char type;                     /* 0xBD */
} ApeCollisionDef;

extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);

static __inline__ AVec3 *SetVec3(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
    return self;
}

static __inline__ void FromFloat3(AVec3 *self, const Float3 *v)
{
    SetVec3(self, v->x, v->y, v->z);
}

static __inline__ void SetMtx(AMtx *self, const AVec3 *x, const AVec3 *y, const AVec3 *z, const AVec3 *w)
{
    self->row[0].q = x->q;
    self->row[1].q = y->q;
    self->row[2].q = z->q;
    self->row[3].q = w->q;
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 x = src->row[0].q;
    u128 y = src->row[1].q;
    u128 z = src->row[2].q;
    u128 w = src->row[3].q;

    dst->row[0].q = x;
    dst->row[1].q = y;
    dst->row[2].q = z;
    dst->row[3].q = w;
}

void Serialize__15ApeCollisionDefRQ33IFF12CollisionDef6Header(ApeCollisionDef *self, CollisionDefHeader *header)
{
    AMtx transform;
    AVec3 x, y, z, w;

    Strcpy__9ApeStringPcPCc(self->name, header->name);
    self->nameHash = header->nameHash;
    self->animHash = header->animHash;
    FromFloat3(&x, &header->xBasis);
    FromFloat3(&y, &header->yBasis);
    FromFloat3(&z, &header->zBasis);
    FromFloat3(&w, &header->position);
    SetMtx(&transform, &x, &y, &z, &w);
    CopyMtx(&self->transform, &transform);
    self->shape = header->shape;
    self->mass = header->mass;
    self->type = header->type;
}
