/* __10ApeGeomDef -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a geometry definition: the common part of all definitions, the
 * empty levels of detail and the skeleton reference, then resets it.
 * The shared part of the reset runs twice, once for the base class and once
 * for the class itself, and the method table is set once per class: the
 * retail code performs all of these stores and both box resets.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));
typedef struct AglTopology AglTopology;
typedef struct ApeSkeletonDef ApeSkeletonDef;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    u32 type : 6;                           /* 0x02 */
    u32 id : 22;                            /* 0x04 */
    u32 flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

/* One level of detail. */
typedef struct GeomLod {
    AglTopology *topology;                  /* 0x00 */
    float distance;                         /* 0x04 */
} GeomLod;

typedef struct ApeGeomDef {
    ApeBaseObj base;                        /* 0x00 */
    AVec3 bounds[2];                        /* 0x10 */
    float sphere[4];                        /* 0x30 */
    char name[0x20];                        /* 0x40 */
    u32 field_60;                           /* 0x60 */
    u32 field_64;                           /* 0x64 */
    u32 field_68;                           /* 0x68 */
    u32 field_6C;                           /* 0x6C */
    unsigned char lodCount;                 /* 0x70 */
    float field_74;                         /* 0x74 */
    float field_78;                         /* 0x78 */
    GeomLod lods[4];                        /* 0x7C */
    ApeSkeletonDef *skeleton;               /* 0x9C */
} ApeGeomDef;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$11ApeIDefBase[];
extern const VMethod _vt$10ApeGeomDef[];
extern AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void Reset__8ApeAABoxRC5AVec3(AVec3 *box, const AVec3 *point);
extern ApeSkeletonDef **__t10ApeTRefPtr1Z14ApeSkeletonDef(ApeSkeletonDef **self);
extern ApeSkeletonDef **__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(ApeSkeletonDef **self, ApeSkeletonDef *skeleton);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void CopyVec3(AVec3 *dst, const AVec3 *src)
{
    *dst = *src;
}

static __inline__ void CopyVec4(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

/* The part of the reset that all definitions share. */
static __inline__ void ResetDefBase(ApeGeomDef *self)
{
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->field_60 = 0;
    self->field_64 = 0;
    self->name[0] = 0;
    self->field_68 = 0;
    self->field_6C = 0;
}

static __inline__ void ConstructDefBase(ApeGeomDef *self, int type)
{
    ConstructBaseObj(&self->base, type);
    self->base.vtbl = _vt$11ApeIDefBase;
    CopyVec3(&self->bounds[0], &_10AVec3Const$ZERO);
    CopyVec3(&self->bounds[1], &_10AVec3Const$ZERO);
    ResetDefBase(self);
}

static __inline__ void ConstructLod(GeomLod *lod)
{
    lod->topology = 0;
    lod->distance = 0.0f;
}

static __inline__ void ConstructLods(GeomLod *lods, int last)
{
    while (last != -1) {
        ConstructLod(lods);
        lods++;
        last--;
    }
}

static __inline__ void ResetGeomDef(ApeGeomDef *self)
{
    ResetDefBase(self);
    self->lodCount = 0;
    self->field_74 = 0.00001f;
    self->field_78 = 0.0f;
    __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(&self->skeleton, 0);
}

ApeGeomDef *__10ApeGeomDef(ApeGeomDef *self)
{
    ConstructDefBase(self, 0x11);
    self->base.vtbl = _vt$10ApeGeomDef;
    ConstructLods(self->lods, 3);
    __t10ApeTRefPtr1Z14ApeSkeletonDef(&self->skeleton);
    ResetGeomDef(self);
    return self;
}
