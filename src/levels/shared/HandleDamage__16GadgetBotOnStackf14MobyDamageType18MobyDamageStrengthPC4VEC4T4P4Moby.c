/* HandleDamage__16GadgetBotOnStackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage from the bot's health and breaks the stack apart.
 */

typedef struct VEC4 VEC4;
typedef struct GadgetBotOnStack GadgetBotOnStack;

typedef struct GadgetBotControlStack {
    int unk_00;                     /* 0x00 */
} GadgetBotControlStack;

typedef struct GadgetBotState {
    char pad_000[0x3C];
    GadgetBotControlStack *control; /* 0x03C */
    char pad_040[0x80];
    int unk_C0;                     /* 0x0C0 */
    char pad_0C4[0x90];
    GadgetBotControlStack controlStack; /* 0x154 */
    char pad_158[0xB8];
    float health;                   /* 0x210 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

typedef struct GadgetBotContext {
    int unk_00;                     /* 0x00 */
    GadgetBotOnStack *current;      /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

struct GadgetBotOnStack {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
};

/* The bot the player controls. */
typedef struct ActiveBot {
    Moby *moby;                     /* 0x00 */
} ActiveBot;

extern ActiveBot D_L04_00289A14;

extern void RequestStackBreak__21GadgetBotControlStack(GadgetBotControlStack *self);
extern void GadgetBot_ResetStackData__Fv(void);

int HandleDamage__16GadgetBotOnStackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    GadgetBotOnStack *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    GadgetBotState *state = self->context->moby->state;

    if (self->context->current == self) {
        GadgetBotState *leader;

        state->health -= amount;
        leader = D_L04_00289A14.moby->state;
        if (leader->control == &leader->controlStack) {
            RequestStackBreak__21GadgetBotControlStack(leader->control);
        } else {
            state->unk_C0 = 0;
            GadgetBot_ResetStackData__Fv();
        }
        return 2;
    }
    return -1;
}
