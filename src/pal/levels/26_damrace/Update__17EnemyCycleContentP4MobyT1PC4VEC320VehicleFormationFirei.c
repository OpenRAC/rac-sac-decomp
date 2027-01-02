/* Update__17EnemyCycleContentP4MobyT1PC4VEC320VehicleFormationFirei -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an enemy motorcycle of a formation for its state, then the smoothing of its rotation
 * and the sound of its engine.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct SoundCrossfader { int words[8]; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int words[8]; } SoundCrossfaderConfig;

typedef struct EnemyCycleVars {
    char pad0[0x2C];
    float speed;
    char pad30[0x14];
    VEC3 force;
    char pad50[0x84];
    QUAT rotation;
    char padE4[0x10];
    QUAT targetRotation;
    float rotationSpeed;
    VEC3 lastPosition;
    char pad114[0x30];
    struct Moby *target;
    char pad148[0xC];
    SoundCrossfader engineSound;
} EnemyCycleVars;

typedef struct Moby {
    char pad0[0x30];
    VEC3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    EnemyCycleVars *vars;
    char pad5C[8];
    unsigned int flags;
} Moby;

struct EnemyCycleContent;
extern const SoundCrossfaderConfig D_L26_00203A80;
extern void EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *target, const VEC3 *slot, int index);
extern void EnemyCycle_UpdatePushed__FP4Moby(Moby *moby);
extern void EnemyCycle_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire);
extern void EnemyCycle_UpdateSpinout__FP4Moby(Moby *moby);
extern void EnemyCycle_UpdateDeath__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);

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

static __inline__ float Clamp01(float value)
{
    float low = 0.0f;
    float high = 1.0f;

    value = *ClampRef(&value, &low, &high);
    return value;
}

void Update__17EnemyCycleContentP4MobyT1PC4VEC320VehicleFormationFirei(struct EnemyCycleContent *self, Moby *moby, Moby *target, const VEC3 *slot, int fire, int index)
{
    EnemyCycleVars *vars = moby->vars;
    float speed;

    ClearVec3(&vars->force);
    vars->target = target;
    switch (moby->state) {
    case 0:
        EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i(moby, target, slot, index);
        if (moby->flags & 1)
            EnemyCycle_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 1:
        EnemyCycle_UpdatePushed__FP4Moby(moby);
        if (moby->flags & 1)
            EnemyCycle_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 2:
        EnemyCycle_UpdateSpinout__FP4Moby(moby);
        break;
    case 3:
        EnemyCycle_UpdateDeath__FP4Moby(moby);
        break;
    case 4:
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&vars->rotation, &vars->rotationSpeed, &vars->targetRotation, 9.0f * (1.0f / 25.0f), 0.7408182f);
    CopyVec3(&vars->lastPosition, &moby->position);
    speed = Clamp01((vars->speed - 28.0f * 0.44704f * (1.0f / 25.0f)) / ((52.0f - 28.0f) * 0.44704f * (1.0f / 25.0f)));
    SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&vars->engineSound, &D_L26_00203A80, speed);
}
