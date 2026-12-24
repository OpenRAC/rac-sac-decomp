/* Update__18OperaAlienLargeBudf -- 972 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the budding of a large opera alien: after each bud a small alien is thrown
 * in a random direction, and after three of them the closing animation starts.
 *
 * The w components of the right and forward rows are cleared twice, once while the
 * matrix is built and once when it is finished; the original code does the same.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct OperaSharedExposedData OperaSharedExposedData;

typedef struct AlienState {
    char pad_00[0x24];
    int shared;                             /* 0x24: start of the shared data */
} AlienState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    AlienState *state;                      /* 0x58 */
} Moby;

typedef struct StateData {
    int budCount;                           /* 0x00 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                        /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct OperaAlienLargeBud {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    float time;                             /* 0x0C */
} OperaAlienLargeBud;

typedef struct VEC2 { float x, y; } VEC2;

#define PI 3.1415927f

extern const VEC3 G_UpVector;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(const MATRIX4 *matrix, VEC3 *target, const OperaSharedExposedData *shared);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873e-10f;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Moves a point over the ground. */
static __inline__ void OffsetXZ(VEC3 *out, const VEC4 *point, const VEC2 *direction, float distance)
{
    out->x = point->x + direction->x * distance;
    out->z = point->z + direction->y * distance;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC4 *b)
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
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, up);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void Update__18OperaAlienLargeBudf(OperaAlienLargeBud *self, float deltaTime)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    StateData *data = machine->data;
    AlienState *state = moby->state;
    int anim = MOBY_GetMobyAnim__FPC4Moby(moby);

    if (anim == 11) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.125f, 0, 1, 0.0f);
            data->budCount = 0;
        }
    } else if (anim == 12) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            VEC2 direction;
            VEC3 target;
            MATRIX4 matrix;
            float angle = RandomUnit() * 2.0f * PI;

            direction.x = cosf(angle);
            direction.y = sinf(angle);
            OffsetXZ(&target, &moby->matrix.pos, &direction, 5.0f);
            target.y = moby->matrix.pos.y;
            Copy4(&matrix.pos, &moby->matrix.pos);
            matrix.pos.y += 1.0f;
            LookAt(&matrix, &target, &G_UpVector);
            SetAffine(&matrix);
            OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(&matrix, &target,
                (const OperaSharedExposedData *)&state->shared);
            data->budCount++;
            if (data->budCount >= 3) {
                self->time = 0.0f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.125f, 0, 1, self->time);
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.125f, 0, 1, 0.0f);
            }
        }
    }
}
