/* Begin__18WaitressHysterical -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The waitress panics: she takes the escape path of the area she stands in,
 * throws her tray if she still has it and alerts the guards nearby.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

struct Curve;
struct Trigger;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos; /* 0x30 */
    char pad_40[5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct WaitressParams *params; /* 0x54 */
    struct WaitressState *state;   /* 0x58 */
} Moby;

typedef struct WaitressParams {
    char pad_00[0x3C];
    Moby *guards;                     /* 0x3C */
    Moby *otherGuards;                /* 0x40 */
    struct Curve *escapeCurves[6];    /* 0x44 */
    struct Trigger *escapeAreas[5];   /* 0x5C */
    char pad_70[0xC];
    struct Trigger *otherGuardsArea;  /* 0x7C */
} WaitressParams;

typedef struct WaitressState {
    char pad_00[0x60];
    unsigned char inside[2]; /* 0x60 */
    char pad_62[2];
    Moby *tray; /* 0x64 */
} WaitressState;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateContext;

typedef struct WaitressHysterical {
    char pad_00[4];
    StateContext *context; /* 0x04 */
    char pad_08[8];
    struct Curve *curve; /* 0x10 */
} WaitressHysterical;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern void Begin__11EnemyPatrol(void *self);
extern void WaitressTray_Throw__FP4Moby(Moby *tray);
extern void CasinoGuardController_AlertGuards__FP4MobyT0(Moby *controller, Moby *source);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ void ClearInside(WaitressState *state)
{
    int i;

    for (i = 0; i < 2; i++)
        state->inside[i] = 0;
}

void Begin__18WaitressHysterical(WaitressHysterical *self)
{
    Moby *moby = self->context->moby;
    WaitressParams *params = moby->params;
    WaitressState *state = moby->state;
    int i;

    for (i = 0; i < 5; i++) {
        if (params->escapeAreas[i] == 0)
            break;
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->escapeAreas[i], (VEC3 *)&moby->pos))
            break;
    }
    self->curve = params->escapeCurves[i];
    Begin__11EnemyPatrol(self);
    ClearInside(state);
    if (!IsInMode(state->tray, 7))
        WaitressTray_Throw__FP4Moby(state->tray);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->otherGuardsArea, (VEC3 *)&moby->pos))
        CasinoGuardController_AlertGuards__FP4MobyT0(params->otherGuards, moby);
    else
        CasinoGuardController_AlertGuards__FP4MobyT0(params->guards, moby);
}
