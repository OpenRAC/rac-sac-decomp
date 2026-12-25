/* OnCommandGiven__18GadgetBotHoldLeverUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets go of the held lever when the bot is given command 0.
 */

typedef struct Moby Moby;

/* What the state keeps while it is active. */
typedef struct HoldLeverData {
    Moby *lever;                    /* 0x00 */
} HoldLeverData;

typedef struct StateMachine {
    char pad_00[0xC];
    HoldLeverData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotHoldLever {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotHoldLever;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void GadgetBotLever_Release__FP4MobyT0(Moby *lever, Moby *moby);

void OnCommandGiven__18GadgetBotHoldLeverUi(GadgetBotHoldLever *self, unsigned int command)
{
    HoldLeverData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    if (data->lever != 0) {
        if (command == 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x18, 0.125f, 0, 1, 0.0f);
            GadgetBotLever_Release__FP4MobyT0(data->lever, self->machine->moby);
            data->lever = 0;
        }
    }
}
