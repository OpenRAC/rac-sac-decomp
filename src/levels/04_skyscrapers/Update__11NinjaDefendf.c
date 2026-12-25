/* Update__11NinjaDefendf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Watches for the player during the defence and lets the vanished ninja appear again
 * unless the alert is at its first level.
 */

struct Moby;
struct Alert_Config;

typedef struct Alert_Data {
    char pad_00[0x10];
    int threatLevel;                        /* 0x10 */
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;                      /* 0x00 */
    const struct Alert_Config *config;      /* 0x04 */
    struct Moby *moby;                      /* 0x08 */
    void *idle;                             /* 0x0C */
    void *suspicious;                       /* 0x10 */
    void *searching;                        /* 0x14 */
} AlertBehaviorData;

typedef struct NinjaState {
    char pad_00[0x48];
    AlertBehaviorData behavior;             /* 0x48 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x58];
    NinjaState *state;                      /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct NinjaDefendData {
    float field_00;                         /* 0x00 */
    unsigned char vanished;                 /* 0x04 */
} NinjaDefendData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaDefendData *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct NinjaDefend {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaDefend;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, Alert_Data *data, const Moby *matrix, unsigned int flags);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

static __inline__ int UpdateDetection(AlertBehaviorData *behavior, Moby *moby)
{
    return Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(behavior->moby, moby, behavior->config, behavior->alert, moby, 2);
}

static __inline__ int IsThreatLevel(int threat, int level)
{
    return threat == level;
}

void Update__11NinjaDefendf(NinjaDefend *self, float dt)
{
    Moby *moby = self->machine->moby;
    NinjaDefendData *data = self->machine->data;
    int threat = UpdateDetection(&moby->state->behavior, moby);

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 8 && data->vanished && !IsThreatLevel(threat, 1)) {
        moby->flags &= ~0x400;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    }
}
