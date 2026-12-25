/* Begin__11ClankLaunch -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the launch: plays its animation, takes the arm state machine out of three of
 * its states, clears the lift and copies the rotation spring to the motion spring.
 */

typedef struct Moby Moby;
typedef struct SPRING_V4 { float data[15]; } SPRING_V4;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct ArmStateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} ArmStateMachine;

typedef struct CLANK {
    char pad_0000[0xBC];
    SPRING_V4 motion;               /* 0x00BC */
    SPRING_V4 rotation;             /* 0x00F8 */
    char pad_0134[0x12C];
    Moby *moby;                     /* 0x0260 */
    char pad_0264[0x158];
    int anim;                       /* 0x03BC */
    char pad_03C0[0x980];
    ArmStateMachine armStates;      /* 0x0D40 */
    char pad_0D48[0x144];
    State state_E8C;                /* 0x0E8C */
    char pad_0E94[8];
    State state_E9C;                /* 0x0E9C */
    char pad_0EA4[0x1C];
    State state_EC0;                /* 0x0EC0 */
    char pad_0EC8[0x1C];
    State state_EE4;                /* 0x0EE4 */
    char pad_0EEC[0x2D0];
    float lift;                     /* 0x11BC */
    char pad_11C0[0x31];
    unsigned char requestedMove;    /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *clank;                   /* 0x10 */
} StateMachine;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void SetActiveState__12StateMachineP5State(ArmStateMachine *machine, State *state);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);

void Begin__11ClankLaunch(State *self)
{
    CLANK *clank = self->machine->clank;

    clank->anim = 3;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(clank->moby, 3, 0.15f, 0, 1, 0.0f);
    if (clank->armStates.current == &clank->state_E9C || clank->armStates.current == &clank->state_EC0 ||
        clank->armStates.current == &clank->state_EE4)
        SetActiveState__12StateMachineP5State(&clank->armStates, &clank->state_E8C);
    clank->lift = 0.0f;
    GU_CopySpring_V4__FP9SPRING_V4T0b(&clank->motion, &clank->rotation, 0);
    clank->requestedMove = 0;
}
