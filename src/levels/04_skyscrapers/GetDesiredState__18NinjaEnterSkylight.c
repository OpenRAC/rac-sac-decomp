/* GetDesiredState__18NinjaEnterSkylight -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the jump through the skylight until its animation is done, then raises the
 * alert to its third level and makes the common choice.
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

typedef struct NinjaParams {
    char pad_00[0x34];
    struct Moby *alertMoby;                 /* 0x34 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x34];
    Alert_Data alert;                       /* 0x34 */
    AlertBehaviorData behavior;             /* 0x48 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct NinjaEnterSkylight {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaEnterSkylight;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *alertMoby, Moby *moby, Alert_Data *alert, int level, const void *pos);
extern void *STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(void *state, AlertBehaviorData *behavior);

void *GetDesiredState__18NinjaEnterSkylight(NinjaEnterSkylight *self)
{
    Moby *moby = self->machine->moby;
    NinjaState *state = moby->state;
    NinjaParams *params = moby->params;
    void *next;

    if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        next = self;
    } else {
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, moby, &state->alert, 3, 0);
        next = STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(self, &state->behavior);
    }
    return next;
}
