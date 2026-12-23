/* Reset__6ApeObj -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts an object into its initial state: identity matrices, unit scale, visible
 * and opaque, without definition or relatives, and with a placeholder name.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct AVec4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec4;

typedef struct ApeAnimMtx {
    AMtx mtx;                       /* 0x00 */
    u128 scale;                     /* 0x40 */
} ApeAnimMtx;

typedef struct DebugFlags {
    int value;                      /* 0x00 */
} DebugFlags;

typedef struct ApeObj {
    char pad_00[0xC];
    const struct ApeObjVtable *vtable;      /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    AMtx ltm;                       /* 0x50 */
    u128 scale;                     /* 0x90 */
    ApeAnimMtx *animMatrix;         /* 0xA0 */
    unsigned int visible : 1;         /* 0xA4 */
    unsigned int mirrored : 1;
    unsigned int scaled : 1;
    unsigned int animScaled : 1;
    unsigned int dirty : 1;
    unsigned int unk_bit5 : 1;
    unsigned int unk_bit6 : 1;
    unsigned int unk_bit7 : 2;
    unsigned int alpha : 8;
    unsigned int unk_bit17 : 1;
    unsigned int unk_bit18 : 1;
    char name[0x21];                /* 0xA7 */
    unsigned int nameHash;          /* 0xC8 */
    struct ApeIDefBase *def;        /* 0xCC */
    AVec4 sphere;                   /* 0xD0 */
    AVec4 hierarchySphere;          /* 0xE0 */
    struct ApePart *parentPart;     /* 0xF0 */
    struct ApeObj *parent;          /* 0xF4 */
    struct ApeObj *nextSibling;     /* 0xF8 */
    struct ApeObj *firstChild;      /* 0xFC */
    char pad_100[8];
    DebugFlags debugFlags;          /* 0x108 */
} ApeObj;

extern const AMtx _9AMtxConst$IDENTITY;
extern const AVec4 _10AVec4Const$ZERO;
extern const u128 _10AVec3Const$ONE;
extern ApeAnimMtx _6ApeObj$s_unitAnimMtx;
extern const char D_FE_00134AE0[];

extern void SetName__6ApeObjPCcb(ApeObj *self, const char *name, int hashed);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0];
    u128 row1 = src->row[1];
    u128 row2 = src->row[2];
    u128 row3 = src->row[3];

    dst->row[0] = row0;
    dst->row[1] = row1;
    dst->row[2] = row2;
    dst->row[3] = row3;
}

static __inline__ void CopyVector(AVec4 *dst, const AVec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ void CopyScale(u128 *dst, const u128 *src)
{
    *dst = *src;
}

void Reset__6ApeObj(ApeObj *self)
{
    CopyMatrix(&self->matrix, &_9AMtxConst$IDENTITY);
    CopyMatrix(&self->ltm, &_9AMtxConst$IDENTITY);
    self->animMatrix = &_6ApeObj$s_unitAnimMtx;
    CopyScale(&self->scale, &_10AVec3Const$ONE);
    self->mirrored = 0;
    self->visible = 1;
    self->dirty = 0;
    self->unk_bit5 = 0;
    self->scaled = 0;
    self->animScaled = 0;
    self->unk_bit6 = 1;
    self->alpha = 255;
    self->unk_bit17 = 0;
    self->unk_bit18 = 0;
    self->nameHash = 0;
    self->def = 0;
    self->firstChild = 0;
    self->nextSibling = 0;
    self->parentPart = 0;
    self->parent = 0;
    CopyVector(&self->sphere, &_10AVec4Const$ZERO);
    CopyVector(&self->hierarchySphere, &_10AVec4Const$ZERO);
    SetName__6ApeObjPCcb(self, D_FE_00134AE0, 1);
    memset(&self->debugFlags, 0, sizeof(self->debugFlags));
}
