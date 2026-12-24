/* GetDesiredState__8Inactive -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the choice of the next state to the state machine once the player
 * stands inside the trigger of the moby; otherwise keeps the current state.
 */

struct StateMachine;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct MobyParams {
    char pad_00[0x10];
    const struct Trigger *trigger;  /* 0x10 */
} MobyParams;

typedef struct Moby {
    char pad_00[0x54];
    MobyParams *params;             /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__8Inactive(State *self)
{
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(self->machine->moby->params->trigger, &g_pActivePlayer->pos))
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
