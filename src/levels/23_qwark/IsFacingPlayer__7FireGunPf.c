/* IsFacingPlayer__7FireGunPf -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the gun points at its target on the ground plane, and hands back
 * the cosine of the angle between them when the caller asks for it.
 */

typedef struct VEC2 {
    float x;
    float y;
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

typedef struct FireGunState {
    char pad_000[0x28];
    struct TriggerCollection *triggers; /* 0x028 */
    char pad_02C[0x8];
    unsigned int targetIndex; /* 0x034 */
    char pad_038[0xE4];
    float timeSinceFire; /* 0x11C */
} FireGunState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    struct FireGunParams *params; /* 0x54 */
    FireGunState *state; /* 0x58 */
} Moby;

typedef struct FireGunData {
    char pad_00[0x4];
    int phase; /* 0x04 */
    float timer; /* 0x08 */
} FireGunData;

typedef struct StateMachine {
    char pad_00[0xC];
    FireGunData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireGun {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireGun;

extern float sqrtf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

/* Scales a vector to unit length. */
static __inline__ void Normalize2(VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ float DotFlat(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

int IsFacingPlayer__7FireGunPf(FireGun *self, float *cosine)
{
    Moby *moby = self->machine->moby;
    const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(moby->state->targetIndex);
    VEC2 dir;
    float dot;

    dir.x = target->x - moby->matrix.pos.x;
    dir.y = target->z - moby->matrix.pos.z;
    Normalize2(&dir);
    dot = DotFlat(&dir, &moby->matrix.forward);
    if (cosine != 0) {
        *cosine = dot;
    }
    return dot >= 0.98f;
}
