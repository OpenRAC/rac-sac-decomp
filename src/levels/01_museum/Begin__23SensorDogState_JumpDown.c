/* Begin__23SensorDogState_JumpDown -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump down of the sensor dog: picks one of its paths by chance, puts the dog on the floor
 * at the first point of it, turns it upright towards the second one, and starts the run that brings
 * it to the edge.
 *
 * As in the retail code, a dog without any path takes the first entry of the list on the stack,
 * which nothing has set then.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct JumpPath {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} JumpPath;

typedef struct Navigate {
    char pad_00[0x38];
    JumpPath *paths[4];             /* 0x38 */
} Navigate;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct SensorDogContent {
    char pad_00[0x14];
    int anim;                       /* 0x14 */
    char pad_18[4];
    AnimTranslator translator;      /* 0x1C */
} SensorDogContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    SensorDogContent *state;        /* 0x58 */
} Moby;

typedef struct JumpDownData {
    JumpPath *path;                 /* 0x00 */
    VEC2 dir;                       /* 0x04 */
    int step;                       /* 0x0C */
} JumpDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SensorDogState_JumpDown {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} SensorDogState_JumpDown;

extern int rand(void);
extern float sqrtf(float x);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC4 *right, VEC4 *up, const VEC4 *at);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void DirectionFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeFlat(VEC4 *v)
{
    float scale = 1.0f / Sqrt(v->x * v->x + v->z * v->z);

    v->x = scale * v->x;
    v->z = scale * v->z;
}

/* Turns a matrix upright with its forward axis along a direction. */
static __inline__ void LookAlong(MATRIX4 *m, const VEC4 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->right, &m->up, forward);
    Copy(&m->forward, forward);
}

/* Returns a random index below a count, or 0 when the count is 0. */
static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

void Begin__23SensorDogState_JumpDown(SensorDogState_JumpDown *self)
{
    Moby *moby = self->machine->moby;
    Navigate *params = moby->params;
    SensorDogContent *content = moby->state;
    JumpDownData *data;
    JumpPath *path;
    JumpPath *paths[4];
    VEC4 dir;
    int count = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (params->paths[i] != 0)
            paths[count++] = params->paths[i];
    }
    data = self->machine->data;
    path = paths[RandomIndex(count)];
    data->path = path;
    Copy(&moby->matrix.pos, &path->points[0]);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.pos, 0.5f, 0, 1);
    data->step = 1;
    dir.y = 0.0f;
    DirectionFlat(&dir, &path->points[data->step], &moby->matrix.pos);
    NormalizeFlat(&dir);
    data->dir.x = dir.x;
    data->dir.z = dir.z;
    LookAlong(&moby->matrix, &dir);
    AnimTranslator_Start__FP14AnimTranslatorb(&content->translator, 1);
    content->anim = 14;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 14, 0.0f);
}
