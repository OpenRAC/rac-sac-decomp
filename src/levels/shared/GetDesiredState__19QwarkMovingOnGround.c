/* GetDesiredState__19QwarkMovingOnGround -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state wanted next: the default choice, except that idling while Qwark still
 * has a target speed keeps him moving, and moving without one makes him idle.
 */

struct State;

typedef struct QWARK {
    char pad_000[0x138];
    float speedTarget;                      /* 0x138 */
    char pad_13C[0x990];
    char idleState[0xC];                    /* 0xACC */
} QWARK;

typedef struct QwarkStates {
    char pad_00[0x10];
    QWARK *player;                          /* 0x10 */
} QwarkStates;

typedef struct QwarkMovingOnGround {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkMovingOnGround;

extern struct State *GetDesiredStateDefault__12StateMachine(QwarkStates *self);

struct State *GetDesiredState__19QwarkMovingOnGround(QwarkMovingOnGround *self)
{
    QwarkStates *states = self->states;
    QWARK *player = states->player;
    struct State *state = GetDesiredStateDefault__12StateMachine(states);

    if (state != (struct State *)player->idleState && state != (struct State *)self) {
        return state;
    }
    if (player->speedTarget != 0.0f) {
        return (struct State *)self;
    }
    return (struct State *)player->idleState;
}
