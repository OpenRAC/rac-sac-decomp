/* Update__21HenchbotCarnival_Waitf -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the enemy hidden while enough others are about; it wakes up when the
 * player enters its trigger, makes a noise nearby or has raised the alarm.
 */

typedef struct VEC4 {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
    float w;                            /* 0x0C */
} VEC4;


typedef struct SpawnSlot {
    void *moby;                         /* 0x00 */
    char pad_04[0x1C];
} SpawnSlot;

typedef struct SpawnerData {
    SpawnSlot slots[12];                /* 0x000 */
    char pad_180[0x8];
    int landedCount;                    /* 0x188 */
} SpawnerData;

typedef struct State {
    int unk_00;                         /* 0x00 */
    int unk_04;                         /* 0x04 */
    const void *vtable;                 /* 0x08 */
} State;

typedef struct AlertData {
    char pad_00[0x10];
    int level;                          /* 0x10 */
} AlertData;

typedef struct CarnivalData {
    char pad_00[0x40];
    AlertData alert;                    /* 0x40 */
    char pad_54[0xA0];
    State jumpDown;                     /* 0xF4 */
} CarnivalData;

struct CarnivalParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x14];
    struct CarnivalParams *params;      /* 0x54 */
    void *state;                        /* 0x58 */
    char pad_5C[0x8];
    int flags;                          /* 0x64 */
} Moby;

typedef struct CarnivalParams {
    char pad_00[0x34];
    Moby *alertMoby;                    /* 0x34 */
    void *trigger;                      /* 0x38 */
    Moby *spawner;                      /* 0x3C */
    float hearingRadius;                /* 0x40 */
} CarnivalParams;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct WaitState {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
} WaitState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const char D_L10_002AA3F8[];     /* "ht_rio_used_weapons" */
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(void *a, void *b, void *c, int level, const void *point);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const void *point);
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *moby, void *point);
extern int AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(const void *pos, float radius, float height, void *point, unsigned int mask, unsigned int flags);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, -0x1D, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ int CountSpawned(SpawnerData *spawner)
{
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (spawner->slots[i].moby != 0) {
            count++;
        }
    }
    return count + spawner->landedCount;
}

static __inline__ void RaiseAlarm(Moby *moby, CarnivalParams *params, CarnivalData *data, const VEC4 *point)
{
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, moby, &data->alert, 3, point);
    Alert_SetAlerted__FP4MobyPC4VEC3(params->alertMoby, point);
}

void Update__21HenchbotCarnival_Waitf(WaitState *self, float dt)
{
    Moby *moby = self->machine->moby;
    CarnivalParams *params = moby->params;
    CarnivalData *data = moby->state;
    VEC4 point;

    if (CountSpawned(params->spawner->state) < 9) {
        if (params->trigger != 0) {
            VEC4 *playerPos = &g_pActivePlayer->pos;

            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, playerPos)) {
                moby->flags &= ~0x20;
                RaiseAlarm(moby, params, data, playerPos);
                SetActiveState__12StateMachineP5State(self->machine, &data->jumpDown);
            }
        } else {
            if (AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(&moby->pos, params->hearingRadius, 0.0f, &point, 4, 0)) {
                RaiseAlarm(moby, params, data, &point);
                SHOW_HELP(D_L10_002AA3F8);
            } else if (Alert_CheckAlerted__FP4MobyP4VEC3(params->alertMoby, &point)) {
                Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, moby, &data->alert, 3, &point);
            }
            if (data->alert.level != 0) {
                moby->flags &= ~0x20;
                SetActiveState__12StateMachineP5State(self->machine, &data->jumpDown);
            }
        }
    }
}
