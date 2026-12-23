/* Begin__11Drone_Intro -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the intro state: clears a flag of the drone and blends the drone
 * into its intro animation.
 */

typedef struct DroneVars {
    char pad_00[0xF4];
    unsigned char unk_F4;           /* 0xF4 */
} DroneVars;

typedef struct Moby {
    char pad_00[0x58];
    DroneVars *vars;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);

void Begin__11Drone_Intro(State *self)
{
    Moby *moby = self->machine->moby;

    moby->vars->unk_F4 = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
}
