/* HenchbotGondola_Update__FP4Mobyf -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a gondola henchbot: it disappears with the moby it depends on or when
 * it leaves its area, joins the enemy controller once inside, and runs its
 * state machine.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Navigate {
    char pad_00[0x10];
} Navigate;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct ControllerData {
    char pad_00[0x188];
    int numExpected;                        /* 0x188 */
} ControllerData;

typedef struct HenchbotState {
    char pad_00[0x24];
    struct Moby *controller;                /* 0x24 */
    char pad_28[4];
    StateMachine machine;                   /* 0x2C */
    Navigate navigate;                      /* 0x5C */
    const void *area;                       /* 0x6C */
    char pad_70[0x20];
    int slot;                               /* 0x90 */
    struct Moby *carrier;                   /* 0x94 */
} HenchbotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern void HenchbotGondola_Moved__FP4Moby(Moby *moby);

void HenchbotGondola_Update__FP4Mobyf(Moby *moby, float dt)
{
    HenchbotState *state = moby->state;

    if (state->carrier != 0 && (state->carrier->flags & 0xF) != 1) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    if (moby->timer >= 0.0f) {
        moby->timer -= 1.0f;
    }
    if (!(moby->flags & 8) && state->slot == 0xFF && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->area, &moby->pos)) {
        state->slot = EnemyController_Add__FP4MobyT0P8Navigateff(state->controller, moby, &state->navigate, 0.35f, 0.35f);
        ((ControllerData *)state->controller->state)->numExpected--;
    } else if (state->slot != 0xFF && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->area, &moby->pos)) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
    Update__12StateMachinef(&state->machine, dt);
    if (moby->flags & 1) {
        HenchbotGondola_Moved__FP4Moby(moby);
    }
}
