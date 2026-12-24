/* Begin__23KingpinState_FollowJack -- 816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the Kingpin at the start of his path, facing the second point, and lets
 * him walk; while guards are alive he orders Clank's capture instead.
 *
 * The retail code clears the last component of the right and up axes twice, when
 * the axes are built and again when the matrix is finished; both are kept.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct CurvePoint {
    VEC3 pos;                   /* 0x00 */
    int stop;                   /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;                  /* 0x00 */
    CurvePoint *points;         /* 0x04 */
} Curve;

typedef struct KingpinParams {
    char pad_00[0x14];
    Curve *path;                /* 0x14 */
} KingpinParams;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x58];
} StateMachine;

typedef struct KingpinState_CapturedClank {
    State base;                 /* 0x00 */
    unsigned char captureType;  /* 0x0C */
} KingpinState_CapturedClank;

typedef struct KingpinVars {
    char pad_00[0x28];
    VEC3 lookAt;                /* 0x28 */
    char pad_34[0x40];
    float turnSpeed;            /* 0x74 */
    char pad_78[0x1C];
    float turnAngle;            /* 0x94 */
    char pad_98[5];
    unsigned char pathPoint;    /* 0x9D */
    char pad_9E[0x4A];
    StateMachine states;        /* 0xE8 */
    KingpinState_CapturedClank capturedClank; /* 0x140 */
} KingpinVars;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    KingpinParams *params;      /* 0x54 */
    KingpinVars *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct FollowData {
    unsigned char stopsBeforeWait; /* 0x00 */
    unsigned char stopCount;    /* 0x01 */
    char pad_02[2];
    unsigned int substate;      /* 0x04 */
} FollowData;

typedef struct StateContext {
    char pad_00[0xC];
    FollowData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct KingpinState_FollowJack {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} KingpinState_FollowJack;

enum { FOLLOW_WALK, FOLLOW_WAIT };

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern int Kingpin_GetLivingGuardCount__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void ChangeSubstate__23KingpinState_FollowJackUi(KingpinState_FollowJack *self, unsigned int substate);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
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
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void SetCaptureType(KingpinState_CapturedClank *self, int type)
{
    self->captureType = type;
}

void Begin__23KingpinState_FollowJack(KingpinState_FollowJack *self)
{
    Moby *moby = self->context->moby;
    FollowData *data = self->context->data;
    KingpinParams *params = moby->params;
    KingpinVars *vars = moby->state;

    moby->flags |= 0x400;
    if (Kingpin_GetLivingGuardCount__FP4Moby(moby)) {
        SetCaptureType(&vars->capturedClank, 2);
        SetActiveState__12StateMachineP5State(&vars->states, &vars->capturedClank.base);
        return;
    }

    Subtract(&moby->matrix.forward, &params->path->points[1].pos, &params->path->points[0].pos);
    Normalize(&moby->matrix.forward);
    BuildBasis(&moby->matrix, &moby->matrix.forward, &G_UpVector);
    Copy3((VEC3 *)&moby->matrix.pos, &params->path->points[0].pos);
    Copy3(&vars->lookAt, &params->path->points[0].pos);
    SetAffine(&moby->matrix);
    vars->pathPoint = 0;
    vars->turnSpeed = 0.0f;
    vars->turnAngle = 0.0f;
    data->stopsBeforeWait = 0;
    data->stopCount = 0;
    ChangeSubstate__23KingpinState_FollowJackUi(self, FOLLOW_WALK);
}
