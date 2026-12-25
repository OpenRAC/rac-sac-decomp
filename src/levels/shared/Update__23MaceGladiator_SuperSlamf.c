/* Update__23MaceGladiator_SuperSlamf -- 1680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the giant gladiator's super slam: while the mace comes down, the enemies near
 * the player that face it are thrown into their reaction state; when it hits the ground, it sends out
 * a shock wave, scatters pieces of concrete and shakes the camera.
 *
 * The shake has a random direction and the length one.
 * The position of the player is fetched before the concrete is scattered but never read.
 * The w component of the point under the mace is set but not read here, and so is the
 * one of the point each piece of concrete flies to.
 * The results of the ray to the ground, of the clamp to the floor and of the calls that
 * spawn the concrete are not used.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

/* State of an arena enemy that fights beside the gladiator. */
typedef struct EnemyContent {
    char pad_000[0x2C];
    int shockWave;                  /* 0x02C, of the gladiator */
    StateMachine machine;           /* 0x030 */
    char pad_038[0x98];
    State react;                    /* 0x0D0 */
    State state2;                   /* 0x0E4 */
    char pad_0F8[0x44];
    State state1;                   /* 0x13C */
    State state3;                   /* 0x150 */
} EnemyContent;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    EnemyContent *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;                             /* 0x80 */

typedef struct ArenaBlackboard {
    int unk_00;                     /* 0x00 */
    unsigned char attackState;      /* 0x04 */
} ArenaBlackboard;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    ArenaBlackboard *blackboard;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct SuperSlamConfig {
    char pad_00[0x18];
    float hitStart;                 /* 0x18 */
    float hitEnd;                   /* 0x1C */
    char pad_20[4];
    float reach;                    /* 0x24 */
    float radius;                   /* 0x28 */
    float height;                   /* 0x2C */
} SuperSlamConfig;

typedef struct SuperSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[8];
    const SuperSlamConfig *config;  /* 0x10 */
} SuperSlam;

typedef struct CollSurfaceInfo {
    char data[0x20];
} CollSurfaceInfo;

typedef struct FlatShockWave_Params FlatShockWave_Params;
typedef struct ShockwaveTroupe ShockwaveTroupe;
typedef struct ShockwaveParams ShockwaveParams;

extern Moby *D_L03_003DC7B0;
extern unsigned int D_L03_003DC7B4;
extern float D_L03_00302A44;
extern int D_L03_00294CD0;
extern FlatShockWave_Params D_L03_003D6D38;
extern ShockwaveTroupe D_L03_003DC790;
extern const ShockwaveParams D_L03_002D5040;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *pos);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *surface, const VEC4 *pos, float bottom, int a, int b);
extern int FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(VEC4 *pos, FlatShockWave_Params *params, int system);
extern void MaceGladiator_ShockwaveCallback__FP4MobyPC4VEC3f(Moby *moby, const VEC3 *pos, float radius);
extern void ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(
    ShockwaveTroupe *troupe, const VEC4 *pos, float radius, const ShockwaveParams *params, Moby *moby,
    void (*callback)(Moby *moby, const VEC3 *pos, float radius));
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int ArenaMGConcrete_Spawn__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *from, const VEC4 *to);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *velocity);
extern void Update__16ArenaWindUpMeleef(SuperSlam *self, float dt);

/* Finds the point a given distance ahead; the height is left to the caller. */
static __inline__ void PointAhead(VEC4 *out, const VEC4 *forward, float distance, const VEC4 *pos)
{
    out->x = pos->x + forward->x * distance;
    out->z = pos->z + forward->z * distance;
}

