/* __11AglTopology -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an empty topology: sets up the base object, the 32 mesh and
 * material references and the default flag, then resets the rest.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    u32 type : 6;                   /* 0x02 */
    u32 id : 22;                    /* 0x04 */
    u32 flags : 4;
    void *tag;                      /* 0x08 */
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct AglSubMesh AglSubMesh;
typedef struct AglMaterial AglMaterial;

typedef struct AglTopologySlot {
    AglSubMesh *mesh;               /* 0x00 */
    AglMaterial *material;          /* 0x04 */
} AglTopologySlot;

typedef struct Sphere {
    float x, y, z;                  /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct AglTopology {
    ApeBaseObj base;                /* 0x000 */
    AglTopologySlot slots[32];      /* 0x010 */
    unsigned short slotCount;       /* 0x110 */
    unsigned char castsShadow : 1;  /* 0x112 */
    unsigned char discShadow : 1;
    unsigned char drawWithShadow : 1;
    unsigned char flag3 : 1;
    char pad_113[0xD];
    Sphere sphere;                  /* 0x120 */
    u32 nameHash;                   /* 0x130 */
    float shadowLength;             /* 0x134 */
    void *shadowCaster;             /* 0x138 */
    u32 field13C;                   /* 0x13C */
} __attribute__((aligned(16))) AglTopology;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$11AglTopology[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void *__t10ApeTRefPtr1Z10AglSubMesh(AglSubMesh **self);
extern void *__t10ApeTRefPtr1Z11AglMaterial(AglMaterial **self);
extern void Reset__11AglTopology(AglTopology *self);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ AglTopologySlot *ConstructSlot(AglTopologySlot *self)
{
    __t10ApeTRefPtr1Z10AglSubMesh(&self->mesh);
    __t10ApeTRefPtr1Z11AglMaterial(&self->material);
    return self;
}

static __inline__ void ConstructSlots(AglTopologySlot *slot, int last)
{
    while (last != -1) {
        ConstructSlot(slot);
        slot++;
        last--;
    }
}

AglTopology *__11AglTopology(AglTopology *self)
{
    ConstructBaseObj(&self->base, 3);
    self->base.vtbl = _vt$11AglTopology;
    ConstructSlots(self->slots, 31);
    self->flag3 = 1;
    Reset__11AglTopology(self);
    return self;
}
