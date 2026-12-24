/* Spout_PushClank__FP4Moby -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes Clank away from the spout when he is near it and close to the axis of
 * its jet, and changes his state when he was walking.
 * The vector to the axis is scaled to unit length although nothing reads it afterwards.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct State {
    char pad_00[0xA4];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x38];
} StateMachine;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    StateMachine states;            /* 0xAB4 */
    State stateWalk;                /* 0xAF4 */
    State state_B98;                /* 0xB98 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;

extern float sqrtf(float x);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(PLAYER *player, VEC4 *move, float scale);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(Dot(v, v));
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int IsActive(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

/* The first three components of a VEC4. */
static __inline__ VEC3 *AsVec3(VEC4 *v)
{
    return (VEC3 *)v;
}

void Spout_PushClank__FP4Moby(Moby *self)
{
    Moby *clank = g_pActivePlayer.player->moby;
    VEC3 toClank;
    VEC3 onAxis;
    VEC3 toAxis;
    float distanceSq;
    float along;
    float length;

    Sub(&toClank, &clank->pos, &self->pos);
    distanceSq = Dot(&toClank, &toClank);
    along = Dot(&self->forward, &toClank) / Dot(&self->forward, &self->forward);
    Scale(&onAxis, &self->forward, along);
    Add(&onAxis, &onAxis, &self->pos);
    onAxis.y += 0.001f;
    Sub(&toAxis, &onAxis, &clank->pos);
    length = Length(&toAxis);
    Scale(&toAxis, &toAxis, 1.0f / length);
    if (distanceSq < 702.0f && length < 1.75f) {
        VEC4 move;
        PLAYER *player;

        Copy(AsVec3(&move), &toClank);
        move.w = 0.0f;
        PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(g_pActivePlayer.player, &move, 0.25f);
        player = g_pActivePlayer.player;
        if (IsActive(&player->states, &player->stateWalk)) {
            SetActiveState__12StateMachineP5State(&player->states, &player->state_B98);
        }
    }
}
