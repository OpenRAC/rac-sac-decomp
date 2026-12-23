/* AddPoint__18ApePointMassSolverUiRC5AVec3 -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a point mass bound to a bone of the solver's object, at an offset
 * from it, and adds it to the solver. Returns 0 if the object has no skeleton.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;

typedef struct VirtualMethod {
    short offset;               /* 0x00 */
    short index;                /* 0x02 */
    void *(*call)();            /* 0x04 */
} VirtualMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    VirtualMethod *vtable;      /* 0x0C */
} ApeObj;

typedef struct ApeArray {
    void *items;                /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short growBy;               /* 0x0C */
    int flags;                  /* 0x10 */
} ApeArray;

typedef struct ApePointMassSolver {
    ApeObj *object;             /* 0x00 */
    ApeArray constraints;       /* 0x04 */
    ApeArray joints;            /* 0x18 */
    ApeArray points;            /* 0x2C */
} ApePointMassSolver;

typedef struct ApePointMassPoint {
    AVec3 velocity;             /* 0x00 */
    char pad_10[0x10];
    AVec3 position;             /* 0x20 */
    AVec3 saved;                /* 0x30 */
    AVec3 previous;             /* 0x40 */
    unsigned char unk_50;       /* 0x50 */
    unsigned char unk_51;       /* 0x51 */
    unsigned char locked;       /* 0x52 */
    float unk_54;               /* 0x54 */
    float unk_58;               /* 0x58 */
    float unk_5C;               /* 0x5C */
    float invMass;              /* 0x60 */
    const VirtualMethod *vtable; /* 0x64 */
} ApePointMassPoint;

typedef struct ApePointMassBonePoint {
    ApePointMassPoint base;     /* 0x00 */
    ApeObj *object;             /* 0x70 */
    int boneIndex;              /* 0x74 */
    AVec3 offset;               /* 0x80 */
    void *bone;                 /* 0x90 */
} ApePointMassBonePoint;

extern AVec3 _10AVec3Const$ZERO;
extern const VirtualMethod _vt$17ApePointMassPoint[];
extern const VirtualMethod _vt$21ApePointMassBonePoint[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void SetBone__21ApePointMassBonePointP6ApeObjUiRC5AVec3(ApePointMassBonePoint *self, ApeObj *object, unsigned int hash, const AVec3 *offset);
extern void Append__t9ApeTArray1ZP17ApePointMassPointRCP17ApePointMassPoint(ApeArray *array, ApePointMassPoint *const *item);

static __inline__ ApePointMassPoint *ConstructPoint(ApePointMassPoint *self)
{
    self->vtable = _vt$17ApePointMassPoint;
    self->velocity = _10AVec3Const$ZERO;
    self->position = _10AVec3Const$ZERO;
    self->saved = _10AVec3Const$ZERO;
    self->previous = _10AVec3Const$ZERO;
    self->unk_50 = 0;
    self->unk_51 = 0;
    self->locked = 0;
    self->unk_54 = 3.0f;
    self->unk_58 = 10.0f;
    self->unk_5C = 1.0f;
    return self;
}

static __inline__ ApePointMassBonePoint *ConstructBonePoint(ApePointMassBonePoint *self)
{
    ConstructPoint(&self->base);
    self->base.vtable = _vt$21ApePointMassBonePoint;
    self->object = 0;
    self->boneIndex = -1;
    self->offset = _10AVec3Const$ZERO;
    self->bone = 0;
    return self;
}

ApePointMassPoint *AddPoint__18ApePointMassSolverUiRC5AVec3(ApePointMassSolver *self, unsigned int bone, const AVec3 *offset)
{
    ApePointMassBonePoint *point;
    ApePointMassPoint *item;

    if (self->object->vtable[7].call((char *)self->object + self->object->vtable[7].offset)) {
        point = ConstructBonePoint(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApePointMassBonePoint), 0, 16));
        SetBone__21ApePointMassBonePointP6ApeObjUiRC5AVec3(point, self->object, bone, offset);
        item = &point->base;
        Append__t9ApeTArray1ZP17ApePointMassPointRCP17ApePointMassPoint(&self->points, &item);
        point->base.vtable[2].call((char *)point + point->base.vtable[2].offset, 0);
        return &point->base;
    }
    return 0;
}
