/* EnemyEliteCar_UpdateNormal__FP4MobyT0PC4VEC3i -- 1532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Normal driving of the elite car: avoids the obstacles, steers to its place in the formation or
 * aims beyond the player during two of its attack animations, falls when off the ground, slides
 * smoothly towards the goal and reacts to the collisions of the frame. The step of the slide
 * is counted at 1/25 s, its decay still at 1/30 s.
 * The collision result 1 is tested first although it needs no action, as in the original code.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;
    const void *type;
    unsigned char index, state, fireState, pad47;
    char *animSet;
    char pad4C[8];
    void *data;
    void *vars;
    char pad5C[8];
    unsigned flags;
    char pad68[8];
    float timer;
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern float sqrtf(float);
extern Moby *g_cvPMoby;
typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;

typedef struct VehicleHit {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
} VehicleHit;

typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;

/* State shared by the enemy vehicles of the race levels. */
typedef struct VehicleEnemy {
    VEC3 up;                /* 0x00 */
    char pad0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad1F;
    float steer;            /* 0x20 */
    char pad24[8];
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
    ANIM_Manipulator turret; /* 0xA0 */
    QUAT torso;             /* 0xD4 */
    float fireAngle;        /* 0xE4 */
    VEC3 lastPos;           /* 0xE8 */
    float pathSpeed;        /* 0xF4 */
    int burst;              /* 0xF8 */
    Moby *link;             /* 0xFC */
    char pad100[0x38];
    SoundCrossfader engine; /* 0x138 */
    Moby *rocket;           /* 0x14C */
} VehicleEnemy;

typedef struct Formation {
    char pad00[0xD];
    unsigned char singleFile;
} Formation;

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void MarkHit(VehicleHit *h, int bit) { h->flags |= bit; }

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

static __inline__ float Vec2Normalize(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-7f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

static __inline__ const float *MinRef(const float *a, const float *b) { return *a < *b ? a : b; }
static __inline__ void FlatAdd(VEC2 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->z + b->z; }
static __inline__ void Vec2Copy(VEC2 *out, const VEC2 *v) { out->x = v->x; out->y = v->y; }
static __inline__ void FlatAddScaled(VEC3 *out, const VEC2 *v, float s) { out->x += v->x * s; out->z += v->y * s; }
static __inline__ float Min(float a, float b) { return *MinRef(&a, &b); }

/* Critically damped spring; step is the frequency times the frame time and
 * decay is exp(-step) for a step counted at 1/30 s. */
static __inline__ float Spring(float *vel, float d, float step, float decay)
{
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    return n;
}

typedef struct VehicleEnemyConfig { int data[6]; } VehicleEnemyConfig;
extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *m, VEC3 *look, const VEC3 *goal, float yaw, int avoid, const VehicleEnemyConfig *c);
extern int VehicleFormation_GetSingleFile__FP4Moby(Moby *f);
extern int EnemyEliteCar_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(Moby *m, Moby *formation, VEC3 *goal, const VEC3 *target, int single);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern const VehicleEnemyConfig D_L26_00237428;
extern const VehicleEnemyConfig D_L26_00237440;
extern const VehicleConfig D_L26_00203A90;
extern const QUAT D_L26_003367A0;
extern SoundHandle g_l09rSoundHandle[];
static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void Vec3Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *v, float s) { out->x = v->x * s; out->y = v->y * s; out->z = v->z * s; }

/* Drops the attack under way. */
static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = (VehicleEnemy *)moby->vars;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == 7) {
        if (v->rocket)
            MOBY_DestroyMoby__FP4MobybN21(v->rocket, 1, 1, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
    }
    moby->fireState = 0;
    v->torso = D_L26_003367A0;
}

/* Largest correction per frame; the cars catch up faster in single file. */
static __inline__ float SlideLimit(Moby *formation)
{
    return VehicleFormation_GetSingleFile__FP4Moby(formation) ? 4.0f * (1.0f / 25.0f) : 1.0f / 25.0f;
}

static __inline__ void SlideTo(VEC2 *out, float *speed, const VEC2 *cur, const VEC2 *goal, float step, float decay)
{
    float gx = goal->x, gy = goal->y;
    float dx = cur->x - gx;
    float dy = cur->y - gy;
    float len = sqrtf(dx * dx + dy * dy);
    float n = Spring(speed, len, step, decay);

    if (n <= 0.0f) {
        *speed = 0.0f;
        out->x = gx;
        out->y = gy;
    } else {
        float k = n / len;

        out->x = gx + dx * k;
        out->y = gy + dy * k;
    }
}

void EnemyEliteCar_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *formation, const VEC3 *target, int single)
{
    VehicleEnemy *v = moby->vars;
    const VehicleEnemyConfig *config = &D_L26_00237428;
    VEC3 goal, look;
    VEC2 slide, cur, flat, delta;
    float yaw, step;
    int avoid = 1;
    int hit;

    if (moby->fireState == 0) {
        avoid = EnemyEliteCar_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(moby, formation, &goal, target, single);
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == 6 || MOBY_GetMobyAnim__FPC4Moby(moby) == 4) {
        Vec3Subtract(&look, &g_cvPMoby->mat.pos, &moby->mat.pos);
        Vec3Scale(&look, &look, 2.0f);
        Vec3Add(&goal, target, &look);
    } else {
        avoid = EnemyEliteCar_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(moby, formation, &goal, target, single);
        if (!((Formation *)v->link->data)->singleFile)
            config = &D_L26_00237440;
    }
    yaw = ClankVehicle_GetYaw__FPC4Moby(g_cvPMoby);
    VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(moby, &look, &goal, yaw, avoid, config);
    if (!v->onGround) {
        if (v->gravityVel > 0.0f)
            v->gravityVel -= 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        else
            v->gravityVel -= 20.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (v->gravityVel < -25.0f * (1.0f / 25.0f))
            v->gravityVel = -25.0f * (1.0f / 25.0f);
    }
    v->velocity.y += v->gravityVel;
    FlatAdd(&slide, &moby->mat.pos, &v->velocity);
    Vec2Copy(&cur, &slide);
    flat.x = goal.x;
    flat.y = goal.z;
    SlideTo(&slide, &v->pathSpeed, &cur, &flat, 3.0f * (1.0f / 25.0f), 0.90483743f);
    delta.x = slide.x - cur.x;
    delta.y = slide.y - cur.y;
    step = Min(Vec2Normalize(&delta, &delta), SlideLimit(formation));
    FlatAddScaled(&v->velocity, &delta, step);
    MarkHit(&v->hits[0], 8);
    MarkHit(&v->hits[1], 8);
    hit = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L26_00203A90, 0);
    if (hit != 1) {
        if (hit == 2) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(6), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        } else if (hit == 3) {
            moby->state = 5;
            moby->flags |= 0x20;
            StopFire(moby);
            return;
        }
    }
    Orient(moby, &v->up, &look, 0.2f);
    if (!(moby->flags & 8))
        VehicleEnemy_Moved__FP4Moby(moby);
}
