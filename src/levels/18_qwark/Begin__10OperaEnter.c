/* Begin__10OperaEnter -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the enemy at the start of its entry path, facing the second point, clears
 * the movement data and starts the entry animation.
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
    float turn[2];                  /* 0x0C, x and z */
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

extern const VEC3 G_UpVector;
extern VEC3 g_zeroVec3;
extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

/* Keeps the horizontal part of a vector. */
static __inline__ void SetXZ(float *turn, const VEC3 *v)
{
    turn[0] = v->x;
    turn[1] = v->z;
}

void Begin__10OperaEnter(OperaEnter *self)
{
    Moby *moby = self->machine->moby;
    OperaEnterData *data = self->machine->data;
    OperaEnemyState *state = moby->state;
    Curve *path;

    data->node = 0;
    path = state->spawn.path;
    Copy3(&moby->matrix.pos, &path->points[0]);
    LookAt(&moby->matrix, &path->points[1], &G_UpVector);
    Add(&data->target, &moby->matrix.pos, &moby->matrix.forward);
    data->speed = 0.0f;
    data->acceleration = 0.0f;
    data->done = 0;
    SetXZ(data->turn, &g_zeroVec3);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
}
