/* HoloDisguise_Destroy__FP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the holo disguise: the player becomes visible again and leaves the
 * disguised state, and the mark above the gadget is destroyed.
 * The original tests the disguised state again inside its own test.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x6];
    void *object;                   /* 0x4C */
    char pad_50[0x8];
    struct DisguiseState *state;    /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct DisguiseState {
    int unk_00;
    Moby *mark;                     /* 0x04 */
} DisguiseState;

struct State {
    int unk_00;
};

struct StateMachine {
    struct State *first;            /* 0x00 */
    struct State *current;          /* 0x04 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x4];
    int flags;                      /* 0x268 */
    char pad_26C[0x848];
    struct StateMachine states;     /* 0xAB4 */
    char pad_ABC[0xD0];
    struct State idle;              /* 0xB8C */
    char pad_B90[0x158];
    struct State disguised;         /* 0xCE8 */
    char pad_CEC[0x4F4];
    int disguise;                   /* 0x11E0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void MobyGlow_Stop__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void HoloMonocleMark_Destroy__FP4Moby(Moby *moby);

static __inline__ struct State *GetActiveState(struct StateMachine *machine)
{
    return machine->current;
}

void HoloDisguise_Destroy__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    DisguiseState *state = self->state;

    player->flags &= ~2;
    if (player->moby->object != 0) {
        player->moby->flags &= ~0x20;
        SetVisible__6ApeObjbT1(player->moby->object, 1, 0);
    }
    MobyGlow_Stop__FP4Moby(self);
    if (GetActiveState(&player->states) == &player->disguised) {
        player->moby->flags &= ~0x40;
        if (GetActiveState(&player->states) == &player->disguised) {
            SetActiveState__12StateMachineP5State(&player->states, &player->idle);
        }
    }
    player->disguise = 0;
    HoloMonocleMark_Destroy__FP4Moby(state->mark);
    self->mode = 3;
    self->flags &= ~0x20;
}
