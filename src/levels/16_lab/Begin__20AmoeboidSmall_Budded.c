/* Begin__20AmoeboidSmall_Budded -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the budding animation and prepares the small amoeboid's timer.
 */

typedef struct AmoeboidState {
    char pad_00[0x5C];
    int timer; /* 0x5C */
} AmoeboidState;

typedef struct AmoeboidParams {
    char pad_00[0x31];
    unsigned char mode_31; /* 0x31 */
} AmoeboidParams;

typedef struct Moby {
    char pad_00[0x54];
    AmoeboidParams *params; /* 0x54 */
    AmoeboidState *state;   /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_Budded {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} AmoeboidSmall_Budded;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__20AmoeboidSmall_Budded(AmoeboidSmall_Budded *self)
{
    Moby *moby = self->machine->moby;
    AmoeboidParams *params = moby->params;
    AmoeboidState *state = moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
    state->timer = 10;
    params->mode_31 = 3;
}
