/* GetDesiredState__21GadgetBotControlStack -- 224 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * While the stack is in mode 2, one button makes the bottom bot attack and goes
 * to the state at offset 0x128; another one, or a request to break the stack,
 * takes the stack apart and goes to the state at offset 0x13C.
 */

typedef struct State State;

typedef struct GadgetBotContent {
    char pad_00[0x128];
    char state_128[0x14];           /* 0x128 */
    char state_13C[0x14];           /* 0x13C */
} GadgetBotContent;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotContent *content;      /* 0x58 */
} Moby;

typedef struct BotStack {
    Moby *bots[3];                  /* 0x00 */
    char pad_0C[0x14];
    unsigned char count;            /* 0x20 */
    unsigned char mode;             /* 0x21 */
} BotStack;

typedef struct PlayerMove {
    char pad_00[0x34];
    float unk_34;                   /* 0x34 */
} PlayerMove;

typedef struct StateData {
    int breakRequested;             /* 0x00 */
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

extern BotStack D_L04_003D26B0;
extern PlayerMove D_L04_003D2638;

extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void GadgetBot_ResetStackData__Fv(void);

State *GetDesiredState__21GadgetBotControlStack(GadgetBotControlStack *self)
{
    StateMachine *machine = self->machine;
    StateData *data = machine->data;
    GadgetBotContent *content = machine->moby->content;

    if (D_L04_003D26B0.mode == 2) {
        if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x20) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(D_L04_003D26B0.bots[0], 3, 0.125f, 0, 1, 0.0f);
            return (State *)content->state_128;
        }
        if (!(CONTROLLER_GetButtonsPressed__FUi(2) & 0x40) && !data->breakRequested)
            return (State *)self;
        D_L04_003D2638.unk_34 += 2.0f * (1.0f / 25.0f);
        GadgetBot_ResetStackData__Fv();
        return (State *)content->state_13C;
    }
    return (State *)self;
}
