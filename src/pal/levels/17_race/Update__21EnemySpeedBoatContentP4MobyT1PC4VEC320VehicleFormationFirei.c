/* Update__21EnemySpeedBoatContentP4MobyT1PC4VEC320VehicleFormationFirei -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an enemy speed boat of a formation for its state, then the smoothing of its
 * rotation and the sounds of its engine and of its hull on the water. In the air over one
 * kind of track section it does not fire.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/Update__17EnemyCycleContentP4MobyT1PC4VEC320VehicleFormationFirei.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int words[8]; } SoundCrossfaderConfig;

typedef struct SpeedBoatVars {
    char pad_00[0x1E];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0xD];
    float speed;                /* 0x2C */
    char pad_30[0x14];
    VEC3 force;                 /* 0x44 */
    char pad_50[0x68];
    QUAT rotation;              /* 0xB8 */
    char pad_C8[0x10];
    QUAT targetRotation;        /* 0xD8 */
    float rotationSpeed;        /* 0xE8 */
    VEC3 lastPosition;          /* 0xEC */
    char pad_F8[0x30];
    struct Moby *target;        /* 0x128 */
    char pad_12C[0x38];
    SoundCrossfader engineSound;    /* 0x164 */
    SoundCrossfader waterSound; /* 0x178 */
} SpeedBoatVars;

typedef struct MobyModel {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyModel;

typedef struct MobyType {
    int unk_00;
    const MobyModel *models;    /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;              /* 0x30 */
    char pad_3C[4];
    const MobyType *type;       /* 0x40 */
    unsigned char model;        /* 0x44 */
    unsigned char state;        /* 0x45 */
    char pad_46[0x12];
    SpeedBoatVars *vars;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

struct EnemySpeedBoatContent;

extern Moby *g_vsPCurrentSection;
extern const SoundCrossfaderConfig D_L17_001FA3C8;
extern void EnemySpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *target, const VEC3 *slot, int index);
extern void EnemySpeedBoat_UpdatePushed__FP4Moby(Moby *moby);
extern void EnemySpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire);
extern void EnemySpeedBoat_UpdateDeath__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(SoundCrossfader *fader, const SoundCrossfaderConfig *config);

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

static __inline__ unsigned int GetModelId(const Moby *moby)
{
    return moby->type->models[moby->model].id;
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}


void Update__21EnemySpeedBoatContentP4MobyT1PC4VEC320VehicleFormationFirei(struct EnemySpeedBoatContent *self, Moby *moby, Moby *target, const VEC3 *slot, int fire, int index)
{
    SpeedBoatVars *vars = moby->vars;
    float speed;
    float low;
    float high;

    ClearVec3(&vars->force);
    vars->target = target;
    if (!vars->onGround && GetModelId(g_vsPCurrentSection) == 0xACE0F23B)
        fire = 0;
    switch (moby->state) {
    case 0:
        EnemySpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i(moby, target, slot, index);
        if (moby->flags & 1)
            EnemySpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 1:
        EnemySpeedBoat_UpdatePushed__FP4Moby(moby);
        if (moby->flags & 1)
            EnemySpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 2:
        EnemySpeedBoat_UpdateDeath__FP4Moby(moby);
        break;
    case 3:
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&vars->rotation, &vars->rotationSpeed, &vars->targetRotation, 7.0f * (1.0f / 25.0f), 0.791889548f);
    CopyVec3(&vars->lastPosition, &moby->position);
    speed = (vars->speed - 28.0f * 0.44704f * (1.0f / 25.0f)) / ((52.0f - 28.0f) * 0.44704f * (1.0f / 25.0f));
    low = 0.0f;
    high = 1.0f;
    speed = *ClampRef(&speed, &low, &high);
    SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&vars->engineSound, &D_L17_001FA3C8, speed);
    if (vars->onGround)
        SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&vars->waterSound, &D_L17_001FA3C8, speed);
    else if (vars->waterSound.active)
        SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(&vars->waterSound, &D_L17_001FA3C8);
}
