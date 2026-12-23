/* End__15StealthTakeDown -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the take-down: damages or kills the target, updates the stealth
 * difficulty and gives control back to the player.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;
struct State;

typedef int (*HitFn)(struct Moby *moby, float damage, int kind, int strength, int a3, int a4, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                  /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;               /* 0x10 */
    char pad_1C[0x30 - 0x1C];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    MobyType *type;             /* 0x40 */
} Moby;

typedef struct CLANK {
    char pad_000[0x20];
    VEC3 forward;               /* 0x020 */
    char pad_02C[0x260 - 0x2C];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x75C - 0x264];
    float unk_75C;              /* 0x75C */
    char pad_760[0x1154 - 0x760];
    char animTranslator[0x64];  /* 0x1154 */
} CLANK;

typedef struct StealthTakeDownButtonData {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    unsigned char difficulty;   /* 0x08 */
    unsigned char perfect;      /* 0x09 */
    char pad_0A[0x18 - 0x0A];
} StealthTakeDownButtonData;

typedef struct StealthTakeDownData {
    VEC3 cameraTarget;          /* 0x00 */
    StealthTakeDownButtonData button;   /* 0x0C */
    Moby *failMoby;             /* 0x24 */
    float failTime;             /* 0x28 */
    unsigned char failed;       /* 0x2C */
    int failText;               /* 0x30 */
} StealthTakeDownData;

typedef struct StealthTakeDownConfig {
    int unk_00;                 /* 0x00 */
    float startTime;            /* 0x04 */
    char pad_08[0x2C - 0x08];
    float failTimes[3];         /* 0x2C */
} StealthTakeDownConfig;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    StealthTakeDownData *data;  /* 0x0C */
    CLANK *clank;               /* 0x10 */
} StateMachine;

typedef struct StealthTakeDown {
    int unk_00;                 /* 0x00 */
    StateMachine *machine;      /* 0x04 */
    int unk_08;                 /* 0x08 */
    StealthTakeDownConfig *config;      /* 0x0C */
    Moby *target;               /* 0x10 */
    float damage;               /* 0x14 */
} StealthTakeDown;

typedef struct GlobalVars {
    char pad_000[0xEE9];
    unsigned char stealthLevel; /* 0xEE9 */
    unsigned char stealthMisses;        /* 0xEEA */
} GlobalVars;

extern GlobalVars *pGV;
extern float D_L01_002AE968[];
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void func_L01_1212A0(Moby *moby);
extern void CLANKSTEALTH_GiveStealthKill__FP4Mobyf(Moby *moby, float amount);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void AnimTranslator_Stop__FP14AnimTranslator(void *translator);
extern void HUDHELP_Enable__Fb(int enable);

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void RaiseLevel(void)
{
    int level = pGV->stealthLevel + 1;
    int limit = 10;

    pGV->stealthLevel = *Min(&level, &limit);
    pGV->stealthMisses = 0;
}

void End__15StealthTakeDown(StealthTakeDown *self)
{
    StealthTakeDownData *data;
    CLANK *clank;

    CAMDRIVER_SetCollision__FbN20(1, 1, 1);
    clank = self->machine->clank;
    data = self->machine->data;
    MOBY_SetEnemyCanUpdate__Fb(1);
    if (data->button.perfect || data->failed) {
        self->target->type->hit(self->target, D_L01_002AE968[data->button.difficulty] * self->damage, 14, 0, 0, 0, clank->moby);
    } else {
        func_L01_1212A0(self->target);
        CLANKSTEALTH_GiveStealthKill__FP4Mobyf(self->target, 1.0f);
        self->target->type->hit(self->target, self->damage, 14, 3, 0, 0, clank->moby);
    }
    if (data->button.perfect) {
        RaiseLevel();
    } else if (pGV->stealthLevel != 0) {
        pGV->stealthMisses++;
        if (pGV->stealthMisses == 2) {
            pGV->stealthLevel--;
            pGV->stealthMisses = 0;
        }
    }
    CONTROLLER_SetActiveContext__FUi(2);
    AnimTranslator_Stop__FP14AnimTranslator(clank->animTranslator);
    HUDHELP_Enable__Fb(1);
}
