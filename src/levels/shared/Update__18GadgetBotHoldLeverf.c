/* Update__18GadgetBotHoldLeverf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes from the pulling animation to the idle one when the held lever is a toggle
 * lever.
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
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int GadgetBotLever_DearLeverAreYouAToggleLeverQuestionMark__FP4Moby(Moby *lever);

void Update__18GadgetBotHoldLeverf(GadgetBotHoldLever *self, float dt)
{
    HoldLeverData *data = self->machine->data;

    if (data->lever != 0) {
        if (MOBY_GetMobyAnim__FPC4Moby(self->machine->moby) == 0x16) {
            if (GadgetBotLever_DearLeverAreYouAToggleLeverQuestionMark__FP4Moby(data->lever))
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 0x18, 0.125f, 0, 1, 0.0f);
        }
    }
}
