/* CanActivate__21SensorDogState_Attack -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * True when the target is close enough to the dog for it to attack.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct SensorDogState {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} SensorDogState;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int CanActivate__21SensorDogState_Attack(SensorDogState *self)
{
    Moby *moby = self->machine->moby;
    VEC3 delta;

    Subtract(&delta, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    return LengthSquared(&delta) <= 1.25f;
}
