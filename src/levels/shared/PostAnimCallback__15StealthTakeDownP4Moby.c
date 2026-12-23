/* PostAnimCallback__15StealthTakeDownP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the button prompt of the take-down and keeps the camera aimed at a point
 * in front of Clank.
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
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a3, int a4);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float time, void *geom);
extern void StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(StealthTakeDownButtonData *button, const Moby *moby, float time, const StealthTakeDownConfig *config, int visible);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

void PostAnimCallback__15StealthTakeDownP4Moby(StealthTakeDown *self, Moby *moby)
{
    StealthTakeDownData *data = self->machine->data;
    CLANK *clank;

    StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(&data->button, moby, MOBY_GetMobyAnimTime__FPC4Moby(moby), self->config, 1);
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &data->cameraTarget, 2, 1, 0);
    data->cameraTarget.y = moby->pos.y;
    clank = self->machine->clank;
    AddScaled(&data->cameraTarget, &clank->moby->forward, clank->unk_75C);
    AddScaled(&data->cameraTarget, &clank->forward, 0.5f);
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&data->cameraTarget, 1, 0.0f, 0);
}
