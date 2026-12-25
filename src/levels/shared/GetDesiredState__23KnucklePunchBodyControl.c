/* GetDesiredState__23KnucklePunchBodyControl -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps this state while the player is in one of the three knuckle punch
 * states; otherwise the state machine makes its default choice.
 */

typedef struct State {
    char pad_00[0x24];
} State;

typedef struct Player {
    char pad_000[0xD44];
    State *punchState; /* 0xD44 */
    char pad_D48[0x154];
    State punches[3]; /* 0xE9C */
} Player;

typedef struct StateMachine {
    char pad_00[0x10];
    Player *player; /* 0x10 */
} StateMachine;

typedef struct KnucklePunchBodyControl {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} KnucklePunchBodyControl;

extern void *GetDesiredStateDefault__12StateMachine(StateMachine *self);

void *GetDesiredState__23KnucklePunchBodyControl(KnucklePunchBodyControl *self)
{
    StateMachine *machine = self->machine;
    Player *player = machine->player;
    State *state = player->punchState;

    if (state == &player->punches[0] || state == &player->punches[1] || state == &player->punches[2]) {
        return self;
    }
    return GetDesiredStateDefault__12StateMachine(machine);
}
