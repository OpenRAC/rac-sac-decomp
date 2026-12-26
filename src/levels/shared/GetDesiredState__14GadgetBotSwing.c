/* GetDesiredState__14GadgetBotSwing -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the swing for the default state when the end of the swing has played or the target has moved out
 * of reach.
 *
 * The two ways out have the same body. The compiler joined them; one condition with an "or" gives longer
 * code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct State State;

/* What the swing action keeps while it runs. */
typedef struct GadgetBotSwingData {
    char pad_00[0x68];
    int phase;                              /* 0x68 */
    Moby *target;                           /* 0x6C */
    char pad_70[0x20];
    float maxDistanceSquared;               /* 0x90 */
} GadgetBotSwingData;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
    State *previous;                        /* 0x08 */
    GadgetBotSwingData *data;               /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

struct State {
    State *next;                            /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkBlend);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

State *GetDesiredState__14GadgetBotSwing(State *self)
{
    GadgetBotSwingData *data = self->machine->data;

    if (data->phase == 4 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1))
        return GetDesiredStateDefault__12StateMachine(self->machine);
    if (FlatDistanceSquared(&data->target->pos, &self->machine->moby->pos) > data->maxDistanceSquared)
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
