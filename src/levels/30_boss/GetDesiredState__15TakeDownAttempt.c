/* GetDesiredState__15TakeDownAttempt -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses what follows the take-down attempt: when the animation is over, or the
 * button was hit and its time has come, the closing animation is started once and
 * then the success or the failure state is returned.
 */

typedef struct State {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
    char pad_08[4];
} State;                            /* 0x0C */

typedef struct KlunkState {
    char pad_00[0x2C];
    State fail;                     /* 0x2C */
    State success;                  /* 0x38 */
    char pad_44[0x38];
    int anim;                       /* 0x7C */
} KlunkState;

typedef struct Moby {
    char pad_00[0x58];
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct StealthTakeDownButtonData {
    char pad_00[0x60];
    unsigned char succeeded;        /* 0x60 */
} StealthTakeDownButtonData;

typedef struct StateMachine {
    char pad_00[0xC];
    StealthTakeDownButtonData *button; /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop,
                                               int restart, float start);

static __inline__ void StartAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
}

State *GetDesiredState__15TakeDownAttempt(State *self)
{
    Moby *moby = self->machine->moby;
    StealthTakeDownButtonData *button = self->machine->button;
    KlunkState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)
        || (button->succeeded && MOBY_GetMobyAnimTime__FPC4Moby(moby) > 1.35f)) {
        if (button->succeeded) {
            if (MOBY_GetMobyAnim__FPC4Moby(moby) == 5)
                return &state->success;
            StartAnim(moby, 5);
            return self;
        } else {
            if (MOBY_GetMobyAnim__FPC4Moby(moby) == 5)
                return &state->fail;
            StartAnim(moby, 5);
            return self;
        }
    }
    return self;
}
