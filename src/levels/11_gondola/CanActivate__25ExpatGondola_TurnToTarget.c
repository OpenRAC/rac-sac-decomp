/* CanActivate__25ExpatGondola_TurnToTarget -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the expat turn when it does not face the target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_TurnToTarget {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_TurnToTarget;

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

int CanActivate__25ExpatGondola_TurnToTarget(ExpatGondola_TurnToTarget *self)
{
    Moby *moby = self->machine->moby;
    VEC3 target;
    VEC3 dir;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    Direction2D(&dir, &moby->pos, &target);
    SetLength2D(&dir, 1.0f);
    if (dir.x * moby->forward.x + dir.z * moby->forward.z >= 0.95f)
        return 0;
    return 1;
}
