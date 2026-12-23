/* ExpatGuard_PostAnimCallback__FP4Moby -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the guard's animation: looks for the player from the guard's head and
 * shows a hint the moment he is spotted, fires the laser when one is due, and
 * passes the callback on to the state machine and the effects.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Alert_Config Alert_Config;

typedef struct Alert_Data {
    char pad_00[0x10];
    int level;                      /* 0x10 */
} Alert_Data;

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct StateMachine {
    int unk_00;                     /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct GuardState {
    char pad_00[0x28];
    StateMachine machine;           /* 0x28 */
    char pad_30[0x58];
    Alert_Data alert;               /* 0x88 */
    int laser;                      /* 0x9C: 1 when due, 2 when fired */
    char pad_A0[0x4C];
    float spottedTime;              /* 0xEC */
    char pad_F0[0xC4];
    State dead;                     /* 0x1B4 */
    State blind;                    /* 0x1CC */
    char pad_1E4[0x88];
    EffectCallbackManager effects;  /* 0x26C */
} GuardState;

typedef struct Moby Moby;

typedef struct GuardParams {
    char pad_00[0x34];
    Moby *target;                   /* 0x34 */
} GuardParams;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    GuardParams *params;            /* 0x54 */
    GuardState *state;              /* 0x58 */
};

extern const char D_L10_002A9EA8[];     /* "ht_got_spotted_ohno" */
extern const char D_L10_002A9EC0[];     /* "cl_rio_spotted" */
extern const Alert_Config D_L10_002AE018;
extern const Alert_Config D_L10_002AE048;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
                                                            unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out,
                                                      unsigned int bone, int a, int b);
extern int ExpatGuard_WithKingpin__FP4Moby(Moby *self);
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    Moby *target, Moby *self, const Alert_Config *config, Alert_Data *data, const MATRIX4 *view,
    unsigned int flags);
extern int rand(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void ExpatShared_EmitLaser__FPC4VEC3T0UiUi(const VEC3 *pos, const VEC3 *dir,
                                                  unsigned int color, unsigned int flags);

#define COPY_ROW(out, in) \
    { \
        (out).x = (in).x; \
        (out).y = (in).y; \
        (out).z = (in).z; \
        (out).w = (in).w; \
    }

#define SHOW_HELP(text, id) \
    { \
        HUDHELP_ForgetHelpWasShown__Fi(id); \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    }

static __inline__ unsigned char IsAlone(Moby *self)
{
    return ExpatGuard_WithKingpin__FP4Moby(self) ^ 1;
}

/* Looks for the target from the guard's head, along the guard's own axes. */
static __inline__ void UpdateDetection(Moby *self, GuardState *state, GuardParams *params)
{
    MATRIX4 head;
    MATRIX4 view;
    const Alert_Config *config;
    int level;
    int found;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &head, 5, 1, 0);
    COPY_ROW(view.row[2], self->matrix.row[2]);
    COPY_ROW(view.row[0], self->matrix.row[0]);
    COPY_ROW(view.row[1], self->matrix.row[1]);
    COPY_ROW(view.row[3], head.row[3]);
    config = IsAlone(self) ? &D_L10_002AE018 : &D_L10_002AE048;
    level = state->alert.level;
    found = Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
            params->target, self, config, &state->alert, &view, 1);
    if (level == 0 && found) {
        state->spottedTime = 4.5f;
        if (rand() & 1)
            SHOW_HELP(D_L10_002A9EA8, -0x185)
        else
            SHOW_HELP(D_L10_002A9EC0, -0x1DA)
    }
}

void ExpatGuard_PostAnimCallback__FP4Moby(Moby *self)
{
    GuardState *state = self->state;
    GuardParams *params = self->params;
    StateMachine *machine = &state->machine;

    PostAnimCallback__12StateMachineP4Moby(machine, self);
    if (machine->current != &state->dead) {
        if (machine->current != &state->blind)
            UpdateDetection(self, state, params);
        if (state->laser == 1) {
            VEC3 pos;
            MATRIX4 gun;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 20, 1, 0);
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &gun, 13, 1, 0);
            ExpatShared_EmitLaser__FPC4VEC3T0UiUi(&pos, (const VEC3 *)&gun.row[0], 0xECB2A677, 0);
            state->laser = 2;
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
