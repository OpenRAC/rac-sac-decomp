/* __20ApeCollisionInstance -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of a collision instance: sets up the reference-counted base
 * object with a new id, an identity offset and no owner.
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

typedef struct ApeCollisionInstance {
    ApeBaseObj base;                        /* 0x00 */
    void *def;                              /* 0x10 */
    char pad_14[0xC];
    AVec3 bindOffset[4];                    /* 0x20 */
    void *field_60;                         /* 0x60 */
    void *field_64;                         /* 0x64 */
    unsigned char inWorld;                  /* 0x68 */
} ApeCollisionInstance;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$20ApeCollisionInstance[];
extern AVec3 _9AMtxConst$IDENTITY[4];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);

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

ApeCollisionInstance *__20ApeCollisionInstance(ApeCollisionInstance *self)
{
    ConstructBaseObj(&self->base, 0xB);
    self->base.vtbl = _vt$20ApeCollisionInstance;
    CopyMtx(self->bindOffset, _9AMtxConst$IDENTITY);
    self->field_60 = 0;
    self->field_64 = 0;
    self->inWorld = 0;
    return self;
}
