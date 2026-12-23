/* __15ApeCollisionDef -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of a collision definition: sets up the reference-counted base
 * object with a new id, clears the common part and resets the rest.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ContainerIFFCB__18ApeCollisionDefMgrRQ23IFF7CReaderPv.c.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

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

typedef struct ApeCollisionDef {
    ApeBaseObj base;                        /* 0x00 */
    AVec3 bounds[2];                        /* 0x10 */
    float sphere[4];                        /* 0x30 */
    unsigned char b40;                      /* 0x40 */
    char pad_41[0x1F];
    u32 w60;                                /* 0x60 */
    u32 w64;                                /* 0x64 */
    u32 w68;                                /* 0x68 */
    u32 w6C;                                /* 0x6C */
    AVec3 transform[4];                     /* 0x70 */
    u32 wB0;                                /* 0xB0 */
    char pad_B4[0xA];
    unsigned char bBE;                      /* 0xBE */
} ApeCollisionDef;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$11ApeIDefBase[];
extern const VMethod _vt$15ApeCollisionDef[];
extern AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void Reset__8ApeAABoxRC5AVec3(AVec3 *box, const AVec3 *point);
extern void Reset__15ApeCollisionDef(ApeCollisionDef *self);
extern AVec3 _9AMtxConst$IDENTITY[4];

static __inline__ void CopyMtx(AVec3 *dst, const AVec3 *src)
{
    AVec3 x = src[0];
    AVec3 y = src[1];
    AVec3 z = src[2];
    AVec3 w = src[3];

    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
}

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

static __inline__ void ConstructDefBase(ApeCollisionDef *self, int type)
{
    ConstructBaseObj(&self->base, type);
    self->base.vtbl = _vt$11ApeIDefBase;
    CopyVec3(&self->bounds[0], &_10AVec3Const$ZERO);
    CopyVec3(&self->bounds[1], &_10AVec3Const$ZERO);
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->w60 = 0;
    self->w64 = 0;
    self->b40 = 0;
    self->w68 = 0;
    self->w6C = 0;
}

ApeCollisionDef *__15ApeCollisionDef(ApeCollisionDef *self)
{
    ConstructDefBase(self, 0x16);
    self->base.vtbl = _vt$15ApeCollisionDef;
    self->bBE = 0;
    CopyMtx(self->transform, _9AMtxConst$IDENTITY);
    self->wB0 = 0;
    Reset__15ApeCollisionDef(self);
    return self;
}
