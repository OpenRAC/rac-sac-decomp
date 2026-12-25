/* Begin__18BoltThief_JumpDown -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the thief at the start of its jump path, turns it towards the second point
 * and starts the walk animation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct JumpPath {
    int unk_00;
    VEC4 *points;               /* 0x04 */
} JumpPath;

typedef struct JumpDownData {
    JumpPath *path;             /* 0x00 */
    float dirX;                 /* 0x04 */
    float dirZ;                 /* 0x08 */
    int point;                  /* 0x0C */
    float turnSpeed;            /* 0x10 */
    float turnAngle;            /* 0x14 */
    float fallSpeed;            /* 0x18 */
    float speed;                /* 0x1C */
    int frames;                 /* 0x20 */
} JumpDownData;

typedef struct BoltThiefParams {
    char pad_00[0x68];
    JumpPath *jumpPath;         /* 0x68 */
} BoltThiefParams;

typedef struct Moby {
    VEC4 left;                  /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    BoltThiefParams *params;    /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_JumpDown {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_JumpDown;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC4 *left, VEC4 *up, const VEC3 *forward);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ void SetPosition(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetForward(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void FlatDirection(VEC3 *out, const VEC4 *to, const VEC4 *from)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static __inline__ void NormalizeFlat(VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->z * v->z);

    v->x = scale * v->x;
    v->z = scale * v->z;
}

void Begin__18BoltThief_JumpDown(BoltThief_JumpDown *self)
{
    Moby *moby = self->machine->moby;
    JumpDownData *data = self->machine->data;
    VEC3 dir;

    data->path = moby->params->jumpPath;
    SetPosition(&moby->pos, &data->path->points[0]);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.5f, 0, 1);
    data->point = 1;
    dir.y = 0.0f;
    FlatDirection(&dir, &data->path->points[data->point], &data->path->points[0]);
    NormalizeFlat(&dir);
    data->dirX = dir.x;
    data->dirZ = dir.z;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&moby->left, &moby->up, &dir);
    SetForward(&moby->forward, &dir);
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 11, 0.0f);
}
