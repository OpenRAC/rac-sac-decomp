/* Update__20OperaButterflyWanderf -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies to the target point and keeps three units away from a player whose second
 * state flag is set. A new point is chosen when the butterfly has arrived, cannot
 * go on or has hardly moved since the last frame.
 * The result of asking for the target point is not used.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct AnimSet {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimSet;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    AnimSet *anim;                  /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct WanderData {
    VEC2 lastPos;                   /* 0x00 */
} WanderData;

typedef struct StateMachine {
    char pad_00[0xC];
    WanderData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct OperaButterflyWander;

typedef struct StateMethod {
    short offset;
    short pad_02;
    void (*call)(void *self);
} StateMethod;

typedef struct StateTable {
    char pad_00[0x20];
    StateMethod begin;              /* 0x20 */
} StateTable;

typedef struct OperaButterflyWander {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const StateTable *vtable;       /* 0x08 */
} OperaButterflyWander;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x228];
    unsigned int flags;             /* 0x264 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const NavigateParams D_L18_0024C940;
extern float D_L18_0034AF8C;
extern float sqrtf(float x);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *navigate, VEC2 *target, const VEC3 *position);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ float LengthSq(float x, float z)
{
    return x * x + z * z;
}

static __inline__ void SetFlat(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ float DistanceSq(const VEC2 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float DistanceMovedSq(const VEC3 *pos, const VEC2 *last)
{
    float dx = pos->x - last->x;
    float dz = pos->z - last->z;

    return dx * dx + dz * dz;
}

/* How close the butterfly may come to the player. */
#define KEEP_AWAY_RADIUS 3.0f

/* Pushes a position out of the circle around the centre. */
static __inline__ void KeepAway(const VEC3 *center, VEC3 *pos)
{
    VEC2 delta;
    float lengthSq;

    delta.x = pos->x - center->x;
    delta.z = pos->z - center->z;
    lengthSq = LengthSq(delta.x, delta.z);
    if (lengthSq <= KEEP_AWAY_RADIUS * KEEP_AWAY_RADIUS) {
        float length = sqrtf(lengthSq);
        float scale = KEEP_AWAY_RADIUS / length;

        pos->x = center->x + delta.x * scale;
        pos->z = center->z + delta.z * scale;
    }
}

void Update__20OperaButterflyWanderf(OperaButterflyWander *self, float dt)
{
    Moby *moby = self->machine->moby;
    WanderData *data = self->machine->data;
    Navigate *navigate = moby->navigate;
    int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L18_0024C940, 0x44, 0.0f);
    PLAYER *player = g_pActivePlayer;

    if (player->flags & 2) {
        KeepAway(&player->pos, &moby->pos);
    }
    {
        VEC2 target;

        Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(navigate, &target, &moby->pos);
        if (!moving || DistanceSq(&target, &moby->pos) <= 1.0f
            || DistanceMovedSq(&moby->pos, &data->lastPos) <= D_L18_0034AF8C) {
            self->vtable->begin.call((char *)self + self->vtable->begin.offset);
        }
    }
    SetFlat(&data->lastPos, &moby->pos);
    MOBY_Moved__FP4Moby(moby);
}
