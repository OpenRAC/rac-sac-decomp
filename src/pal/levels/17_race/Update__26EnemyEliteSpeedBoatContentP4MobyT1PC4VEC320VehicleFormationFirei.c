/* Update__26EnemyEliteSpeedBoatContentP4MobyT1PC4VEC320VehicleFormationFirei -- 520 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an elite speed boat of a formation for its state, then the smoothing of its rotation
 * and the sounds of its engine and of the water, which stops when the boat leaves it.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/Update__17EnemyCycleContentP4MobyT1PC4VEC320VehicleFormationFirei.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[8]; } SoundCrossfaderConfig;

typedef struct EliteSpeedBoat {
    char pad_00[0x1E];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0xD];
    float speed;                /* 0x2C */
    char pad_30[0x14];
    VEC3 velocity;              /* 0x44 */
    char pad_50[0x68];
    QUAT rotation;              /* 0xB8 */
    char pad_C8[0x10];
    QUAT targetRotation;        /* 0xD8 */
    float rotationSpeed;        /* 0xE8 */
    VEC3 lastPosition;          /* 0xEC */
    char pad_F8[4];
    struct Moby *link;          /* 0xFC */
    char pad_100[0x64];
    SoundCrossfader engine;     /* 0x164 */
    SoundCrossfader splash;     /* 0x178 */
} EliteSpeedBoat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;              /* 0x30 */
    char pad_3C[9];
    unsigned char state;        /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    char pad_47[0x11];
    EliteSpeedBoat *vars; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

struct EnemyEliteSpeedBoatContent;
extern void EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *formation, const VEC3 *slot, int index);
extern void EnemyEliteSpeedBoat_UpdatePushed__FP4Moby(Moby *moby);
extern void EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire);
extern void EnemyEliteSpeedBoat_UpdateDeath__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(SoundCrossfader *fader, const SoundCrossfaderConfig *config);
extern const SoundCrossfaderConfig D_L17_001FA2C8;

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

void Update__26EnemyEliteSpeedBoatContentP4MobyT1PC4VEC320VehicleFormationFirei(struct EnemyEliteSpeedBoatContent *self, Moby *moby, Moby *formation, const VEC3 *slot, int fire, int index)
{
    EliteSpeedBoat *v = moby->vars;
    float speed;
    float low;
    float high;

    ClearVec3(&v->velocity);
    v->link = formation;
    switch (moby->state) {
    case 0:
        EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i(moby, formation, slot, index);
        if (moby->flags & 1)
            EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 1:
        EnemyEliteSpeedBoat_UpdatePushed__FP4Moby(moby);
        if (moby->flags & 1)
            EnemyEliteSpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 2:
        EnemyEliteSpeedBoat_UpdateDeath__FP4Moby(moby);
        break;
    case 3:
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&v->rotation, &v->rotationSpeed, &v->targetRotation, 7.0f * (1.0f / 25.0f), 0.79188955f);
    CopyVec3(&v->lastPosition, &moby->position);
    speed = (v->speed - 28.0f * 0.44704f * (1.0f / 25.0f)) / ((52.0f - 28.0f) * 0.44704f * (1.0f / 25.0f));
    low = 0.0f;
    high = 1.0f;
    speed = *ClampRef(&speed, &low, &high);
    SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&v->engine, &D_L17_001FA2C8, speed);
    if (v->onGround)
        SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&v->splash, &D_L17_001FA2C8, speed);
    else if (v->splash.active)
        SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(&v->splash, &D_L17_001FA2C8);
}
