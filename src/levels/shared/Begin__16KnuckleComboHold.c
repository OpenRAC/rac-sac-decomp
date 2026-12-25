/* Begin__16KnuckleComboHold -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts holding the knuckle combo: gives the player's body to the knuckle punch
 * control and snaps to the first animation.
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

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    StateMachine bodyStates;        /* 0xAB4 */
    char pad_AC8[0xC4];
    State bodyDefault;              /* 0xB8C */
    char pad_B98[0x12C];
    State knucklePunchBody;         /* 0xCC4 */
} PLAYER;

extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ void StartBodyControl(PLAYER *player)
{
    SetActiveState__12StateMachineP5State(&player->bodyStates, &player->knucklePunchBody);
}

void Begin__16KnuckleComboHold(KnuckleComboHold *self)
{
    self->phase = 0;
    StartBodyControl(self->machine->player);
    MOBY_SnapMobyAnim__FP4MobyUif(self->machine->player->moby, 0x83, 32.0f / 30.0f);
}
