/* GadgetBotLever_Pull__FP4MobyT0 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the pull of an idle lever for the moby that claimed it.
 */

typedef struct Moby Moby;

typedef struct LeverState {
    int pulled;                     /* 0x00 */
    char pad_04[0x18];
    Moby *claimer;                  /* 0x1C */
} LeverState;

typedef struct LeverParams {
    unsigned char toggle;           /* 0x00 */
} LeverParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LeverParams *params;            /* 0x54 */
    LeverState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
};

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

void GadgetBotLever_Pull__FP4MobyT0(Moby *self, Moby *claimer)
{
    LeverState *state = self->state;

    if (self->mode == 0) {
        if (state->claimer == claimer) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->mode = 1;
        }
    }
}
