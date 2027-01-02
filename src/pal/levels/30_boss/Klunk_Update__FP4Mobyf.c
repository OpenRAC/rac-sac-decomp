/* Klunk_Update__FP4Mobyf -- 628 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs Klunk's state machine, or removes him once he is beaten, then lets his
 * glow pulse, refreshes the boss bar and gives his model its normal size.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } f;
    u128 q;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
} ApeObj;

typedef struct StateMachine {
    char pad_00[0x18];
} StateMachine;

typedef struct KlunkParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} KlunkParams;

typedef struct KlunkState {
    float health;                   /* 0x00 */
    char pad_04[0x64];
    StateMachine machine;           /* 0x68 */
    float glowPhase;                /* 0x80 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    KlunkParams *params;            /* 0x54 */
    KlunkState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct PlayerState {
    char pad_00[0x10];
} PlayerState;

typedef struct PLAYER {
    char pad_000[0xAB8];
    PlayerState *state;             /* 0xAB8 */
    char pad_ABC[0x244];
    PlayerState deathState;         /* 0xD00 */
} PLAYER;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern const AVec3 _10AVec3Const$ONE;
extern const char D_L30_00295B08[];

extern float fabsf(float x);
extern void FinalBossFightController_KlunkDefeated__FP4Moby(Moby *controller);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Update__12StateMachinef(StateMachine *machine, float elapsed);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern void Dirty__6ApeObj(ApeObj *object);

/* Shows a help text with every flag set. */
#define SHOW_HELP(text, id)                                                  \
    do {                                                                     \
        HUDHELP_showHelp__FPCciUibT3((text), (id), 0xFFFFFFFF, 0, 0);        \
    } while (0)

/* Lets the glow fade in and out once every two seconds. */
static __inline__ void PulseGlow(unsigned int *color, float *phase, float step)
{
    float level;

    if (*phase < 1.0f)
        level = *phase;
    else
        level = 2.0f - *phase;
    *color = (int)(level * 88.0f + 112.0f) | 0xFF000000;
    *phase = *phase + step;
    if (*phase >= 2.0f)
        *phase = *phase - 2.0f;
}

static __inline__ unsigned char IsNear(float a, float b, float tolerance)
{
    if (!(fabsf(a - b) < tolerance))
        return 0;
    return 1;
}

static __inline__ unsigned char AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = 0;
    if (IsNear(a->f.x, b->f.x, tolerance) && IsNear(a->f.y, b->f.y, tolerance)
        && IsNear(a->f.z, b->f.z, tolerance))
        near.value = 1;
    return near.value;
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->f.x = x;
    v->f.y = y;
    v->f.z = z;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    *flags = (*flags & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f));
    Dirty__6ApeObj(object);
}

void Klunk_Update__FP4Mobyf(Moby *self, float elapsed)
{
    KlunkParams *params = self->params;
    KlunkState *state = self->state;

    if (self->flags & 8) {
        FinalBossFightController_KlunkDefeated__FP4Moby(params->controller);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        Update__12StateMachinef(&state->machine, elapsed);
    }

    PulseGlow(&self->color, &state->glowPhase, elapsed);

    if (g_pActivePlayer->state == &g_pActivePlayer->deathState)
        SHOW_HELP(D_L30_00295B08, -0x1D1);

    HUDBOSSBAR_Refresh__FUiffUc(0x1774,
        ENEMYSTATS_GetHealth__FUiUib(0xDD406F08, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
        state->health, 75);

    if (self->object != 0) {
        AVec3 scale;

        AVec3_Set(&scale, 1.0f, 1.0f, 1.0f);
        Object_SetScale(self->object, &scale);
    }
}
