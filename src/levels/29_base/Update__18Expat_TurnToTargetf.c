/* Update__18Expat_TurnToTargetf -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the enemy to the target, or to the point kept in its data while the mode there
 * is 2. The height of that point is set but never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ExpatData {
    char pad_00[0x28];
    float pointX;                   /* 0x28 */
    float pointZ;                   /* 0x2C */
    unsigned int mode;              /* 0x30 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct TurnData {
    float speed;                    /* 0x00 */
    float angle;                    /* 0x04 */
} TurnData;

typedef struct StateMachine {
    char pad_00[0xC];
    TurnData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct SpringParams;

typedef struct TurnToTargetConfig {
    int unk_00;
    float minCosine;                /* 0x04 */
    const struct SpringParams *spring; /* 0x08 */
} TurnToTargetConfig;

typedef struct Expat_TurnToTarget {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    const TurnToTargetConfig *config; /* 0x0C */
} Expat_TurnToTarget;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *speed, float *angle, const VEC3 *dir,
                                                                  const struct SpringParams *spring);

static __inline__ void Direction2D(VEC3 *out, const VEC3 *from, const VEC3 *to)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static __inline__ void SetLength2D(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367431640625e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void Update__18Expat_TurnToTargetf(Expat_TurnToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    TurnData *turn = self->machine->data;
    ExpatData *data = moby->data;
    VEC3 target;
    VEC3 dir;

    if (data->mode == 2) {
        target.x = data->pointX;
        target.z = data->pointZ;
        target.y = moby->pos.y;
    } else {
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    }
    Direction2D(&dir, &moby->pos, &target);
    SetLength2D(&dir, 1.0f);
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &turn->speed, &turn->angle, &dir, self->config->spring);
}
