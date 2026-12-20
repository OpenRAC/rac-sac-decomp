/* SetDef__18ApeEmitterInstanceP11ApeIDefBase -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the emitter's definition through the base object, then, when the
 * owner's definition has its flag set, points the owner's sub-record at this
 * instance and copies the instance vector into it. Finally stores the squared
 * scale of the owner's definition as this instance's radius value.
 */

typedef struct ApeIDefBase ApeIDefBase;
typedef struct ApeEmitterInstance ApeEmitterInstance;
typedef struct ApeEmitterDef ApeEmitterDef;
typedef struct ApeEmitterOwner ApeEmitterOwner;
typedef struct ApeEmitterSub ApeEmitterSub;

typedef unsigned int Vec16 __attribute__((mode(TI), aligned(16)));

struct ApeEmitterDef {
    char pad_00[0x26];
    unsigned short flags;        /* 0x26 */
    char pad_28[0xC];
    float scale;                 /* 0x34 */
};

struct ApeEmitterSub {
    char pad_00[0x14];
    void *target;                /* 0x14 */
    char pad_18[0x8];
    Vec16 vec;                   /* 0x20 */
};

struct ApeEmitterOwner {
    char pad_00[0x70];
    ApeEmitterDef *def;          /* 0x70 */
    ApeEmitterSub *sub;          /* 0x74 */
};

struct ApeEmitterInstance {
    char pad_00[0x50];
    void *selfRef;               /* 0x50 */
    char pad_54[0x2C];
    Vec16 vec;                   /* 0x80 */
    char pad_90[0x3C];
    ApeEmitterOwner *owner;      /* 0xCC */
    char pad_D0[0x5C];
    float radius;                /* 0x12C */
};

/* Inlined sub-record binding; the instance arrives as its base-object pointer. */
static __inline__ void Bind(ApeEmitterSub *sub, void *ref, const Vec16 *vec)
{
    sub->target = ref;
    if (ref) {
        sub->vec = *vec;
    }
}

extern void SetDef__6ApeObjP11ApeIDefBase(void *self, ApeIDefBase *def);

void SetDef__18ApeEmitterInstanceP11ApeIDefBase(ApeEmitterInstance *self, ApeIDefBase *def)
{
    ApeEmitterOwner *owner = self->owner;

    if (owner) {
        if (owner->def->flags & 1) {
            owner->sub->target = 0;
        }
    }
    SetDef__6ApeObjP11ApeIDefBase(self, def);

    owner = self->owner;
    if (owner->def->flags & 1) {
        Bind(owner->sub, &self->selfRef, &self->vec);
    }
    self->radius = owner->def->scale * owner->def->scale;
}
