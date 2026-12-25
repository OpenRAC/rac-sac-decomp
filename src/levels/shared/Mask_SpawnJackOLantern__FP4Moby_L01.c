/* Mask_SpawnJackOLantern__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a pumpkin mask on a moby unless flag 0x20 of the moby is set or it already
 * wears one.
 *
 * The virtual table of the base class is stored first and overwritten at once, as C++
 * construction does, and the address of the mask inside the actor is tested for null.
 */

typedef struct Moby Moby;
struct EffectCallback;

typedef struct Mask {
    struct EffectCallback *previous;    /* 0x00 */
    struct EffectCallback *next;    /* 0x04 */
    const void *vtbl;               /* 0x08 */
    char pad_0C[0x40];
    unsigned char hasMatrix;        /* 0x4C */
    char pad_4D[7];
} Mask;

typedef struct ApeGeomDef ApeGeomDef;
typedef struct ApeObj ApeObj;

struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
};

typedef struct MaskActor {
    char pad_00[0x10];
    ApeObj *object;                 /* 0x10 */
    Mask mask;                      /* 0x14 */
} MaskActor;

typedef struct MaskTroupe {
    char pad_00[0x1C];
    const ApeGeomDef *geomDef;      /* 0x1C */
    char pad_20[8];
} MaskTroupe;

extern MaskTroupe D_L01_003B24C8;
extern const char _vt$14EffectCallback[];
extern const char _vt$4Mask[];

extern int Mask_MobyHasMaskAlready__FP4MobyP10MaskTroupe(Moby *moby, MaskTroupe *troupe);
extern MaskActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, MaskTroupe *troupe, int count);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(MaskActor *file, const ApeGeomDef *geomDef);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void Spawn__4MaskP4Moby(Mask *self, Moby *moby);

static __inline__ void EffectCallback_Construct(Mask *self)
{
    self->vtbl = _vt$14EffectCallback;
    self->previous = 0;
    self->next = 0;
}

/* Placement new of a mask: the constructor runs only for a non-null address. */
static __inline__ Mask *Construct(Mask *self)
{
    if (self != 0) {
        EffectCallback_Construct(self);
        self->vtbl = _vt$4Mask;
        self->hasMatrix = 0;
    }
    return self;
}

static __inline__ void CreateModel(MaskActor *actor, const MaskTroupe *troupe)
{
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(actor, troupe->geomDef);
    if (actor->object != 0)
        SetVisible__6ApeObjbT1(actor->object, 1, 0);
}

void Mask_SpawnJackOLantern__FP4Moby(Moby *moby)
{
    MaskTroupe *troupe;
    MaskActor *actor;
    int ok;

    if (moby->flags & 0x20)
        return;
    troupe = &D_L01_003B24C8;
    if (Mask_MobyHasMaskAlready__FP4MobyP10MaskTroupe(moby, troupe))
        return;
    ok = 0;
    actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, troupe, 1);
    if (ok) {
        Mask *mask = Construct(&actor->mask);

        CreateModel(actor, troupe);
        Spawn__4MaskP4Moby(mask, moby);
    }
}
