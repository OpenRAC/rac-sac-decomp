/* GadgetBot_PlaceBotsAroundPlayer__Fb -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the gadget bots on a circle around the one that the player controls: takes each one off
 * the navigation areas and off the levers, moves it one step further round the circle and sets
 * the living ones back to their first states. Dead bots are moved only when asked to.
 *
 * In front of the step the function asks whether the direction is zero and never uses the
 * answer. The test is gone from the retail; its trace is the second register that holds the
 * address of the player's bot for the rest of the loop.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct GadgetBotHoldLever {
    char pad_00[4];
} GadgetBotHoldLever;

typedef struct GBP_BiteLever {
    char pad_00[4];
} GBP_BiteLever;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;                     /* 0x0C */
    char pad_10[0x2C];
    unsigned int mobyCount;                 /* 0x3C */
} MobyType;

typedef struct GadgetBotState {
    char pad_000[0x24];
    StateMachine botMachine;                /* 0x024 */
    StateMachine playerMachine;             /* 0x038 */
    char pad_04C[0x20];
    State follow;                           /* 0x06C */
    char pad_070[0x60];
    GadgetBotHoldLever holdLever;           /* 0x0D0 */
    char pad_0D4[0x48];
    State onGround;                         /* 0x11C */
    char pad_120[0x84];
    GBP_BiteLever biteLever;                /* 0x1A4 */
    char pad_1A8[0x5C];
    int unk_204;
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    GadgetBotState *state;                  /* 0x58 */
    char pad_5C[8];
    unsigned char flags;                    /* 0x64 */
    char pad_65[0x1B];
} Moby;

/* The bot that the player controls. */
typedef struct PlayerBot {
    Moby *moby;                             /* 0x00 */
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern unsigned char D_L04_00289A1D;

extern float cosf(float x);
extern float sqrtf(float x);
extern int GadgetBot_IsDead__FP4Moby(Moby *moby);
extern void GBNavArea_RemoveBot__FP4Moby(Moby *moby);
extern void ReleaseLeverIfPossible__13GBP_BiteLever(GBP_BiteLever *self);
extern void ReleaseLeverIfPossible__18GadgetBotHoldLever(GadgetBotHoldLever *self);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = Sqrt(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

/* Turns a direction by an angle given by its sine and cosine. */
static __inline__ void Rotate(float *x, float *y, const float *s, const float *c)
{
    float turnedX = *x * *c - *y * *s;
    float turnedY = *y * *c + *x * *s;

    *x = turnedX;
    *y = turnedY;
}

void GadgetBot_PlaceBotsAroundPlayer__Fb(int withDead)
{
    float s;
    float c;
    float x;
    float y;
    VEC2 offset;
    Moby *bot;
    Moby *end;

    SinCos(6.2831855f / D_L04_00289A14.moby->type->mobyCount, &s, &c);
    x = 1.0f;
    y = 0.0f;
    bot = D_L04_00289A14.moby->type->mobys;
    end = bot + D_L04_00289A14.moby->type->mobyCount;
    for (; bot != end; bot++) {
        GadgetBotState *state;
        const VEC4 *center;
        int noDirection;

        if (!(bot->flags & 1))
            continue;
        if (bot == D_L04_00289A14.moby)
            continue;
        if (!withDead && GadgetBot_IsDead__FP4Moby(bot))
            continue;
        state = bot->state;
        if (D_L04_00289A1D)
            GBNavArea_RemoveBot__FP4Moby(bot);
        ReleaseLeverIfPossible__13GBP_BiteLever(&state->biteLever);
        ReleaseLeverIfPossible__18GadgetBotHoldLever(&state->holdLever);
        noDirection = x == 0.0f && y == 0.0f;
        Rotate(&x, &y, &s, &c);
        offset.x = x;
        offset.y = y;
        center = &D_L04_00289A14.moby->pos;
        bot->pos.x = center->x + offset.x * 0.275f;
        bot->pos.z = center->z + offset.y * 0.275f;
        bot->pos.y = D_L04_00289A14.moby->pos.y;
        MOBY_Moved__FP4Moby(bot);
        if (!GadgetBot_IsDead__FP4Moby(bot)) {
            SetActiveState__12StateMachineP5State(&state->playerMachine, &state->onGround);
            SetActiveState__12StateMachineP5State(&state->botMachine, &state->follow);
        }
        state->unk_204 = 0;
    }
}
