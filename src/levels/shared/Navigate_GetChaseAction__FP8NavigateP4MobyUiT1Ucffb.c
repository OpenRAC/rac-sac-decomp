/* Navigate_GetChaseAction__FP8NavigateP4MobyUiT1Ucffb -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decides what a chaser does next, 0, 1 or 2, from its controller, whether it faces the
 * target and how near the target is. Without a controller the target itself is followed.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct Navigate {
    VEC2 target; /* 0x00 */
    float turnOffset; /* 0x08 */
    float turnSpeed; /* 0x0C */
    struct Trigger *trigger; /* 0x10 */
    struct Curve *curve; /* 0x14 */
    struct Moby *avoid; /* 0x18 */
    float speed; /* 0x1C */
    float acceleration; /* 0x20 */
    char pad_24[0x4];
    const struct NavigateVTable *vtable; /* 0x28 */
    void *userData; /* 0x2C */
    unsigned char unk_30; /* 0x30 */
    unsigned char mode; /* 0x31 */
} Navigate;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int index);
extern int ChasePosController_UpdateChase__FP4MobyUc(Moby *controller, unsigned char index);

static __inline__ void SubtractFlat(VEC2 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float Length2(const VEC2 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ void Scale2(VEC2 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

unsigned int Navigate_GetChaseAction__FP8NavigateP4MobyUiT1Ucffb(Navigate *self, Moby *moby, unsigned int target, Moby *controller, unsigned char index, float minFacing, float range, int usePosController)
{
    VEC3 targetPos;
    VEC2 direction;
    float distance;
    int facing;
    unsigned int action;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(target, &targetPos);
    SubtractFlat(&direction, &targetPos, &moby->matrix.pos);
    distance = Length2(&direction);
    Scale2(&direction, 1.0f / distance);
    facing = direction.x * moby->matrix.forward.x + direction.z * moby->matrix.forward.z >= minFacing;
    action = 2;
    if (controller != 0) {
        if (!usePosController) {
            action = EnemyController_UpdateChase__FP4MobyUi(controller, index);
        } else {
            action = ChasePosController_UpdateChase__FP4MobyUc(controller, index);
        }
        if (action < 2) {
            return 0;
        }
        if (!facing) {
            return 0;
        }
    } else {
        VEC3 pos;

        ENEMYTARGET_GetTargetPos__FUiP4VEC3(target, &pos);
        self->target.x = pos.x;
        self->target.z = pos.z;
    }
    if (distance <= range && facing) {
        return 2;
    }
    return action != 2;
}
