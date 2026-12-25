/* End__16KnuckleComboHold -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player's body back to its default control if the knuckle punch still
 * has it.
 */

typedef struct State State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    int unk_0C;                     /* 0x0C */
    struct PLAYER *player;          /* 0x10 */
} StateMachine;

struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
};

typedef struct KnuckleComboHold {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int phase;                      /* 0x0C */
} KnuckleComboHold;

typedef struct PLAYER {
    char pad_000[0xAB4];
    StateMachine bodyStates;        /* 0xAB4 */
    char pad_AC8[0xC4];
    State bodyDefault;              /* 0xB8C */
    char pad_B98[0x12C];
    State knucklePunchBody;         /* 0xCC4 */
} PLAYER;

extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);

static __inline__ void StopBodyControl(PLAYER *player)
{
    StateMachine *states = &player->bodyStates;

    if (states->current == &player->knucklePunchBody)
        SetActiveState__12StateMachineP5State(states, &player->bodyDefault);
}

void End__16KnuckleComboHold(KnuckleComboHold *self)
{
    StopBodyControl(self->machine->player);
}
