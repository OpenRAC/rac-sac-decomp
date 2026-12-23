/* MissionFailed__15StealthTakeDownP4Mobyi -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes who caused the failure and picks the next moment of the animation at
 * which the take-down can break off.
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

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

void MissionFailed__15StealthTakeDownP4Mobyi(StealthTakeDown *self, Moby *moby, int text)
{
    StealthTakeDownData *data = self->machine->data;
    CLANK *clank = self->machine->clank;
    StealthTakeDownConfig *config;
    float time;
    int i;

    data->failed = 1;
    data->failMoby = moby;
    data->failText = text;
    time = MOBY_GetMobyAnimTime__FPC4Moby(clank->moby);
    config = self->config;
    if (time <= config->startTime) {
        data->failTime = time;
        return;
    }
    for (i = 0; i < 3; i++) {
        if (time <= config->failTimes[i]) {
            data->failTime = config->failTimes[i];
            return;
        }
    }
    data->failTime = 1.0e30f;
}
