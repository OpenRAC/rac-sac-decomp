/* CanActivate__18Expat_TurnToTarget -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets an alerted enemy turn when it does not face the target, or the place where
 * it noticed something.
 * As in the original code, the height of that place is stored but never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ExpatData {
    char pad_00[0x28];
    float alertX;                   /* 0x28 */
    float alertZ;                   /* 0x2C */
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

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct TurnToTargetConfig {
    int unk_00;
    float minCosine;                /* 0x04 */
} TurnToTargetConfig;

typedef struct Expat_TurnToTarget {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    const TurnToTargetConfig *config; /* 0x0C */
} Expat_TurnToTarget;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);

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

int CanActivate__18Expat_TurnToTarget(Expat_TurnToTarget *self)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;
    VEC3 target;
    VEC3 dir;

    if (data->mode < 2)
        return 0;
    if (data->mode == 2) {
        target.x = data->alertX;
        target.z = data->alertZ;
        target.y = moby->pos.y;
    } else {
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    }
    Direction2D(&dir, &moby->pos, &target);
    SetLength2D(&dir, 1.0f);
    if (dir.x * moby->forward.x + dir.z * moby->forward.z >= self->config->minCosine)
        return 0;
    return 1;
}
