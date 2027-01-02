/* Begin__18GadgetBotCelebrate -- 76 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blends the bot into its celebration animation and sets the length of the
 * celebration.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotCelebrate {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    int unk_08;                     /* 0x08 */
    int timer;                      /* 0x0C */
} GadgetBotCelebrate;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__18GadgetBotCelebrate(GadgetBotCelebrate *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 0x22, 0.125f, 0, 1, 0.0f);
    self->timer = 87;
}
