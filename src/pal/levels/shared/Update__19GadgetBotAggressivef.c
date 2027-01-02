/* Update__19GadgetBotAggressivef -- 968 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the aggressive state of a gadget bot. It looks for the nearest enemy, walks up to it,
 * turns towards it and hands it to the attack state. It gives up after one and a half seconds
 * without a target or without getting any closer.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct AnimRecord {
    char pad_00[0xC];
    int hasTriangles;               /* 0x0C */
    int hasSpheres;                 /* 0x10 */
    int hasCapsules;                /* 0x14 */
    char pad_18[0x1C];
} AnimRecord;

typedef struct MobyModel {
    char pad_00[4];
    AnimRecord *records;            /* 0x04 */
    char pad_08[0x43];
    unsigned char kind;             /* 0x4B */
} MobyModel;

typedef struct Navigate {
    char pad_00[8];
    float turnAngle;                /* 0x08 */
    float turnSpeed;                /* 0x0C */
    char pad_10[0xC];
    float speed;                    /* 0x1C */
} Navigate;

typedef struct CollisionProxy {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} CollisionProxy;

typedef struct GadgetBotState {
    char pad_000[4];
    CollisionProxy proxy;           /* 0x004 */
    char pad_014[0x54];
    struct Moby *attackTarget;      /* 0x068 */
    char pad_06C[0x198];
    int aggressive;                 /* 0x204 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyModel *model;               /* 0x40 */
    unsigned char anim;             /* 0x44 */
    char pad_45[0xF];
    Navigate *navigate;             /* 0x54 */
    GadgetBotState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct AggressiveData {
    float timer;                    /* 0x00 */
    int mode;                       /* 0x04 */
    Moby *target;                   /* 0x08 */
    float floorSpeed;               /* 0x0C */
} AggressiveData;

typedef struct StateMachine {
    char pad_00[0xC];
    AggressiveData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotAggressive {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotAggressive;

typedef struct MobyCollResult {
    Moby *moby;                     /* 0x00 */
    float distance;                 /* 0x04 */
} MobyCollResult;

typedef struct SpringParams SpringParams;
typedef struct NavigateParams NavigateParams;
extern const float G_yClampDist;
extern const NavigateParams D_L04_002CCCB8;
extern const SpringParams D_L04_002CCCC4;

extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
    MobyCollResult *results, int max, const VEC3 *center, float radius, int flags, int a, int b, int c);

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *target, int b);

extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
    Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float clampDistance);

extern int GadgetBot_SmoothClampToFloor__FP4MobyPfT1(Moby *moby, float *speed, float *distance);
extern void GadgetBot_Moved__FP4Moby(Moby *moby);
extern void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *moby, float speed, float threshold);

extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
    void *matrix, float *angle, float *speed, const VEC3 *target, const SpringParams *params);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ unsigned int GetCollisionFlags(const Moby *moby)
{
    AnimRecord *record = &moby->model->records[moby->anim];
    unsigned int base = moby->flags & 0x1420;
    unsigned int solid = base | 1;
    unsigned int flags = base | 0x81;

    if (record->hasTriangles == 0)
        flags = solid;
    if (record->hasSpheres != 0)
        flags |= 0x100;
    if (record->hasCapsules != 0)
        flags |= 0x200;
    if (moby->model->kind == 1)
        flags |= 0x800;
    if ((moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

/* Takes the nearest enemy that can be attacked as the target. */
static __inline__ void FindTarget(AggressiveData *data, Moby *moby, CollisionProxy *proxy)
{
    MobyCollResult results[8];
    unsigned int count;
    unsigned int i;

    proxy->flags = 8;
    count = MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
        results, 8, &moby->pos, 6.0f, 0x29, 1, 2, 0);
    proxy->flags = GetCollisionFlags(moby) | 0x1010;
    for (i = 0; i < count; i++) {
        data->target = results[i].moby;
        if (!(data->target->flags & 8)) {
            if (DistanceSquared(&data->target->pos, &moby->pos) <= 1.0f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
                data->mode = 2;
            } else {
                data->mode = 1;
            }
            break;
        }
    }
}

void Update__19GadgetBotAggressivef(GadgetBotAggressive *self, float dt)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    AggressiveData *data = machine->data;
    GadgetBotState *state = moby->state;
    Navigate *navigate = moby->navigate;
    int mode = data->mode;

    if (mode == 0) {
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 1.5f) {
            state->aggressive = 0;
            return;
        }
        FindTarget(data, moby, &state->proxy);
    } else if (mode == 1) {
        VEC3 oldPos;

        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &data->target->pos, 0);
        if (FlatDistanceSquared(&data->target->pos, &moby->pos) <= 1.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
            data->mode = 2;
            return;
        }
        Copy(&oldPos, &moby->pos);
        Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L04_002CCCB8, 0, G_yClampDist);
        if (!GadgetBot_SmoothClampToFloor__FP4MobyPfT1(moby, &data->floorSpeed, 0)) {
            navigate->speed = 0.0f;
            Copy(&moby->pos, &oldPos);
            data->timer += 1.0f / 25.0f;
            if (data->timer >= 1.5f) {
                state->aggressive = 0;
                return;
            }
        }
        GadgetBot_Moved__FP4Moby(moby);
        GadgetBot_UpdateRunAnim__FP4Mobyff(moby, navigate->speed, 0.01f);
    } else if (mode == 2) {
        if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
                moby, &navigate->turnAngle, &navigate->turnSpeed, &data->target->pos, &D_L04_002CCCC4) >= 0.98f) {
            state->attackTarget = data->target;
            data->mode = 3;
        }
    }
    if (!data->target || (data->target->flags & 6))
        data->mode = 0;
}
