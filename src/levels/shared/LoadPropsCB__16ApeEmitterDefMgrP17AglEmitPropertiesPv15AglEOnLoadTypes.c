/* LoadPropsCB__16ApeEmitterDefMgrP17AglEmitPropertiesPv15AglEOnLoadTypes -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when emit properties are loaded: hands them to the emitter definition and
 * gives the definition a new container for simple particles. Properties of type 1 get
 * a container that is not updated by itself, and are marked accordingly.
 * The new object is tested for null only after it has been filled in, when its
 * container part is taken. As in the retail code, the construction of the container is
 * present twice, once for each kind of properties, type 0 is tested although it shares
 * the default case, and the vtable of the container is written by the base class and
 * then replaced by the one of the derived class.
 */

typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeAllocator {
    char pad_00[0x38];
    const VMethod *vtbl;                    /* 0x38 */
} ApeAllocator;

typedef struct AglSimplePtl {
    char data[0x20];
} AglSimplePtl;

typedef struct AglEmitProperties {
    char pad_00[0x24];
    unsigned int flags_24 : 18;             /* 0x24 */
    unsigned int manualUpdate : 1;
    unsigned int flags_25 : 5;
    unsigned int type : 8;                  /* 0x27 */
} AglEmitProperties;

/* A ring buffer of particles. */
typedef struct PtlRingBuf {
    int unk_00;
    AglSimplePtl *begin;                    /* 0x04 */
    AglSimplePtl *end;                      /* 0x08 */
    AglSimplePtl *read;                     /* 0x0C */
    AglSimplePtl *write;                    /* 0x10 */
    unsigned int capacity;                  /* 0x14 */
    unsigned int count;                     /* 0x18 */
} PtlRingBuf;

typedef struct AglPtlContainer {
    char pad_00[0x40];
    unsigned long long updateEnable : 1;    /* 0x40 */
    const void *vtable;                     /* 0x44 */
    char pad_48[8];
    PtlRingBuf *particles;                  /* 0x50 */
} __attribute__((aligned(16))) AglPtlContainer;

typedef struct AglSimplePtlContainer {
    char pad_00[0x10];
    AglPtlContainer base;                   /* 0x10 */
} AglSimplePtlContainer;

typedef struct ApeEmitterDef {
    char pad_00[0x70];
    AglEmitProperties *props;               /* 0x70 */
} ApeEmitterDef;

extern void SetProperties__13ApeEmitterDefP17AglEmitProperties(ApeEmitterDef *self, AglEmitProperties *props);
extern void SetContainer__13ApeEmitterDefP16AglIPtlContainer(ApeEmitterDef *self, AglPtlContainer *container);
extern void Release__17AglEmitProperties(AglEmitProperties *self);
extern unsigned int GetNumAllocPtl__C17AglEmitProperties(const AglEmitProperties *self);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern AglPtlContainer *__16AglIPtlContainerR17AglEmitProperties(AglPtlContainer *self, AglEmitProperties *props);
extern ApeAllocator *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256(void);
extern const char _vt$t16AglTPtlContainer1Z12AglSimplePtl[];
extern const char _vt$21AglSimplePtlContainer[];

static __inline__ void *AllocRingBuf(void)
{
    ApeAllocator *allocator = GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256();

    return ((void *(*)(void *))allocator->vtbl[3].func)((char *)allocator + allocator->vtbl[3].delta);
}

static __inline__ PtlRingBuf *ConstructRingBuf(PtlRingBuf *self, unsigned int capacity)
{
    AglSimplePtl *items = BucketAlloc__6ApeMemUi(capacity * sizeof(AglSimplePtl));

    self->capacity = capacity;
    self->end = items + capacity;
    self->read = items;
    self->write = items;
    self->begin = items;
    self->count = 0;
    return self;
}

static __inline__ void ConstructPtlContainer(AglPtlContainer *self, AglEmitProperties *props)
{
    PtlRingBuf *particles;

    __16AglIPtlContainerR17AglEmitProperties(self, props);
    self->vtable = _vt$t16AglTPtlContainer1Z12AglSimplePtl;
    particles = AllocRingBuf();
    self->particles = ConstructRingBuf(particles, GetNumAllocPtl__C17AglEmitProperties(props));
}

static __inline__ AglSimplePtlContainer *ConstructSimplePtlContainer(AglSimplePtlContainer *self, AglEmitProperties *props)
{
    ConstructPtlContainer(&self->base, props);
    self->base.vtable = _vt$21AglSimplePtlContainer;
    return self;
}

/* The container part of the object, or null without an object. */
static __inline__ AglPtlContainer *AsContainer(AglSimplePtlContainer *self)
{
    return self ? &self->base : 0;
}

static __inline__ void SetUpdateEnable(AglPtlContainer *self, int enable)
{
    self->updateEnable = enable;
}

static __inline__ void SetManualUpdate(AglEmitProperties *self, int manual)
{
    self->manualUpdate = manual;
}

void LoadPropsCB__16ApeEmitterDefMgrP17AglEmitPropertiesPv15AglEOnLoadTypes(AglEmitProperties *props, void *object, int event)
{
    ApeEmitterDef *def = object;

    if (event == 1) {
        AglPtlContainer *container;

        SetProperties__13ApeEmitterDefP17AglEmitProperties(def, props);
        Release__17AglEmitProperties(props);
        switch (props->type) {
        case 0:
        default:
            container = AsContainer(ConstructSimplePtlContainer(BucketAlloc__6ApeMemUi(sizeof(AglSimplePtlContainer)), def->props));
            break;
        case 1:
            container = AsContainer(ConstructSimplePtlContainer(BucketAlloc__6ApeMemUi(sizeof(AglSimplePtlContainer)), def->props));
            SetUpdateEnable(container, 0);
            SetManualUpdate(props, 1);
            break;
        }
        SetContainer__13ApeEmitterDefP16AglIPtlContainer(def, container);
    }
}
