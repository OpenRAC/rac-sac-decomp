/* ExpatGuard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 884 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages an expat guard. A hit the shared rules deal with only alerts him, and the skill point that
 * asks to drop things on the guards is counted. Any other hit costs health, makes a noise, alerts him
 * and sends him into a flinch or a knockback unless he just had one. A guard near the kingpin tells
 * him about Clank.
 *
 * Note: the test whether the guard is still alive, in front of the knockback, is read by nobody and
 * leaves no instruction. Its trace is the order of two saved registers: the guard comes before the
 * flinch state, which is alive over a few instructions more than the visible ones.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyType MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl;
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct BasicGetHit {
    State base;                             /* 0x00 */
    char pad_0C[0xC];
} BasicGetHit;

typedef struct AlertConfig AlertConfig;

typedef struct AlertData {
    int field_00;
    int field_04;
    int field_08;
    int field_0C;
    int alerted;                            /* 0x10 */
    int field_14;
} AlertData;

typedef struct HitNoise {
    float a;                                /* 0x00 */
    float b;                                /* 0x04 */
    float c;                                /* 0x08 */
    float d;                                /* 0x0C */
    u32 kind;                               /* 0x10 */
    unsigned char flag;                     /* 0x14 */
} HitNoise;

typedef struct GuardParams {
    char pad_00[0x34];
    Moby *alertGroup;                       /* 0x34 */
} GuardParams;

typedef struct GuardState {
    float health;                           /* 0x00 */
    char pad_04[0x20];
    Moby *kingpin;                          /* 0x24 */
    StateMachine machine;                   /* 0x28 */
    char pad_30[0x50];
    float hitDelay;                         /* 0x80 */
    char pad_84[4];
    AlertData alert;                        /* 0x88 */
    char pad_A0;
    unsigned char dropped;                  /* 0xA1 */
    char pad_A2[0x4A];
    float alertTime;                        /* 0xEC */
    char pad_F0[0x58];
    BasicGetHit flinch;                     /* 0x148 */
    BasicGetHit knockback;                  /* 0x160 */
    char pad_178[0x3C];
    State death;                            /* 0x1B4 */
    State capture;                          /* 0x1C0 */
} GuardState;

typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char droppedOn;                /* 0x09 */
    char pad_0A[3];
    unsigned char progress;                 /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern int D_L10_0026D5B4;
extern const AlertConfig D_L10_002AE048;
extern const AlertConfig D_L10_002AE018;
extern float D_L10_002ADFB4;
extern float D_L10_002ADFC4;
extern int ExpatGuard_WithKingpin__FP4Moby(Moby *self);
extern int ExpatGuard_CloseToKingpin__FP4Moby(Moby *self);
extern void Kingpin_GuardFoundClank__FP4Mobyb(Moby *kingpin, int captured);
extern const HitNoise *ExpatShared_GetHitAudioEventConfig__Fv(void);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, u32 kind, int flag);

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact, Moby *source);

extern void Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *group, Moby *self, const AlertConfig *config, AlertData *data, const MATRIX4 *matrix, const void *direction, u32 level);

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int CanActivate__11BasicGetHit(BasicGetHit *self);

extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(BasicGetHit *self, void *navigate,
    float speed, float height, float time, const VEC4 *direction, const VEC4 *impact, Moby *source, const void *anims);

/* Tells whether the moby has not been destroyed. */
static __inline__ int IsAlive(const Moby *moby)
{
    return (moby->flags & 6) == 0;
}

static __inline__ State *Current(const StateMachine *machine)
{
    return machine->current;
}

static __inline__ int IsHandled(int result)
{
    return result != -1;
}

/* Remembers the time of an alarm. */
static __inline__ void StartAlarm(GuardState *state, unsigned char alarmed)
{
    if (alarmed)
        state->alertTime = 4.5f;
}

/* Tells whether a kind of hit can stagger the guard. */
static __inline__ unsigned char Staggers(int strength, int type)
{
    if (strength == 0)
        return 0;
    return (0x2FFFF >> type) & 1;
}

int ExpatGuard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
    int strength, const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    GuardState *state = self->state;
    GuardParams *params = self->params;
    const AlertConfig *config;
    int wasAlerted;
    int result;
    int alive;

    if (state->machine.current != &state->death && state->machine.current != &state->capture) {
        wasAlerted = state->alert.alerted;
        if (ExpatGuard_WithKingpin__FP4Moby(self))
            config = &D_L10_002AE048;
        else
            config = &D_L10_002AE018;
        result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&state->machine,
            damage, type, strength, direction, impact, source);
        if (IsHandled(result)) {
            if (type == 14) {
                if (strength == 3)
                    D_L10_0026D5B4 = 2;
            } else {
                Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
                    params->alertGroup, self, config, &state->alert, &self->matrix, direction, 2);
                StartAlarm(state, !wasAlerted && state->alert.alerted && type != 19);
                if (ExpatGuard_CloseToKingpin__FP4Moby(self))
                    Kingpin_GuardFoundClank__FP4Mobyb(state->kingpin, 1);
            }
            if (g_skillPointTempData.progress > 0 && g_skillPointTempData.progress < 64 && result == 3 && state->dropped)
                g_skillPointTempData.droppedOn++;
            return result;
        }
        state->health -= damage;
        {
            const HitNoise *noise = ExpatShared_GetHitAudioEventConfig__Fv();

            AudioEvent_Create__FffffPC4VEC3Uib(noise->a, noise->b, noise->c, noise->d,
                (const VEC3 *)&self->matrix.pos, noise->kind, noise->flag);
        }
        Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(params->alertGroup,
            self, config, &state->alert, &self->matrix, direction, 2);
        if (!wasAlerted && state->alert.alerted)
            state->alertTime = 4.5f;
        if (Current(&state->machine) != &state->knockback.base && Current(&state->machine) != &state->flinch.base
            && Staggers(strength, type)) {
            alive = IsAlive(self) && state->health > 0.0f;
            if (strength == 3 && CanActivate__11BasicGetHit(&state->knockback) && state->hitDelay <= 0.0f) {
                state->hitDelay = 7.0f;
                SetActiveState__12StateMachineP5State(&state->machine, &state->knockback.base);
                StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(&state->knockback, params,
                    10.0f, D_L10_002ADFB4, D_L10_002ADFC4, direction, impact, source, 0);
            } else if (CanActivate__11BasicGetHit(&state->flinch) && state->hitDelay <= 0.0f) {
                state->hitDelay = 7.0f;
                SetActiveState__12StateMachineP5State(&state->machine, &state->flinch.base);
            }
        }
        if (ExpatGuard_CloseToKingpin__FP4Moby(self))
            Kingpin_GuardFoundClank__FP4Mobyb(state->kingpin, 1);
        return 2;
    }
    return 1;
}
