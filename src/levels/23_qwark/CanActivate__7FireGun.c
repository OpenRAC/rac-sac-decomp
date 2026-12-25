/* CanActivate__7FireGun -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the gun fire while its target is inside the trigger volume, once five
 * seconds have passed since the last shot or when the target is over eight units away.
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

typedef struct FireGunState {
    char pad_000[0x28];
    struct Moby *triggers; /* 0x028 */
    char pad_02C[0x8];
    unsigned int targetIndex; /* 0x034 */
    char pad_038[0xE4];
    float timeSinceFire; /* 0x11C */
} FireGunState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    FireGunState *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireGun {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireGun;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *triggers, const VEC3 *pos);

static __inline__ float DistanceSquaredFlat(const VEC3 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsTargetFar(const Moby *moby, unsigned int index)
{
    return DistanceSquaredFlat(ENEMYTARGET_GetTargetPos__FUi(index), &moby->matrix.pos) > 64.0f;
}

int CanActivate__7FireGun(FireGun *self)
{
    FireGunState *state = self->machine->moby->state;

    if (!TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(state->triggers, ENEMYTARGET_GetTargetPos__FUi(state->targetIndex))) {
        return 0;
    }
    if (state->timeSinceFire >= 5.0f) {
        return 1;
    }
    return IsTargetFar(self->machine->moby, state->targetIndex);
}
