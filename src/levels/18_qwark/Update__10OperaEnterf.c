/* Update__10OperaEnterf -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the enemy as entering at its controller and moves it along its entry
 * path, turning it into the direction of travel, until the path ends.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Curve {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct EnemySpawn {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySpawn;

typedef struct EnemyController {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    EnemySpawn *spawns;             /* 0x58 */
} EnemyController;

/* Where an enemy came from: its controller and its way in. */
typedef struct SpawnInfo {
    char pad_00[4];
    EnemyController *controller;    /* 0x04 */
    Curve *path;                    /* 0x08 */
} SpawnInfo;

typedef struct OperaEnemyState {
    char pad_00[0x24];
    SpawnInfo spawn;                /* 0x24 */
    int controllerIndex;            /* 0x30 */
} OperaEnemyState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    OperaEnemyState *state;         /* 0x58 */
} Moby;

typedef struct SpringParams {
    char pad_00[0xC];
} SpringParams;

typedef struct OperaEnterConfig {
    float maxSpeed;                 /* 0x00 */
    float accel;                    /* 0x04 */
    float decel;                    /* 0x08 */
    SpringParams turn;              /* 0x0C */
    float speed;                    /* 0x18 */
    char pad_1C[0x14];
    int anim;                       /* 0x30 */
} OperaEnterConfig;

typedef struct OperaEnterData {
    VEC3 target;                    /* 0x00 */
    float turnX;                    /* 0x0C */
    float turnZ;                    /* 0x10 */
    float speed;                    /* 0x14 */
    float acceleration;             /* 0x18 */
    unsigned char node;             /* 0x1C */
    unsigned char done;             /* 0x1D */
} OperaEnterData;

typedef struct StateMachine {
    char pad_00[0xC];
    OperaEnterData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct OperaEnter {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    OperaEnterConfig *config;       /* 0x0C */
} OperaEnter;

#define ENEMY_CONTROLLER_ID 0xDF700B4
#define NO_CONTROLLER_INDEX 0xFF
#define SPAWN_ENTERING 0x4

extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float maxSpeed, float accel, float decel);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
    VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *node, float speed, float lookAhead, int unk_6,
    VEC3 *direction, float *distance, int unk_9);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
    MATRIX4 *matrix, float *turnX, float *turnZ, const VEC3 *direction, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ EnemySpawn *GetSpawn(EnemyController *controller, int index)
{
    return &controller->spawns[index];
}

static __inline__ void SetEntering(SpawnInfo *spawn, int index)
{
    if (index != NO_CONTROLLER_INDEX && spawn->controller->type->id == ENEMY_CONTROLLER_ID)
        GetSpawn(spawn->controller, index)->flags |= SPAWN_ENTERING;
}

static __inline__ Curve *GetPath(const SpawnInfo *spawn)
{
    return spawn->path;
}

void Update__10OperaEnterf(OperaEnter *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    OperaEnterData *data = self->machine->data;
    OperaEnemyState *state = moby->state;
    Curve *path = GetPath(&state->spawn);

    SetEntering(&state->spawn, state->controllerIndex);
    if (!data->done) {
        VEC3 direction;

        GU_AccelDescel__FPffT0fff(&data->speed, self->config->speed, &data->acceleration, self->config->maxSpeed,
                                  self->config->accel, self->config->decel);
        data->done = GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
            &moby->matrix.pos, &data->target, path, &data->node, data->speed, 1.1f, 1, &direction, 0, 1);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &data->turnX, &data->turnZ,
                                                                  &direction, &self->config->turn);
        MOBY_Moved__FP4Moby(moby);
    }
}
