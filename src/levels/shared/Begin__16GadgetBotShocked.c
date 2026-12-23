/* Begin__16GadgetBotShocked -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the shocked animation, stops the bot and lets the shock effect spawn.
 */

typedef struct GadgetBotState {
    char pad_00[0x224];
    float field_224;                        /* 0x224 */
    float field_228;                        /* 0x228 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;                  /* 0x58 */
} Moby;

typedef struct ShockedData {
    unsigned char spawned;                  /* 0x00 */
} ShockedData;

typedef struct StateMachine {
    char pad_00[0xC];
    ShockedData *data;                      /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct GadgetBotShocked {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} GadgetBotShocked;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__16GadgetBotShocked(GadgetBotShocked *self)
{
    Moby *moby = self->machine->moby;
    ShockedData *data = self->machine->data;
    GadgetBotState *state = moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 27, 0.125f, 0, 1, 0.0f);
    state->field_228 = 0.0f;
    state->field_224 = 0.0f;
    data->spawned = 0;
}
