/* Update__20EnemyEliteCarContentP4MobyT1PC4VEC320VehicleFormationFirei -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an elite car of a formation for its state, then the smoothing of its rotation and the
 * sound of its engine. The last car left goes ahead of the player unless a van is active.
 * The clamped speed is also written back to memory and not read again, as in the original code.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/Update__17EnemyCycleContentP4MobyT1PC4VEC320VehicleFormationFirei.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[8]; } SoundCrossfaderConfig;

typedef struct EliteCar {
    char pad_00[0x2C];
    float speed;                /* 0x2C */
    char pad_30[0x14];
    VEC3 velocity;              /* 0x44 */
    char pad_50[0x64];
    QUAT rotation;              /* 0xB4 */
    char pad_C4[0x10];
    QUAT targetRotation;        /* 0xD4 */
    float rotationSpeed;        /* 0xE4 */
    VEC3 lastPosition;          /* 0xE8 */
    char pad_F4[8];
    struct Moby *link;          /* 0xFC */
    char pad_100[0x38];
    SoundCrossfader engine;     /* 0x138 */
    struct Moby *rocket;        /* 0x14C */
} EliteCar;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;              /* 0x30 */
    char pad_3C[9];
    unsigned char state;        /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    char pad_47[0x11];
    EliteCar *vars; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

struct EnemyEliteCarContent;
extern void EnemyEliteCar_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *formation, const VEC3 *slot, int index);
extern void EnemyEliteCar_UpdatePushed__FP4Moby(Moby *moby);
extern void EnemyEliteCar_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire);
extern void EnemyEliteCar_UpdateSpinout__FP4Moby(Moby *moby);
extern void EnemyEliteCar_UpdateAhead__FP4Moby(Moby *moby);
extern void EnemyEliteCar_UpdateDeath__FP4Moby(Moby *moby);
extern int VehicleFormation_GetCount__FPC4Moby(const Moby *formation);
extern int EnemyVan_AnyActive__Fv(void);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);
extern const QUAT D_L26_003367A0;
extern const SoundCrossfaderConfig D_L26_00203B80;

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

/* Drops the attack under way. */
static __inline__ void StopFire(Moby *moby)
{
    EliteCar *v = (EliteCar *)moby->vars;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == 7) {
        if (v->rocket)
            MOBY_DestroyMoby__FP4MobybN21(v->rocket, 1, 1, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
    }
    moby->fireState = 0;
    v->targetRotation = D_L26_003367A0;
}

/* Sends the car ahead of the player for a while. */
static __inline__ void GoAhead(Moby *moby)
{
    moby->state = 3;
    StopFire(moby);
    moby->timer = 75.0f;
}

void Update__20EnemyEliteCarContentP4MobyT1PC4VEC320VehicleFormationFirei(struct EnemyEliteCarContent *self, Moby *moby, Moby *formation, const VEC3 *slot, int fire, int index)
{
    EliteCar *v = moby->vars;
    float speed;

    ClearVec3(&v->velocity);
    v->link = formation;
    switch (moby->state) {
    case 0:
        if (VehicleFormation_GetCount__FPC4Moby(formation) == 1 && !EnemyVan_AnyActive__Fv())
            GoAhead(moby);
        EnemyEliteCar_UpdateNormal__FP4MobyT0PC4VEC3i(moby, formation, slot, index);
        if (moby->flags & 1)
            EnemyEliteCar_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 1:
        EnemyEliteCar_UpdatePushed__FP4Moby(moby);
        if (moby->flags & 1)
            EnemyEliteCar_UpdateFire__FP4Moby20VehicleFormationFire(moby, fire);
        break;
    case 2:
        EnemyEliteCar_UpdateSpinout__FP4Moby(moby);
        break;
    case 3:
        EnemyEliteCar_UpdateAhead__FP4Moby(moby);
        if (EnemyVan_AnyActive__Fv())
            moby->state = 0;
        break;
    case 4:
        EnemyEliteCar_UpdateDeath__FP4Moby(moby);
        break;
    case 5:
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&v->rotation, &v->rotationSpeed, &v->targetRotation, 9.0f * (1.0f / 25.0f), 0.7408182f);
    CopyVec3(&v->lastPosition, &moby->position);
    speed = Clamp01((v->speed - 28.0f * 0.44704f * (1.0f / 25.0f)) / ((52.0f - 28.0f) * 0.44704f * (1.0f / 25.0f)));
    SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&v->engine, &D_L26_00203B80, speed);
}
