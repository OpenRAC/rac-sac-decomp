/* __6ApePVS -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: builds the base object, clears the region counters and the
 * camera mask, then builds the 32 regions.
 */

typedef unsigned int u32;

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

typedef struct ApePVSRegion {
    char pad_00[0x60];
} ApePVSRegion;

typedef struct ApePVS {
    ApeBaseObj base;                        /* 0x00 */
    unsigned char regionCount;              /* 0x10 */
    unsigned char regionBase;               /* 0x11 */
    unsigned char regionSet;                /* 0x12 */
    u32 cameraMask;                         /* 0x14 */
    char pad_18[8];
    ApePVSRegion regions[32];               /* 0x20 */
} ApePVS;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$6ApePVS[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern ApePVSRegion *__12ApePVSRegion(ApePVSRegion *self);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void ConstructRegions(ApePVSRegion *region, int last)
{
    int i;

    for (i = last; i != -1; i--) {
        __12ApePVSRegion(region);
        region++;
    }
}

ApePVS *__6ApePVS(ApePVS *self)
{
    ConstructBaseObj(&self->base, 0xF);
    self->base.vtbl = _vt$6ApePVS;
    self->regionCount = 0;
    self->regionBase = 0;
    self->regionSet = 0;
    self->cameraMask = 0;
    ConstructRegions(self->regions, 31);
    return self;
}
