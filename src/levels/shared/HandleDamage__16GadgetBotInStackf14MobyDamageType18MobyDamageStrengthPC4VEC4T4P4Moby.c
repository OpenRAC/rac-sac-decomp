/* HandleDamage__16GadgetBotInStackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage to the lowest bot of the stack breaks the stack and takes hit points: returns 2
 * when the bot survives it, -1 when it does not, and 0 for the other bots of the stack.
 * Also returns -1 when this state is not the active one.
 */

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct GadgetBotState {
    char pad_000[0x38];
    StateMachine machine;           /* 0x38 */
    char pad_04C[0x74];
    int field_C0;                   /* 0xC0 */
    char pad_0C4[0x90];
    State controlStack;             /* 0x154 */
    char pad_15C[0xB4];
    float hp;                       /* 0x210 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct BotStack {
    struct Moby *bots[3];           /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char playerOnStack;    /* 0x21 */
} BotStack;

struct VEC4;

extern BotStack D_L04_003D26B0;
extern Moby *D_L04_00289A14;            /* the bot under the player's control */

extern void RequestStackBreak__21GadgetBotControlStack(State *self);
extern void GadgetBot_ResetStackData__Fv(void);

int HandleDamage__16GadgetBotInStackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    State *self, float damage, int type, int strength, const struct VEC4 *pos,
    const struct VEC4 *dir, Moby *source)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    GadgetBotState *state = moby->state;

    if (machine->active == self) {
        GadgetBotState *player;
        float hp;

        if (D_L04_003D26B0.bots[0] != moby)
            return 0;
        player = D_L04_00289A14->state;
        if (player->machine.active == &player->controlStack) {
            RequestStackBreak__21GadgetBotControlStack(player->machine.active);
        } else {
            state->field_C0 = 0;
            GadgetBot_ResetStackData__Fv();
        }
        hp = state->hp - damage;
        if (hp <= 0.0f)
            return -1;
        state->hp = hp;
        return 2;
    }
    return -1;
}
