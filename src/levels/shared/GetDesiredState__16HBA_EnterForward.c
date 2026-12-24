/* GetDesiredState__16HBA_EnterForward -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps walking until the henchbot is close to its navigation target, then
 * hands over to the state machine's default choice.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x14];
    struct Navigate *navigate;          /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    struct StateOwner *owner;           /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;              /* 0x04 */
} State;

extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(struct Navigate *navigate, VEC2 *target, const VEC4 *pos);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

static __inline__ float DistanceSquared(const VEC4 *pos, const VEC2 *target)
{
    float dx = pos->x - target->x;
    float dz = pos->z - target->y;

    return dx * dx + dz * dz;
}

State *GetDesiredState__16HBA_EnterForward(State *self)
{
    Moby *moby = self->machine->moby;
    VEC2 target;

    Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(moby->navigate, &target, &moby->pos);
    if (DistanceSquared(&moby->pos, &target) <= 0.1f) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
