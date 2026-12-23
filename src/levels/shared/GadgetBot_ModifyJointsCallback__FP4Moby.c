/* GadgetBot_ModifyJointsCallback__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the state machine of a gadget bot adjust its joints. The player's bot and
 * the others keep their state machines at different places.
 */

typedef struct StateMachine {
    void *first;                    /* 0x00 */
} StateMachine;

typedef struct PlayerBot {
    char pad_00[0x38];
    StateMachine machine;           /* 0x38 */
} PlayerBot;

typedef struct HelperBot {
    char pad_00[0x24];
    StateMachine machine;           /* 0x24 */
} HelperBot;

typedef struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
} Moby;

extern Moby *D_L04_00289A14;
extern void ModifyJointsCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);

void GadgetBot_ModifyJointsCallback__FP4Moby(Moby *self)
{
    void *state = self->state;

    if (self == D_L04_00289A14)
        ModifyJointsCallback__12StateMachineP4Moby(&((PlayerBot *)state)->machine, self);
    else
        ModifyJointsCallback__12StateMachineP4Moby(&((HelperBot *)state)->machine, self);
}
