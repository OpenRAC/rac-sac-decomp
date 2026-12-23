/* Dump__6ApeObji -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints an object's name, reference count, state, position and definition to
 * the log, and with a depth above zero its definition and its children too.
 */

typedef struct ApeObjVtable {
    char pad_00[0x18];
    short getNameDelta;             /* 0x18 */
    const char *(*getName)(void *self);     /* 0x1C */
    char pad_20[0x38];
    short dumpDelta;                /* 0x58 */
    void (*dump)(void *self, int depth);    /* 0x5C */
} ApeObjVtable;

typedef struct ApeIDefVtable {
    char pad_00[0x18];
    short getNameDelta;             /* 0x18 */
    const char *(*getName)(void *self);     /* 0x1C */
    char pad_20[0x10];
    short dumpDelta;                /* 0x30 */
    void (*dump)(void *self, int depth);    /* 0x34 */
} ApeIDefVtable;

typedef struct ApeIDefBase {
    char pad_00[0xC];
    const ApeIDefVtable *vtable;    /* 0x0C */
} ApeIDefBase;

typedef struct ApeObj {
    short refCount;                 /* 0x00 */
    char pad_02[0xA];
    const ApeObjVtable *vtable;     /* 0x0C */
    char pad_10[0x30];
    float x;                        /* 0x40 */
    float y;                        /* 0x44 */
    float z;                        /* 0x48 */
    char pad_4C[0x54];
    void *animMatrix;               /* 0xA0 */
    unsigned char visible : 1;         /* 0xA4 */
    unsigned char mirrored : 1;
    unsigned char scaled : 1;
    unsigned char animScaled : 1;
    unsigned char dirty : 1;
    char pad_A5[0x23];
    unsigned int nameHash;          /* 0xC8 */
    ApeIDefBase *def;               /* 0xCC */
    char pad_D0[0x28];
    struct ApeObj *nextSibling;     /* 0xF8 */
    struct ApeObj *firstChild;      /* 0xFC */
} __attribute__((aligned(16))) ApeObj;

extern const char D_FE_00132800[];
extern const char D_FE_00134798[];
extern const char D_FE_001347D0[];
extern const char D_FE_00134BE8[];
extern const char D_FE_00134BF0[];
extern const char D_FE_00134C00[];
extern const char D_FE_00134C08[];
extern const char D_FE_00134C10[];
extern const char D_FE_00134C20[];
extern const char D_FE_00134C28[];
extern const char D_FE_00134C38[];
extern const char D_FE_00134C40[];
extern const char D_FE_00134C60[];

extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);

void Dump__6ApeObji(ApeObj *self, int depth)
{
    ApeObj *child;

    Printf_NoIndent__6ApeLogPCce(D_FE_00134BE8,
        self->vtable->getName((char *)self + self->vtable->getNameDelta), self->nameHash);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134BF0, self->refCount);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134798, self->visible ? D_FE_00134C00 : D_FE_00134C08);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134798, self->mirrored ? D_FE_00134C10 : D_FE_00132800);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134798, self->scaled ? D_FE_00134C20 : D_FE_00132800);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134798, self->animScaled ? D_FE_00134C28 : D_FE_00132800);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134798, self->dirty ? D_FE_00134C38 : D_FE_00132800);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134C40, self->x, self->y, self->z);
    if (self->def != 0) {
        Printf_NoIndent__6ApeLogPCce(D_FE_00134C60,
            self->def->vtable->getName((char *)self->def + self->def->vtable->getNameDelta));
    }
    Printf_NoIndent__6ApeLogPCce(D_FE_001347D0);
    if (depth > 0) {
        if (self->def != 0)
            self->def->vtable->dump((char *)self->def + self->def->vtable->dumpDelta, 0);
    }
    for (child = self->firstChild; child != 0; child = child->nextSibling)
        child->vtable->dump((char *)child + child->vtable->dumpDelta, depth);
}
