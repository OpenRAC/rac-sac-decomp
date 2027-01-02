/* EnemyJetSki_UpdateNormal__FP4MobyT0PC4VEC3i -- 1348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Normal driving of the enemy jet ski: avoids the obstacles, steers to its place in
 * the formation, applies gravity, slides smoothly towards the goal and reacts
 * to the collisions of the frame. The step of the slide is counted at 1/25 s, its
 * decay still at 1/30 s.
 * Both branches of the test of the rider's animation make the same call, as in
 * the original code. The collision result is also compared with 1 before it is
 * compared with 2 and 3, a redundant test that the original code makes too.
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i.c.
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

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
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

extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern const QUAT D_L17_0032CDA0;

static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

/* Starts an animation of the rider on top of the one of the jet ski. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float weight)
{
    VehicleEnemy *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(*moby->animSet->animations + 0x80, moby->animSet->instance);
    if (v->riderAnim == 8) {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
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
    moby->fireState = 5;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L17_0032CDA0;
}

extern const VehicleEnemyConfig D_L17_0022F728;
extern const VehicleConfig D_L17_001FA2D8;
extern const SoundCrossfaderConfig D_L17_001FA368;
extern SoundHandle g_l06rSoundHandle[];
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float volume);
extern Moby *StickyBomb_AnyAttachedToMe__FP4Moby(Moby *m);
extern int EnemyJetSki_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(Moby *m, Moby *formation, VEC3 *goal, const VEC3 *target, int single);
static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }

/* Largest correction per frame; the jet skis catch up faster in single file. */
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

void EnemyJetSki_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *formation, const VEC3 *target, int single)
{
    VehicleEnemy *v = moby->vars;
    VEC3 goal, look;
    VEC2 slide, cur, flat, delta;
    float yaw, step;
    int avoid;

    avoid = EnemyJetSki_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(moby, formation, &goal, target, single);
    if (StickyBomb_AnyAttachedToMe__FP4Moby(g_cvPMoby))
        yaw = 0.0f;
    else
        yaw = ClankVehicle_GetYaw__FPC4Moby(g_cvPMoby);
    VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(moby, &look, &goal, yaw, avoid, &D_L17_0022F728);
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
    if (!v->rammed) {
        int hit = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L17_001FA2D8, 0);

        if (hit != 1) {
            if (hit == 2) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(7), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->splash, moby, Sound(23), &D_L17_001FA368, 1.0f);
            } else if (hit == 3) {
                moby->state = 3;
                moby->flags |= 0x20;
                StopFire(moby);
                return;
            }
        }
    }
    Orient(moby, &v->up, &look, 0.18f);
    if (!(moby->flags & 8))
        VehicleEnemy_Moved__FP4Moby(moby);
}
