/* Begin__12PirateWander -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts walking towards a random point of the area the pirate guards.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct PirateState {
    char pad_00[0x24];
    struct Navigate *navigate;              /* 0x24 */
    char pad_28[4];
    struct Trigger *area;                   /* 0x2C */
} PirateState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    PirateState *state;                     /* 0x58 */
} Moby;

typedef struct WanderData {
    int moving;                             /* 0x00 */
    int waiting;                            /* 0x04 */
    float wait;                             /* 0x08 */
} WanderData;

typedef struct StateMachine {
    char pad_00[0x0C];
    WanderData *data;                       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const void *config;                     /* 0x0C */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(const struct Trigger *trigger, VEC4 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC4 *pos, int now);

void Begin__12PirateWander(State *self)
{
    Moby *moby = self->machine->moby;
    WanderData *data = self->machine->data;
    PirateState *state = moby->state;
    VEC4 point;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(state->area, &point);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(state->navigate, &point, 1);
    data->waiting = 0;
}
