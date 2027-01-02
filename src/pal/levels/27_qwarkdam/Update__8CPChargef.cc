/* Update__8CPChargef -- 1456 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * The charge of a pirate captain: rises to the height of the charge, then runs at the
 * target and follows it until the player dashes, and settles down where it ends. Leaves
 * a trail and two puffs of smoke every step. In the last phase it only waits. That
 * branch is written here with an empty body: no instruction is left of it, but without it the
 * retail code would not take the address of the position on the way to the puffs.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } __attribute__((aligned(16))) VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;
typedef struct PLAYER { char pad_00[0xAC]; VEC3 velocity; } PLAYER;
typedef struct DirtTrailTroupe DirtTrailTroupe;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    float maxRadius;            /* 0x10 */
    float radiusStep;           /* 0x14 */
} GENPAR_SphereVolume;

typedef struct NavigateParams {
    char pad_00[0x18];
    float speed;                /* 0x18 */
} NavigateParams;

typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct Controller {
    char pad_00[0x58];
    AttackSlot *slots;          /* 0x58 */
} Controller;

typedef struct Navigate {
    char pad_00[0x34];
    Controller *controller;     /* 0x34 */
} Navigate;

typedef struct GridLink {
    char pad_00[0xC];
    unsigned short flags;       /* 0x0C */
} GridLink;

typedef struct PirateVars {
    char pad_00[8];
    GridLink link;              /* 0x08 */
    char pad_18[0xF4];
    unsigned int slot;          /* 0x10C */
    unsigned int target;        /* 0x110 */
} PirateVars;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[8];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;         /* 0x54 */
    PirateVars *vars;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct ChargeData {
    float time;                 /* 0x00 */
    float trail;                /* 0x04 */
    unsigned int sound;         /* 0x08 */
    unsigned char phase;        /* 0x0C */
    unsigned char tracking;     /* 0x0D */
} ChargeData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    ChargeData *data;           /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern "C" {
extern const NavigateParams D_L27_00242628;
extern DirtTrailTroupe D_L27_003423B8;
extern PLAYER *g_pActivePlayer;
extern float G_yClampDist;
extern int D_L27_0020B4B4;
extern const char D_L27_0020B518[];
extern float sqrtf(float x);
extern int rand(void);
extern void DirtTrail_UpdateEmitter__FP15DirtTrailTroupePfPC4VEC3f(DirtTrailTroupe *troupe, float *timer, const VEC3 *pos, float rate);
extern int GCP_IsDashing__FP6PLAYER(PLAYER *player);
extern const MATRIX4 *ENEMYTARGET_GetTargetMatrix__FUi(unsigned int target);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *navigate, VEC2 *target, const VEC4 *pos);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int now);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const void *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float a, float b);
}

static __inline__ void SetHeight(VEC3 *out, const VEC4 *v, float height)
{
    out->x = v->x;
    out->z = v->z;
    out->y = height;
}

/* Smooth way from the height of the ground to the height of the charge. */
static __inline__ float GetHeight(float t)
{
    if (t <= 0.0001f)
        return 5.0f;
    if (t >= 0.999f)
        return 2.0f;
    return (-2.0f * (t * t) * t + 3.0f * (t * t)) * (2.0f - 5.0f) + 5.0f;
}

static __inline__ void ScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (square < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return;
    }
    inv = 1.0f / sqrtf(square);
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void GridLink_SetFlag(GridLink *link, unsigned int flag)
{
    link->flags |= flag;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC2 *b)
{
    return (a->x - b->x) * (a->x - b->x) + (a->z - b->y) * (a->z - b->y);
}

static __inline__ AttackSlot *GetSlot(const Navigate *navigate, unsigned int slot)
{
    return &navigate->controller->slots[slot];
}

/* Factor that turns a random integer into a radius between the two. */
static __inline__ float RandomScale(float min, float max)
{
    return (max - min) * 4.65661287e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    return rand() * 4.65661287e-10f * (max - min) + min;
}

extern "C" void Update__8CPChargef(State *self, float dt)
{
    ChargeData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    PirateVars *vars = moby->vars;
    unsigned int i;

    if (data->phase == 0) {
        data->time += 1.0f / 25.0f;
        if (data->time > 1.0f)
            data->time = 1.0f;
        moby->pos.y = GetHeight(data->time);
        if (data->time >= 1.0f) {
            GetSlot(navigate, vars->slot)->flags |= 4;
            moby->flags |= 0x20;
            data->phase = 1;
        }
    } else if (data->phase == 1) {
        VEC3 point;

        SetHeight(&point, &moby->pos, 5.0f);
        DirtTrail_UpdateEmitter__FP15DirtTrailTroupePfPC4VEC3f(&D_L27_003423B8, &data->trail, &point, D_L27_00242628.speed);
        if (data->tracking) {
            const MATRIX4 *matrix;
            VEC3 target;
            VEC3 dir;

            if (GCP_IsDashing__FP6PLAYER(g_pActivePlayer))
                data->tracking = 0;
            matrix = ENEMYTARGET_GetTargetMatrix__FUi(vars->target);
            NormalizeOr(&dir, &g_pActivePlayer->velocity, (const VEC3 *)&matrix->forward);
            target.x = matrix->pos.x + dir.x * 4.0f;
            target.z = matrix->pos.z + dir.z * 4.0f;
            target.y = moby->pos.y;
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target, 1);
        }
        Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L27_00242628, 4, G_yClampDist);
        GridLink_SetFlag(&vars->link, 8);

        VEC2 destination;
        Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(navigate, &destination, &moby->pos);
        if (DistanceSquared(&moby->pos, &destination) <= 0.1f * 0.1f) {
            if (SOUND_IsHandleValid__FUi(data->sound))
                SOUND_StopPositionalSound__FUib(data->sound, 0);
            GetSlot(navigate, vars->slot)->flags &= ~4;
            moby->pos.y = 5.0f;
            MOBY_SnapMobyAnim__FP4MobyUif(moby, 9, 0.0f);
            moby->anim->speed = 1.5f;
            moby->flags &= ~0x20;
            data->time = 0.0f;
            data->phase = 2;
            MOBY_Moved__FP4Moby(moby);
        }
    } else if (data->phase == 2) {
        /* GetDesiredState looks at the animation. */
    }
    for (i = 0; i < 2; i++) {
        GENPAR_SphereVolume volume;

        SetHeight(&volume.center, &moby->pos, 5.0f);
        volume.radius = 0.0f;
        volume.maxRadius = 0.2f;
        volume.radiusStep = RandomScale(volume.radius, volume.maxRadius);
        VEC3 velocity = {RandomRange(0.0f, 1e-5f), 1.0f, RandomRange(0.0f, 1e-5f)};
        ScaleBy(&velocity, 0.05f);
        GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L27_0020B4B4, D_L27_0020B518,
            &volume, &velocity, 1, 0.0f, 0.0f);
    }
}
