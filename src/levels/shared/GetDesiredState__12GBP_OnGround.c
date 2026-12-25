/* GetDesiredState__12GBP_OnGround -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the next state of the player's bot on the ground: falling without
 * ground below, a lever, helm or attack on one button, climbing on a stack on
 * the other. When no stack can be climbed, that button may release the stack.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;
typedef struct StateMachine StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    const void *vtbl;           /* 0x08 */
} State;

struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
};

typedef struct GadgetBot {
    char pad_000[0x24];
    StateMachine machine;       /* 0x024 */
    char pad_038[0x34];
    State state_6C;             /* 0x06C */
    char pad_078[0xB0];
    State attack;               /* 0x128 */
    char pad_134[8];
    State state_13C;            /* 0x13C */
    State getOnStack;           /* 0x148 */
    char pad_154[0x50];
    State biteLever;            /* 0x1A4 */
    char pad_1B0[0x18];
    State getHelm;              /* 0x1C8 */
} GadgetBot;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float pad_0C;
    VEC3 up;                    /* 0x10 */
    float pad_1C;
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    GadgetBot *bot;             /* 0x58 */
};

typedef struct PlayerControl {
    char pad_00[0x64];
    int onFloor;                /* 0x64 */
    float field_68;             /* 0x68 */
} PlayerControl;

typedef struct BotStack {
    Moby *bots[3];              /* 0x00 */
    char pad_0C[0x14];
    unsigned char count;        /* 0x20 */
} BotStack;

typedef struct CircleConfig CircleConfig;

extern PlayerControl D_L04_003D2638;
extern BotStack D_L04_003D26B0;
extern int D_L04_00289A24;
extern const CircleConfig D_L04_002CCD48;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int HUD_PromptIsShowing__Fv(void);
extern int CanActivate__13GBP_BiteLever(State *self);
extern int CanActivate__16GadgetBotGetHelm(State *self);
extern int CanActivate__15GadgetBotAttack(State *self);
extern int CanActivate__19GadgetBotGetOnStack(State *self);
extern void Circle_Emit__FPC4VEC3N20PC12CircleConfigi(const VEC3 *pos, const VEC3 *right, const VEC3 *forward,
                                                       const CircleConfig *config, int id);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GadgetBot_ResetStackData__Fv(void);

State *GetDesiredState__12GBP_OnGround(State *self)
{
    Moby *moby = self->machine->moby;
    GadgetBot *bot = moby->bot;
    State *desired;

    D_L04_003D2638.field_68 = 0.25f;
    desired = GetDesiredStateDefault__12StateMachine(self->machine);
    if (D_L04_003D2638.onFloor == 0)
        return &bot->state_13C;

    if ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x20) && !HUD_PromptIsShowing__Fv()) {
        if (CanActivate__13GBP_BiteLever(&bot->biteLever))
            return &bot->biteLever;
        if (CanActivate__16GadgetBotGetHelm(&bot->getHelm))
            return &bot->getHelm;
        if (CanActivate__15GadgetBotAttack(&bot->attack))
            return &bot->attack;
    }
    if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x40) {
        if (CanActivate__19GadgetBotGetOnStack(&bot->getOnStack)) {
            Circle_Emit__FPC4VEC3N20PC12CircleConfigi(&moby->pos, &moby->right, &moby->forward,
                                                      &D_L04_002CCD48, D_L04_00289A24);
            return &bot->getOnStack;
        }
        if (D_L04_003D26B0.count) {
            GadgetBot *other = D_L04_003D26B0.bots[1]->bot;

            SetActiveState__12StateMachineP5State(&other->machine, &other->state_6C);
            GadgetBot_ResetStackData__Fv();
        }
    }
    return desired;
}
