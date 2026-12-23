/* Begin__21GadgetBotControlStack -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the moby into the animation of this state and clears the first
 * word of the transient data.
 */

typedef struct Moby Moby;

typedef struct StateData {
    int unk_00;                     /* 0x00 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotControlStack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotControlStack;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__21GadgetBotControlStack(GadgetBotControlStack *self)
{
    StateMachine *machine = self->machine;
    StateData *data = machine->data;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(machine->moby, 20, 0.125f, 0, 1, 0.0f);
    data->unk_00 = 0;
}
