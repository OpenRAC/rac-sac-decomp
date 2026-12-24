/* CLANK_IsChangingIntoDisguise__FP6PLAYER -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Clank is putting on a disguise: the disguise state is in its
 * first step, or the state that follows it at 0xCE8 is active.
 */

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl; /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;   /* 0x00 */
    State *current; /* 0x04 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0xAB4];
    StateMachine states; /* 0xAB4 */
    char pad_ABC[0x220];
    State disguise;  /* 0xCDC */
    State state_CE8; /* 0xCE8 */
} PLAYER;

extern int GetDisguiseSubstate__8Disguise(State *self);

static __inline__ State *GetActiveState(StateMachine *machine)
{
    return machine->current;
}

int CLANK_IsChangingIntoDisguise__FP6PLAYER(PLAYER *player)
{
    StateMachine *states = &player->states;
    int changing = 0;

    if ((GetActiveState(states) == &player->disguise
            && GetDisguiseSubstate__8Disguise(GetActiveState(states)) == 0)
        || GetActiveState(states) == &player->state_CE8) {
        changing = 1;
    }
    return changing;
}
