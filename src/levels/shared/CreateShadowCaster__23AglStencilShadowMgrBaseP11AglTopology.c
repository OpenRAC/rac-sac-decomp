/* CreateShadowCaster__23AglStencilShadowMgrBaseP11AglTopology -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the shadow caster of a topology: an existing one when the disc shadow
 * or the skeleton can be shared, otherwise a new one.
 */

typedef struct AglTopology {
    char pad_000[0x110];
    unsigned long long flags;   /* 0x110 */
    char pad_118[0x18];
    void *skeleton;             /* 0x130 */
} AglTopology;

typedef struct AglShadowCaster {
    AglTopology *topology;      /* 0x00 */
    void *list;                 /* 0x04 */
    unsigned char isDisc;       /* 0x08 */
    float radius;               /* 0x0C */
} AglShadowCaster;

typedef struct ShadowCasterArray {
    AglShadowCaster **items;    /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} ShadowCasterArray;

extern ShadowCasterArray _23AglStencilShadowMgrBase$s_shadowCasters;

static __inline__ unsigned int Count(const ShadowCasterArray *self) { return self->count; }

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int Append__t9ApeTArray1ZP15AglShadowCasterRCP15AglShadowCaster(ShadowCasterArray *self, AglShadowCaster *const *item);
extern void CreateCaster__15AglShadowCasterP11AglTopology(AglShadowCaster *self, AglTopology *topology);
extern void CreateDiscShadow__15AglShadowCaster(AglShadowCaster *self);

static __inline__ int UseDiscShadow(const AglTopology *self)
{
    unsigned char bits = (unsigned char)(self->flags >> 17);

    return bits & 1;
}

static __inline__ AglShadowCaster *Construct(AglShadowCaster *self)
{
    self->topology = 0;
    self->list = 0;
    self->isDisc = 0;
    self->radius = 5.0f;
    return self;
}

AglShadowCaster *CreateShadowCaster__23AglStencilShadowMgrBaseP11AglTopology(AglTopology *topology)
{
    AglShadowCaster *caster;
    unsigned int i;

    for (i = 0; i < Count(&_23AglStencilShadowMgrBase$s_shadowCasters); i++) {
        AglShadowCaster *other = _23AglStencilShadowMgrBase$s_shadowCasters.items[i];

        if (other->isDisc && UseDiscShadow(topology))
            return other;
        if (other->topology != 0 && topology->skeleton == other->topology->skeleton)
            return other;
    }

    caster = Construct(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglShadowCaster), 0, 16));
    Append__t9ApeTArray1ZP15AglShadowCasterRCP15AglShadowCaster(&_23AglStencilShadowMgrBase$s_shadowCasters, &caster);
    if (!UseDiscShadow(topology))
        CreateCaster__15AglShadowCasterP11AglTopology(caster, topology);
    else
        CreateDiscShadow__15AglShadowCaster(caster);
    return caster;
}
