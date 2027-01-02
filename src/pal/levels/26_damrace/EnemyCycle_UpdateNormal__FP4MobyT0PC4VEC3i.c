/* EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i -- 1448 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Normal driving of the enemy cycle: avoids the obstacles, steers to its place in
 * the formation, applies gravity, slides smoothly towards the goal and reacts
 * to the collisions of the frame. The step of the slide is counted
 * at 1/25 s, its decay still at 1/30 s.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyFuncs {
    char pad00[0x10];
    int (*damage)(struct Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source);
} MobyFuncs;

typedef struct MobyModel { char pad00[0x20]; unsigned id; char pad24[0x10]; } MobyModel;
typedef struct MobyType { int pad00; const MobyModel *models; int pad08[2]; const MobyFuncs *funcs; char pad14[0x1C]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;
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
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern float sqrtf(float);
extern Moby *g_cvPMoby;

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
typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad04[2]; float weight; } ANIM_Secondary;
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(ANIM_BlendInfo *b, int on, float time);
typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;

typedef struct VehicleHit {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
} VehicleHit;

/* Something attached to a vehicle, released with it. */
struct VehicleEffect;

typedef struct EffectMethod { short offset, pad02; void (*call)(void *self, Moby *owner); } EffectMethod;
typedef struct EffectEndMethod { short offset, pad02; int (*call)(void *self, Moby *owner); } EffectEndMethod;

typedef struct VehicleEffectTable {
    EffectMethod slot0, slot1, release, slot3;
    EffectEndMethod stop;               /* tells whether the effect still ran */
} VehicleEffectTable;

typedef struct VehicleEffect {
    int pad00[2];
    const VehicleEffectTable *table;    /* 0x08 */
} VehicleEffect;

typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;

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
    int bodyAnim;           /* 0xA0 */
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char padB8[8];
    ANIM_Manipulator turret; /* 0xC0 */
    QUAT torso;             /* 0xD4 */
    float fireAngle;        /* 0xE4 */
    VEC3 lastPos;           /* 0xE8 */
    float pathSpeed;        /* 0xF4 */
    int burst;              /* 0xF8 */
    union {
        struct {
            char charge[0x28];      /* 0x00 */
            Moby *link;             /* 0x28 */
            unsigned char bigShot;  /* 0x2C */
            int pad30;
            VehicleEffect *effects; /* 0x30 */
            SoundCrossfader engine; /* 0x34 */
        } car;
        struct {
            unsigned char missile;  /* 0x00 */
            char pad01;
            unsigned char rammed;   /* 0x02 */
            VEC3 drift;             /* 0x04 */
            Moby *glow;             /* 0x10 */
            VehicleEffect *effects; /* 0x14 */
            char reticle[0x28];     /* 0x18 */
            BoatTrail trail;        /* 0x40 */
            BoatSpray spray;        /* 0x60 */
            SoundCrossfader engine; /* 0x64 */
            SoundCrossfader splash; /* 0x78 */
        } eliteBoat;
        struct {
            Moby *link;             /* 0x00 */
            unsigned char missile;  /* 0x04 */
            unsigned char rammed;   /* 0x05 */
            float yaw;              /* 0x08 */
            int pad0C;
            char reticle[0x28];     /* 0x10 */
            VehicleEffect *effects; /* 0x38 */
            SoundCrossfader engine; /* 0x3C */
            Moby *rocket;           /* 0x50 */
        } eliteCar;
    } u;                            /* 0xFC */
} VehicleEnemy;

typedef struct Formation {
    char pad00[0xD];
    unsigned char singleFile;
} Formation;

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
typedef struct VehicleEnemyConfig { int data[6]; } VehicleEnemyConfig;
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *m, VEC3 *look, const VEC3 *goal, float yaw, int avoid, const VehicleEnemyConfig *c);
extern int VehicleFormation_GetSingleFile__FP4Moby(Moby *f);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void MarkHit(VehicleHit *h, int bit) { h->flags |= bit; }

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

/* Critically damped spring; step is the frequency times the frame time and
 * decay is exp(-step) for a step counted at 1/30 s. */
static __inline__ float Spring(float *vel, float d, float step, float decay)
{
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    return n;
}

extern const QUAT D_L26_003367A0;
static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

/* Starts an animation of the rider on top of the one of the cycle. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float weight)
{
    VehicleEnemy *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(0, moby->animSet + 0x88);
    if (v->riderAnim == 8) {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
        ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(&v->rider.instance->blend, 0, 0.15f);
    } else {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    }
    v->riderAnim = anim;
    v->rider.weight = weight;
}

static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = Vars(moby);

    if (v->riderAnim == 1)
        SetRiderAnim(moby, 2, 1.0f);
    moby->fireState = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->u.car.charge))
        PAR_DestroyGroup__FP9PAR_Group(v->u.car.charge);
    v->torso = D_L26_003367A0;
}

extern const VehicleEnemyConfig D_L26_00237380;
extern const VehicleEnemyConfig D_L26_00237398;
extern const VehicleConfig D_L26_002039E0;
extern SoundHandle g_l09rSoundHandle[];
extern int StickyBomb_AnyAttachedToMe__FP4Moby(Moby *m);
extern int EnemyCycle_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(Moby *m, Moby *formation, VEC3 *goal, const VEC3 *target, int single);
static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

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

void EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *formation, const VEC3 *target, int single)
{
    VehicleEnemy *v = moby->vars;
    const VehicleEnemyConfig *config;
    VEC3 goal, look;
    VEC2 slide, cur, flat, delta;
    float yaw, step;
    int avoid, hit, chase;

    chase = StickyBomb_AnyAttachedToMe__FP4Moby(g_cvPMoby) != 0;
    config = chase ? &D_L26_00237398 : &D_L26_00237380;
    if (moby->fireState == 0 || moby->fireState == 5) {
        avoid = EnemyCycle_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(moby, formation, &goal, target, single);
    } else {
        avoid = EnemyCycle_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(moby, formation, &goal, target, single);
        if (!((Formation *)v->u.car.link->data)->singleFile)
            config = &D_L26_00237398;
    }
    if (chase)
        yaw = 0.0f;
    else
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
    SlideTo(&slide, &v->pathSpeed, &cur, &flat, 5.0f * (1.0f / 25.0f), 0.84648174f);
    delta.x = slide.x - cur.x;
    delta.y = slide.y - cur.y;
    step = Min(Vec2Normalize(&delta, &delta), SlideLimit(formation));
    FlatAddScaled(&v->velocity, &delta, step);
    MarkHit(&v->hits[0], 8);
    MarkHit(&v->hits[1], 8);
    hit = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L26_002039E0, 0);
    if (hit == 3) {
        moby->state = 4;
        moby->flags |= 0x20;
        StopFire(moby);
        return;
    }
    if (hit == 2)
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(7), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    Orient(moby, &v->up, &look, 0.25f);
    if (!(moby->flags & 8))
        VehicleEnemy_Moved__FP4Moby(moby);
}
