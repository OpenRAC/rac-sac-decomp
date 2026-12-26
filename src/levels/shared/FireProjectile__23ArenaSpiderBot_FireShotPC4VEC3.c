/* FireProjectile__23ArenaSpiderBot_FireShotPC4VEC3 -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a shot from a position: it keeps the heading of the enemy and takes its
 * slope from the direction to the aim point above the target's floor.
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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireShot {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireShot;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern Moby *ArenaSpiderbotShot_Fire__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *position, const VEC3 *direction);
extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Returns whether the vector was long enough to be normalized. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    length = sqrtf(len2);
    Scale(v, 1.0f / length, v);
    return 1;
}

void FireProjectile__23ArenaSpiderBot_FireShotPC4VEC3(FireShot *self, const VEC3 *position)
{
    Moby *moby = self->machine->moby;
    VEC3 forward;
    VEC3 direction;
    VEC3 target;
    VEC3 aim;

    Copy3(&forward, (const VEC3 *)&moby->matrix.forward);
    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &aim);
    Copy3(&target, ENEMYTARGET_GetTargetPos__FUi(0));
    GU_ClampToFloor__FP4VEC3fPfb(&target, 6.0f, 0, 1);
    Add(&target, &target, &aim);
    Subtract(&target, &target, ENEMYTARGET_GetTargetPos__FUi(0));
    Subtract(&direction, &target, position);
    if (Normalize(&forward) && Normalize(&direction)) {
        forward.y = direction.y;
        ArenaSpiderbotShot_Fire__FP4MobyPC4VEC3T1(moby, position, &forward);
    }
}
