/* EnemyJetSki_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage reaction of the enemy jet ski: a push to the side of the blow, or the
 * loss of the ski, which drifts on when it was rammed on the water.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/EnemySpeedBoat_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct QUAT { float x, y, z, w; } QUAT;

struct Moby;

typedef struct AnimList { char (*anims)[0x40]; } AnimList;

typedef struct AnimSet {
    char pad_00[0x88];
    char instance[0x28];        /* 0x88 */
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
    char pad_B4[0x18];
    const AnimList *list;       /* 0xCC */
} AnimSet;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    AnimSet *animSet;           /* 0x48 */
    char pad_4C[0xC];
    void *vars;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct ANIM_Secondary { void *instance; int pad_04[2]; float weight; } ANIM_Secondary;
typedef struct ANIM_Manipulator { char pad_00[0x14]; QUAT turn; char pad_24[0x10]; } ANIM_Manipulator;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;

typedef struct EnemyJetSkiContent {
    char pad_00[0x1E];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0x15];
    VEC3 impulse;               /* 0x34 */
    char pad_40[0x50];
    const void *vtable;         /* 0x90 */
    char pad_94[0xC];
    int bodyAnim;               /* 0xA0 */
    int riderAnim;              /* 0xA4 */
    ANIM_Secondary rider;       /* 0xA8 */
    char pad_B8[8];
    ANIM_Manipulator body;      /* 0xC0 */
    ANIM_Manipulator gunner;    /* 0xF4 */
    QUAT torso;                 /* 0x128 */
    QUAT lean;                  /* 0x138 */
    float fireAngle;            /* 0x148 */
    float leanAngle;            /* 0x14C */
    VEC3 lastPos;               /* 0x150 */
    float pathSpeed;            /* 0x15C */
    int burst;                  /* 0x160 */
    char charge[0x28];          /* 0x164 */
    Moby *link;                 /* 0x18C */
    unsigned char bigShot;      /* 0x190 */
    char pad_191[7];
    unsigned char rammed;       /* 0x198 */
    VEC3 drift;                 /* 0x19C */
    BoatTrail trail;            /* 0x1A8 */
    BoatSpray spray;            /* 0x1C8 */
    void *effects;              /* 0x1CC */
    SoundCrossfader engine;     /* 0x1D0 */
    SoundCrossfader splash;     /* 0x1E4 */
} EnemyJetSkiContent;

extern const QUAT D_L17_0032CDA0;

extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void VehicleEnemy_RemoveFromGrid__FP4Moby(Moby *m);
extern void VehicleEnemy_KilledFlavor__Fv(void);
extern void EnemyJetSki_Push__FP4Mobyb(Moby *m, int right);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ EnemyJetSkiContent *Vars(Moby *moby) { return (EnemyJetSkiContent *)moby->vars; }

static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    Vars(moby)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

/* Starts an animation of the rider on top of the one of the jet ski; it
 * snaps when the rider had none, and blends over the given time otherwise. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float blend, float weight)
{
    EnemyJetSkiContent *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(&moby->animSet->list->anims[anim], moby->animSet->instance);
    if (v->riderAnim == 8)
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    else
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, blend, 0.0f);
    v->riderAnim = anim;
    v->rider.weight = weight;
}

static __inline__ void StopFire(Moby *moby)
{
    EnemyJetSkiContent *v = Vars(moby);

    if (v->riderAnim == 1)
        SetRiderAnim(moby, 2, 0.0f, 1.0f);
    moby->fireState = 5;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L17_0032CDA0;
}

/* The ski is lost: it stops firing and sinks. */
static __inline__ void Crash(Moby *moby)
{
    moby->mode = 2;
    StopFire(moby);
    SetBodyAnim(moby, 7);
    moby->flags |= 8;
    VehicleEnemy_RemoveFromGrid__FP4Moby(moby);
}

int EnemyJetSki_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    if (moby->flags & 8)
        return 1;
    if (type == 2) {
        EnemyJetSki_Push__FP4Mobyb(moby, dir->x >= 0.0f);
        return 2;
    }
    if (type == 19) {
        EnemyJetSkiContent *v = moby->vars;

        if (!v->onGround)
            return 1;
        v->rammed = 1;
        Vec3Copy(&v->drift, &v->impulse);
    }
    Crash(moby);
    VehicleEnemy_KilledFlavor__Fv();
    return 3;
}
