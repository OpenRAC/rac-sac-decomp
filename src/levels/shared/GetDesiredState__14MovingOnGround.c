/* GetDesiredState__14MovingOnGround -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state that follows moving on the ground: the default choice, except that
 * one of its states is only entered once no movement speed is asked for.
 */

typedef struct State {
    int field_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct CLANK {
    char pad_000[0x138];
    float targetSpeed;              /* 0x138 */
    char pad_13C[0xA50];
    State state_B8C;                /* 0xB8C */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *clank;                   /* 0x10 */
} StateMachine;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *machine);

State *GetDesiredState__14MovingOnGround(State *self)
{
    CLANK *clank = self->machine->clank;
    State *state = GetDesiredStateDefault__12StateMachine(self->machine);

    if (state == &clank->state_B8C) {
        if (clank->targetSpeed == 0.0f)
            return state;
        return self;
    }
    return state;
}
