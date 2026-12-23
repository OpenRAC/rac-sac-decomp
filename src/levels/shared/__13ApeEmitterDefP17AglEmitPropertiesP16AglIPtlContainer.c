/* __13ApeEmitterDefP17AglEmitPropertiesP16AglIPtlContainer -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an emitter definition around the given properties and particle
 * container.
 * Adapted from rac-sac-decomp src/levels/shared/ContainerIFFCB__15ApeCameraDefMgrRQ23IFF7CReaderPv.c.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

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

/* The common part of all definitions, then the parts of an emitter. */
typedef struct ApeEmitterDef {
    ApeBaseObj base;                        /* 0x00 */
    u128 bounds[2];                         /* 0x10 */
    float sphere[4];                        /* 0x30 */
    char name[0x20];                        /* 0x40 */
    u32 unk_60;                             /* 0x60 */
    u32 unk_64;                             /* 0x64 */
    u32 unk_68;                             /* 0x68 */
    u32 unk_6C;                             /* 0x6C */
    void *props;                            /* 0x70 */
    void *container;                        /* 0x74 */
} ApeEmitterDef;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$11ApeIDefBase[];
extern const VMethod _vt$13ApeEmitterDef[];
extern u128 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void *__t10ApeTRefPtr1Z17AglEmitProperties(void **self);
extern void *__t10ApeTRefPtr1Z16AglIPtlContainer(void **self);
extern void Reset__8ApeAABoxRC5AVec3(u128 *box, const u128 *point);
extern void Reset__13ApeEmitterDef(ApeEmitterDef *self);
extern void SetProperties__13ApeEmitterDefP17AglEmitProperties(ApeEmitterDef *self, void *props);
extern void SetContainer__13ApeEmitterDefP16AglIPtlContainer(ApeEmitterDef *self, void *container);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void CopyVec3(u128 *dst, const u128 *src)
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

static __inline__ void ConstructDefBase(ApeEmitterDef *self, int type)
{
    ConstructBaseObj(&self->base, type);
    self->base.vtbl = _vt$11ApeIDefBase;
    CopyVec3(&self->bounds[0], &_10AVec3Const$ZERO);
    CopyVec3(&self->bounds[1], &_10AVec3Const$ZERO);
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->unk_60 = 0;
    self->unk_64 = 0;
    self->name[0] = 0;
    self->unk_68 = 0;
    self->unk_6C = 0;
}

ApeEmitterDef *__13ApeEmitterDefP17AglEmitPropertiesP16AglIPtlContainer(ApeEmitterDef *self, void *props, void *container)
{
    ConstructDefBase(self, 0);
    self->base.vtbl = _vt$13ApeEmitterDef;
    __t10ApeTRefPtr1Z17AglEmitProperties(&self->props);
    __t10ApeTRefPtr1Z16AglIPtlContainer(&self->container);
    Reset__13ApeEmitterDef(self);
    SetProperties__13ApeEmitterDefP17AglEmitProperties(self, props);
    SetContainer__13ApeEmitterDefP16AglIPtlContainer(self, container);
    return self;
}
