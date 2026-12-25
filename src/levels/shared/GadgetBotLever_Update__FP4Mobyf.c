/* GadgetBotLever_Update__FP4Mobyf -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the lever: a finished pull marks it as pulled, a pulled toggle lever is
 * released at once, and a finished release makes it idle again.
 * The release gets the lever itself as the claimer, a parameter it does not use.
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
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void GadgetBotLever_Release__FP4MobyT0(Moby *self, Moby *claimer);

void GadgetBotLever_Update__FP4Mobyf(Moby *self, float dt)
{
    LeverParams *params = self->params;
    LeverState *state = self->state;

    if (self->mode == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            state->pulled = 1;
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        if (params->toggle)
            GadgetBotLever_Release__FP4MobyT0(self, self);
    } else if (self->mode == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
            self->mode = 0;
        }
    }
}
