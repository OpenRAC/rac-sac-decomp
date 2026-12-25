/* CanActivate__16GadgetBotInStack -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * A living bot other than the player's can join the stack from four of its states when
 * it stands within 3 units of the player, at nearly the same height.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    struct InStackData *data;       /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct GadgetBotState {
    char pad_000[0x4C];
    State wait;                     /* 0x4C */
    char pad_054[0x18];
    State follow;                   /* 0x6C */
    char pad_074[0x1C];
    State getOnStack;               /* 0x90 */
    char pad_098[4];
    State field_9C;                 /* 0x9C */
} GadgetBotState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GadgetBotState *state;          /* 0x58 */
} Moby;

extern Moby *D_L04_00289A14;            /* the bot under the player's control */

extern int GadgetBot_IsDead__FP4Moby(Moby *moby);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return dx * dx + dz * dz;
}

int CanActivate__16GadgetBotInStack(State *self)
{
    Moby *moby = self->machine->moby;
    GadgetBotState *state = moby->state;
    State *active;

    if (moby == D_L04_00289A14 || GadgetBot_IsDead__FP4Moby(moby))
        return 0;
    if (__builtin_fabsf(self->machine->moby->pos.y - D_L04_00289A14->pos.y) > 0.55f * 1.5f)
        return 0;
    active = self->machine->active;
    if (active != &state->field_9C && active != &state->getOnStack && active != &state->wait
        && active != &state->follow)
        return 0;
    if (DistanceSquaredXZ(&self->machine->moby->pos, &D_L04_00289A14->pos) > 9.0f)
        return 0;
    return 1;
}
