/* Copy__6ApeObjRC6ApeObjQ26ApeObj10ECopyFlags -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the parts of another object that the flags do not exclude: the base
 * object, the matrices, the display state, the name and the definition.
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

typedef struct ApeObjVtable {
    char pad_00[0x48];
    short setDefDelta;              /* 0x48 */
    void (*setDef)(void *self, struct ApeIDefBase *def);    /* 0x4C */
} ApeObjVtable;

/* What a copy leaves out. */
enum {
    COPY_NO_DEF = 0x01,
    COPY_NO_STATE = 0x02,
    COPY_NO_BASE = 0x04,
    COPY_NO_MATRICES = 0x08,
    COPY_NO_NAME = 0x20
};

extern ApeAnimMtx _6ApeObj$s_unitAnimMtx;

extern void Copy__10ApeBaseObjRC10ApeBaseObj(ApeObj *self, const ApeObj *other);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);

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

static __inline__ int CopiesDef(int flags)
{
    return !(flags & COPY_NO_DEF);
}

void Copy__6ApeObjRC6ApeObjQ26ApeObj10ECopyFlags(ApeObj *self, const ApeObj *other, int flags)
{
    if (!(flags & COPY_NO_BASE))
        Copy__10ApeBaseObjRC10ApeBaseObj(self, other);
    if (!(flags & COPY_NO_MATRICES)) {
        CopyMatrix(&self->matrix, &other->matrix);
        CopyMatrix(&self->ltm, &other->ltm);
        self->animMatrix = &_6ApeObj$s_unitAnimMtx;
        self->scale = other->scale;
    }
    if (!(flags & COPY_NO_STATE)) {
        self->visible = other->visible;
        self->mirrored = other->mirrored;
        self->scaled = other->scaled;
        self->animScaled = other->animScaled;
        self->dirty = 1;
        self->unk_bit6 = other->unk_bit6;
        self->unk_bit7 = other->unk_bit7;
        self->alpha = other->alpha;
        self->debugFlags = other->debugFlags;
    }
    if (!(flags & COPY_NO_NAME)) {
        Strcpy__9ApeStringPcPCc(self->name, other->name);
        self->nameHash = other->nameHash;
    }
    if (CopiesDef(flags))
        self->vtable->setDef((char *)self + self->vtable->setDefDelta, other->def);
}
