/* Skier_UpdateNormal__FP4MobyT0PC4VEC3i -- 1884 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Normal skiing: avoids the obstacles, steers to the place in the formation,
 * applies gravity, slides smoothly towards the goal, reacts to the collisions of
 * the frame, and keeps the sounds and the body animation up to date. The step of
 * the slide is counted at 1/50 s, its decay still at 1/60 s.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;
    const void *type;       /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *data;             /* 0x54 */
    void *vars;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;            /* 0x0C */
} MobyType;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad_00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad_04[2]; float weight; } ANIM_Secondary;

typedef struct VehicleHit {
    char pad_00[0xC];
    unsigned short flags;   /* 0x0C */
    char pad_0E[0xA];
} VehicleHit;

typedef struct Skier {
    VEC3 up;                /* 0x00 */
    char pad_0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad_1F[0xD];
    float speed;            /* 0x2C */
    char pad_30[0x14];
    VEC3 velocity;          /* 0x44 */
    float gravityVel;       /* 0x50 */
    char pad_54[0xC];
    VehicleHit hits[2];     /* 0x60 */
    char pad_90[0x10];
    int bodyAnim;           /* 0xA0 */
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char pad_B8[0x3C];
    QUAT torso;             /* 0xF4 */
    char pad_104[4];
    float pathSpeed;        /* 0x108 */
    char pad_10C[0x50];
    char charge[0x68];      /* 0x15C: particles of the weapon */
    unsigned int skiSound;  /* 0x1C4 */
    Moby *link;             /* 0x1C8 */
    char pad_1CC;
    unsigned char bigAirPlayed;   /* 0x1CD */
    unsigned char triggerPlayed;  /* 0x1CE */
} Skier;

typedef struct Formation {
    char pad_00[0xD];
    unsigned char singleFile;   /* 0x0D */
} Formation;

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
typedef struct VehicleEnemyConfig { int data[6]; } VehicleEnemyConfig;

extern Moby *g_cvPMoby;
extern const VehicleEnemyConfig D_L08_00224EC0;
extern const VehicleEnemyConfig D_L08_00224ED8;
extern const VehicleConfig D_L08_001F0440;
extern const QUAT D_L08_003218E8;
extern SoundHandle D_L08_00321BF0;
extern SoundHandle D_L08_00321C08;
extern SoundHandle D_L08_00321C10;

extern float sqrtf(float x);
extern int Skier_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(Moby *m, Moby *formation, VEC3 *goal, const VEC3 *target, int single);
extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *m, VEC3 *look, const VEC3 *goal, float yaw, int avoid, const VehicleEnemyConfig *c);
extern int VehicleFormation_GetSingleFile__FP4Moby(Moby *f);
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(ANIM_BlendInfo *b, int on, float time);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float pitch);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int check_loop);
extern int SnowboardHelpController_IsInBigAir__FPC4VEC3(const VEC3 *pos);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *triggers, const VEC3 *pos);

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
static __inline__ float Min(float a, float b) { return *MinRef(&a, &b); }
static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}
static __inline__ void FlatAdd(VEC2 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->z + b->z; }
static __inline__ void Vec2Copy(VEC2 *out, const VEC2 *v) { out->x = v->x; out->y = v->y; }
static __inline__ void FlatAddScaled(VEC3 *out, const VEC2 *v, float s) { out->x += v->x * s; out->z += v->y * s; }
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void MarkHit(VehicleHit *h, int bit) { h->flags |= bit; }
static __inline__ Skier *Vars(Moby *moby) { return (Skier *)moby->vars; }
static __inline__ int IsRiderAnim(const Skier *v, int anim) { return v->riderAnim == anim; }

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

/* Critically damped spring; step is the frequency times the frame time and
 * decay is exp(-step) for a step counted at 1/60 s. */
static __inline__ float Spring(float *vel, float d, float step, float decay)
{
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    return n;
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

/* Largest correction per frame; the skiers catch up faster in single file. */
static __inline__ float SlideLimit(Moby *formation)
{
    return VehicleFormation_GetSingleFile__FP4Moby(formation) ? 4.0f * (1.0f / 25.0f) : 1.0f / 25.0f;
}

/* Blends to a new animation of the whole body. */
static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    Vars(moby)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

/* Lowers the weapon and turns the torso back to the front. */
static __inline__ void StopFire(Moby *moby)
{
    Skier *v = Vars(moby);

    if (!IsRiderAnim(v, 20)) {
        ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(&v->rider.instance->blend, 1, 0.15f);
        v->riderAnim = 20;
    }
    moby->phase = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L08_003218E8;
}

void Skier_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *moby, Moby *formation, const VEC3 *target, int single)
{
    Skier *v = moby->vars;
    const VehicleEnemyConfig *config;
    VEC3 goal, look;
    VEC2 slide, cur, flat, delta;
    float yaw, step;
    int avoid, hit;

    avoid = Skier_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(moby, formation, &goal, target, single);
    yaw = ClankVehicle_GetYaw__FPC4Moby(g_cvPMoby);
    config = &D_L08_00224EC0;
    if (!((Formation *)v->link->data)->singleFile && moby->phase != 0)
        config = &D_L08_00224ED8;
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
    SlideTo(&slide, &v->pathSpeed, &cur, &flat, 6.0f * (1.0f / 50.0f), 0.90483743f);
    delta.x = slide.x - cur.x;
    delta.y = slide.y - cur.y;
    step = Min(Vec2Normalize(&delta, &delta), SlideLimit(formation));
    FlatAddScaled(&v->velocity, &delta, step);
    MarkHit(&v->hits[0], 8);
    MarkHit(&v->hits[1], 8);
    hit = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L08_001F0440, 0);
    if (hit == 1) {
        MOBY_StopSound__FUi(v->skiSound);
        SetBodyAnim(moby, 15);
    } else if (hit == 2) {
        v->skiSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L08_00321BF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        SetBodyAnim(moby, 16);
    } else if (hit == 3) {
        MOBY_StopSound__FUi(v->skiSound);
        moby->mode = 4;
        moby->flags |= 0x20;
        StopFire(moby);
        return;
    }
    Orient(moby, &v->up, &look, 0.6f);
    if (!(moby->flags & 8))
        VehicleEnemy_Moved__FP4Moby(moby);
    if (SOUND_IsHandleValid__FUi(v->skiSound)) {
        /* From 28 to 52 miles per hour. */
        float t = (v->speed - 28.0f * 0.44704f * (1.0f / 25.0f)) / ((52.0f - 28.0f) * 0.44704f * (1.0f / 25.0f));
        float slowest = 0.0f, fastest = 1.0f;

        t = *ClampRef(&t, &slowest, &fastest);
        SOUND_SetPitchScale__FUif(v->skiSound, t * 0.45f + 0.8f);
    }
    switch (v->bodyAnim) {
    case 14:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            SetBodyAnim(moby, 15);
        break;
    case 16:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            SetBodyAnim(moby, 0);
        break;
    }
    if (!v->bigAirPlayed && !v->onGround && SnowboardHelpController_IsInBigAir__FPC4VEC3(&moby->mat.pos)) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L08_00321C08, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        v->bigAirPlayed = 1;
    }
    if (!v->triggerPlayed && !v->onGround
        && TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(*(Moby **)MOBY_GetType__FUi(0x97543150)->mobys->data, &moby->mat.pos)) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L08_00321C10, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        v->triggerPlayed = 1;
    }
}
