/* GetDesiredState__11NinjaDefend -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state after the defence: the ninja vanishes when the animation is over,
 * the help manager hears of it when every active ninja defends himself, and the
 * common choice is made after he has come back.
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
    char pad_60[0x1C0];
    char state_220[0x4];                    /* 0x220 */
} NinjaState;

typedef struct EnemySlot {
    struct Moby *moby;                      /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct NinjaParams {
    char pad_00[0x38];
    struct Moby *controller;                /* 0x38 */
} NinjaParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    NinjaParams *params;                    /* 0x54 */
    void *state;                            /* 0x58 */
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

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void *STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(void *state, AlertBehaviorData *behavior);
extern int SkyscrapersHelpManager_ShouldPlayNinjaDissapear__Fv(void);
extern void SkyscrapersHelpManager_NinjasDissappeared__Fv(void);
extern int RobotNinja_IsInDefendState__FP4Moby(Moby *moby);

static __inline__ EnemySlot *GetSlot(const Moby *controller, unsigned int index)
{
    return &((EnemySlot *)controller->state)[index];
}

void *GetDesiredState__11NinjaDefend(NinjaDefend *self)
{
    Moby *moby = self->machine->moby;
    NinjaDefendData *data = self->machine->data;
    NinjaParams *params = moby->params;
    NinjaState *state = moby->state;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        return STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(self, &state->behavior);
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        if (SkyscrapersHelpManager_ShouldPlayNinjaDissapear__Fv()) {
            int allDefend = 1;
            unsigned int i;

            for (i = 0; i < 12; i++) {
                Moby *ninja = GetSlot(params->controller, i)->moby;

                if (ninja != 0 && (ninja->flags & 1) && !RobotNinja_IsInDefendState__FP4Moby(ninja)) {
                    allDefend = 0;
                    break;
                }
            }
            if (allDefend) {
                SkyscrapersHelpManager_NinjasDissappeared__Fv();
            }
        }
        moby->flags |= 0x400;
        data->vanished = 1;
        if (moby->mode != 3 && moby->mode != 4) {
            return self;
        }
        return state->state_220;
    }
    return self;
}
