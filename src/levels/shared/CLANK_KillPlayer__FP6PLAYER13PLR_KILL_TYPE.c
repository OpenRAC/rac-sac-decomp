/* CLANK_KillPlayer__FP6PLAYER13PLR_KILL_TYPE -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills Clank by entering the death state that suits the kill type, unless he
 * is already in one of the death states. The state at 0xBA8 is tested again after
 * the test that already covers it.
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

typedef enum PLR_KILL_TYPE {
    KILL_TYPE_0,
    KILL_TYPE_1
} PLR_KILL_TYPE;

typedef struct PLAYER {
    char pad_000[0xAB4];
    StateMachine states; /* 0xAB4 */
    char pad_ABC[0xEC];
    State state_BA8; /* 0xBA8 */
    char pad_BB4[0x88];
    State state_C3C; /* 0xC3C */
    State state_C48; /* 0xC48 */
    State state_C54; /* 0xC54 */
    char pad_C60[0xA0];
    State state_D00; /* 0xD00 */
} PLAYER;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int IsDying(PLAYER *player)
{
    State *state = player->states.current;
    int dying = 0;

    if (state == &player->state_C3C || state == &player->state_BA8 || state == &player->state_C48
        || state == &player->state_C54 || state == &player->state_D00) {
        dying = 1;
    }
    return dying;
}

static __inline__ int IsActive(StateMachine *machine, State *state)
{
    return machine->current == state;
}

void CLANK_KillPlayer__FP6PLAYER13PLR_KILL_TYPE(PLAYER *player, PLR_KILL_TYPE type)
{
    unsigned char dying = IsDying(player);

    if (!dying && !IsActive(&player->states, &player->state_BA8)) {
        switch (type) {
        case KILL_TYPE_1:
            SetActiveState__12StateMachineP5State(&player->states, &player->state_BA8);
            break;
        case KILL_TYPE_0:
            SetActiveState__12StateMachineP5State(&player->states, &player->state_C3C);
            break;
        }
    }
}