/* Difference of two points on the ground plane. */
static __inline__ void FlatDelta(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

#define RAND_SCALE 4.65661287e-10f
#define RAND_SIGNED(limit) ((float)rand() * (2.0f * (limit) * RAND_SCALE) - (limit))

static __inline__ float RandUnit(void)
{
    return (float)rand() * RAND_SCALE;
}

static __inline__ float RandBetween(float lo, float hi)
{
    float d;

    d = hi - lo;
    return lo + d * RandUnit();
}

static __inline__ float SquareRoot(float x)
{
    return sqrtf(x);
}

/* Random direction, evenly spread over the sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = RAND_SIGNED(1.0f);
    angle = RAND_SIGNED(3.14159274f);
    c = cosf(angle);
    s = SquareRoot(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = SquareRoot(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

/* Random vector of the given length. */
static __inline__ void RandomVector(VEC3 *out, float length)
{
    RandomDirection(out);
    out->x *= length;
    out->y *= length;
    out->z *= length;
}

/* Random offset on the ground within a radius. */
static __inline__ void RandomOffset(VEC3 *out, float radius)
{
    float limit;

    out->z = RandBetween(-radius, radius);
    limit = sqrtf(radius * radius - out->z * out->z);
    out->x = RandBetween(-limit, limit);
    out->y = 0.0f;
}

void Update__23MaceGladiator_SuperSlamf(SuperSlam *self, float dt)
{
    Moby *moby = self->machine->moby;
    ArenaBlackboard *blackboard = self->machine->blackboard;
    EnemyContent *content = moby->state;

    if (blackboard->attackState == 2) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        VEC4 point;

        if (time >= self->config->hitStart && time <= self->config->hitEnd) {
            const VEC4 *target;
            VEC2 delta;

            PointAhead(&point, &moby->forward, self->config->reach, &moby->pos);
            point.y = moby->pos.y + self->config->height;
            point.w = 1.0f;
            /* Enemies near the gladiator that face it react to a hit close to the player. */
            target = ENEMYTARGET_GetTargetPos__FUi(0);
            delta.x = point.x - target->x;
            delta.y = point.z - target->z;
            if (delta.x * delta.x + delta.y * delta.y <= self->config->radius * self->config->radius) {
                unsigned int i;

                for (i = 0; i < D_L03_003DC7B4; i++) {
                    Moby *other = &D_L03_003DC7B0[i];

                    if (other != moby && (other->flags & 1)) {
                        VEC2 delta;

                        FlatDelta(&delta, &moby->pos, &other->pos);
                        if (delta.x * other->forward.x + delta.y * other->forward.z >= 0.0f
                            && delta.x * delta.x + delta.y * delta.y <= 64.0f) {
                            EnemyContent *content = other->state;

                            if (content->machine.current == &content->state1 || content->machine.current == &content->state2
                                || content->machine.current == &content->state3) {
                                SetActiveState__12StateMachineP5State(&content->machine, &content->react);
                            }
                        }
                    }
                }
            }
        }
        if (content->shockWave == 0 && time >= 0.333333343f - dt * 0.5f && time <= 0.333333343f + dt * 0.5f) {
            VEC3 target;
            CollSurfaceInfo surface;
            VEC3 pos;
            float ground;
            unsigned int i;

            PointAhead(&point, &moby->forward, self->config->reach, &moby->pos);
            point.y = self->config->height;
            MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &ground, &surface, &point, point.y - D_L03_00302A44, 0x38, 0);
            point.y = self->config->height - ground + 0.1f;
            content->shockWave = FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(&point, &D_L03_003D6D38, D_L03_00294CD0);
            ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(
                &D_L03_003DC790, &point, 0.0f, &D_L03_002D5040, moby, MaceGladiator_ShockwaveCallback__FP4MobyPC4VEC3f);
            ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
            for (i = 0; i < 8.0f; i++) {
                VEC3 dir;
                VEC4 end;
                VEC3 offset;
                float angle;
                float spread;
                float scatter;
                float distance;

                dir.y = 0.0f;
                angle = RandUnit() * 2.0f * 3.14159274f;
                spread = 5.0f;
                scatter = 10.0f;
                dir.x = cosf(angle);
                dir.z = sinf(angle);
                distance = RandUnit() * spread;
                pos.x = point.x + dir.x * distance;
                pos.y = point.y + dir.y * distance;
                pos.z = point.z + dir.z * distance;
                RandomOffset(&offset, RandUnit() * scatter);
                end.w = 1.0f;
                end.x = pos.x + offset.x;
                end.y = pos.y + offset.y;
                end.z = pos.z + offset.z;
                GU_ClampToFloor__FP4VEC3fPfb(&end, 3.0f, 0, 1);
                ArenaMGConcrete_Spawn__FP4MobyPC4VEC3T1(moby, &pos, &end);
            }
            RandomVector(&pos, 1.0f);
            CAMSHAKE_VelocityImpulse__FPC4VEC3(&pos);
        }
    }
    Update__16ArenaWindUpMeleef(self, dt);
}
