/* End__10OperaEnter -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the entry state: tells the enemy controller that the enemy is no longer
 * entering.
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

static __inline__ EnemySpawn *GetSpawn(EnemyController *controller, int index)
{
    return &controller->spawns[index];
}

static __inline__ void ClearEntering(SpawnInfo *spawn, int index)
{
    if (index != NO_CONTROLLER_INDEX && spawn->controller->type->id == ENEMY_CONTROLLER_ID)
        GetSpawn(spawn->controller, index)->flags &= ~SPAWN_ENTERING;
}

void End__10OperaEnter(OperaEnter *self)
{
    OperaEnemyState *state = self->machine->moby->state;

    ClearEntering(&state->spawn, state->controllerIndex);
}
