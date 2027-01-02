/* Update__18EnemyJetSkiContentP4MobyT1PC4VEC320VehicleFormationFirei -- 572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an enemy jet ski of a formation for its state, then the smoothing of its
 * rotations and the sounds of its engine and of the water.
 * Adapted from rac-sac-decomp src/levels/26_damrace/Update__17EnemyCycleContentP4MobyT1PC4VEC320VehicleFormationFirei.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct AnimSet {
    char pad00[0x88];
    char instance[0x44];    /* 0x88 */
    char **animations;      /* 0xCC */
} AnimSet;

typedef struct MobyType { char pad00[0x30]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;   /* 0x40 */
    unsigned char index, state, fireState, pad47;
    AnimSet *animSet;       /* 0x48 */
    char pad4C[0xC];
    void *vars;             /* 0x58 */
    char pad5C[8];
    unsigned flags;         /* 0x64 */
} Moby;

typedef struct ANIM_Secondary { char *instance; int pad04[2]; float weight; } ANIM_Secondary;
typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;

typedef struct VehicleHit {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
} VehicleHit;

/* State of the enemy jet ski. */
typedef struct VehicleEnemy {
    VEC3 up;                /* 0x00 */
    char pad0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad1F[0xD];
    float speed;            /* 0x2C */
    float friction;         /* 0x30 */
    VEC3 impulse;           /* 0x34 */
    int pad40;
    VEC3 velocity;          /* 0x44 */
    float gravityVel;       /* 0x50 */
    char pad54[0xC];
    VehicleHit hits[2];     /* 0x60 */
    const void *vtable;     /* 0x90 */
    float pushPos, pushVel; /* 0x94 */
    const Moby *obstacle;   /* 0x9C */
    int bodyAnim;           /* 0xA0 */
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char padB8[8];
    ANIM_Manipulator body;  /* 0xC0 */
    ANIM_Manipulator gunner; /* 0xF4 */
    QUAT torso;             /* 0x128 */
    QUAT lean;              /* 0x138 */
    float turnSpeed;        /* 0x148 */
    float leanAngle;        /* 0x14C */
    VEC3 lastPos;           /* 0x150 */
    float pathSpeed;        /* 0x15C */
    int burst;              /* 0x160 */
    char charge[0x28];      /* 0x164 */
    Moby *link;             /* 0x18C */
    unsigned char bigShot;  /* 0x190 */
    char pad191[7];
    unsigned char rammed;   /* 0x198 */
    char pad199[0x37];
    SoundCrossfader engine; /* 0x1D0 */
    SoundCrossfader splash; /* 0x1E4 */
} VehicleEnemy;

struct EnemyJetSkiContent;
extern const SoundCrossfaderConfig D_L17_001FA368;
extern void EnemyJetSki_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *target, const VEC3 *slot, int index);
extern void EnemyJetSki_UpdatePushed__FP4Moby(Moby *moby);
extern void EnemyJetSki_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire);
extern void EnemyJetSki_UpdateDeath__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);

extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(SoundCrossfader *f, const SoundCrossfaderConfig *c);

static __inline__ void ClearVec3(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float Clamp01(const float *value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *ClampRef(value, &low, &high);
}

/* Place of a value between two others, 0 to 1. */
static __inline__ float Fraction(float value, float from, float range)
{
    return (value - from) / range;
}

void Update__18EnemyJetSkiContentP4MobyT1PC4VEC320VehicleFormationFirei(struct EnemyJetSkiContent *self, Moby *moby, Moby *target, const VEC3 *slot, int fire, int index)
{
    VehicleEnemy *v = moby->vars;
    float speed;

    ClearVec3(&v->velocity);
    v->link = target;
    switch (moby->state) {
    case 0:
        EnemyJetSki_UpdateNormal__FP4MobyT0PC4VEC3i(moby, target, slot, index);
        if (moby->flags & 1)
            EnemyJetSki_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 1:
        EnemyJetSki_UpdatePushed__FP4Moby(moby);
        if (moby->flags & 1)
            EnemyJetSki_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 2:
        EnemyJetSki_UpdateDeath__FP4Moby(moby);
        break;
    case 3:
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&v->body.turn, &v->turnSpeed, &v->torso, 9.0f * (1.0f / 25.0f), 0.7408182f);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&v->gunner.turn, &v->turnSpeed, &v->lean, 9.0f * (1.0f / 25.0f), 0.7408182f);
    CopyVec3(&v->lastPos, &moby->mat.pos);
    speed = Fraction(v->speed, 28.0f * 0.44704f * (1.0f / 25.0f), (52.0f - 28.0f) * 0.44704f * (1.0f / 25.0f));
    speed = Clamp01(&speed);
    SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&v->engine, &D_L17_001FA368, speed);
    if (v->onGround)
        SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&v->splash, &D_L17_001FA368, speed);
    else if (v->splash.active)
        SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(&v->splash, &D_L17_001FA368);
}
