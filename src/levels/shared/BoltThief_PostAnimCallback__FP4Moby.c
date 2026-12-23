/* BoltThief_PostAnimCallback__FP4Moby -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the detection of the player unless the bolt thief is already busy,
 * raising the alarm when it notices him, then draws the antenna and runs the
 * state and effect callbacks.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct State {
    char pad_00[0x0C];
} State;

typedef struct StateMachine {
    int field_00;               /* 0x00 */
    State *current;             /* 0x04 */
} StateMachine;

typedef struct AlertData {
    char pad_00[0x10];
    int level;                  /* 0x10 */
} AlertData;

typedef struct BoltThiefParams {
    char pad_00[0x38];
    Moby *field_38;             /* 0x38 */
    char pad_3C[0x3F - 0x3C];
    unsigned char field_3F;     /* 0x3F */
} BoltThiefParams;

typedef struct BoltThiefState {
    char pad_00[0x3D];
    unsigned char field_3D;     /* 0x3D */
    char pad_3E[0x40 - 0x3E];
    int effects;                /* 0x40 */
    AlertData alert;            /* 0x44 */
    char pad_58[0xD0 - 0x58];
    StateMachine machine;       /* 0xD0 */
    char pad_D8[0xF4 - 0xD8];
    State state_F4;             /* 0xF4 */
    char pad_100[0x150 - 0x100];
    State state_150;            /* 0x150 */
    char pad_15C[0x20C - 0x15C];
    State state_20C;            /* 0x20C */
    State state_218;            /* 0x218 */
    char pad_224[0x330 - 0x224];
    State state_330;            /* 0x330 */
} BoltThiefState;

typedef struct EnemyCryForHelp {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;
    unsigned char field_14;
} EnemyCryForHelp;

extern EnemyCryForHelp G_defaultEnemyCryForHelp;
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const void *pos, unsigned int e, int f);
extern const char D_L16_002B79E0[];
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *target, Moby *moby, const void *config, AlertData *data, const void *matrix, unsigned int level);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void BoltThief_DrawAntenna__FP4Moby(Moby *self);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *effects, Moby *moby);

static __inline__ void CryForHelp(const EnemyCryForHelp *cry, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(cry->field_00, cry->field_04, cry->field_08, cry->field_0C, pos, cry->field_10, cry->field_14);
}

void BoltThief_PostAnimCallback__FP4Moby(Moby *self)
{
    BoltThiefState *state = self->state;
    BoltThiefParams *params = self->params;
    StateMachine *machine = &state->machine;

    if (machine->current != &state->state_F4 && machine->current != &state->state_218
        && machine->current != &state->state_20C && machine->current != &state->state_330
        && !state->field_3D) {
        unsigned int maxLevel = params->field_3F ? 2 : 1;
        int level = state->alert.level;
        int noticed;

        noticed = Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->field_38, self, D_L16_002B79E0, &state->alert, self->matrix, maxLevel);
        if (level == 0 && noticed) {
            SetActiveState__12StateMachineP5State(machine, &state->state_150);
            if (!params->field_3F) {
                CryForHelp(&G_defaultEnemyCryForHelp, &self->pos);
            }
        }
    }
    BoltThief_DrawAntenna__FP4Moby(self);
    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
