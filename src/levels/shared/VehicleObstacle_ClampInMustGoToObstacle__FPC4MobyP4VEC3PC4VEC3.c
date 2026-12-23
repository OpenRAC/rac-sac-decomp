/* VehicleObstacle_ClampInMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a vehicle that enters a must-go-to obstacle inside its lane: the position
 * is moved sideways toward the lane when it is too far from its middle. Returns 1
 * when the position was changed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FlatVec {
    float x, z;
} FlatVec;

typedef struct Lane {
    FlatVec normal;                         /* 0x00 */
    float halfWidth;                        /* 0x08 */
} Lane;

typedef struct Trigger {
    char pad_00[0x34];
    VEC3 pos;                               /* 0x34 */
} Trigger;

typedef struct VehicleObstacleState {
    char pad_00[0x10];
    Trigger trigger;                        /* 0x10 */
    char pad_50[0x174];
    Lane across;                            /* 0x1C4 */
    Lane along;                             /* 0x1D0 */
} VehicleObstacleState;

typedef struct Moby {
    char pad_00[0x58];
    VehicleObstacleState *state;            /* 0x58 */
} Moby;

extern float fabsf(float x);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

static __inline__ float Dot(const FlatVec *a, const FlatVec *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void FlatSub(FlatVec *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ int IsAhead(const FlatVec *v, const VEC3 *direction)
{
    if (!(v->x * direction->x + v->z * direction->z > 0.0f))
        return 0;
    return 1;
}

static __inline__ int IsAlong(const VehicleObstacleState *state, const FlatVec *v)
{
    if (!(fabsf(v->x * state->along.normal.x + v->z * state->along.normal.z) < state->along.halfWidth))
        return 0;
    return 1;
}

static __inline__ void Push(VEC3 *pos, const FlatVec *normal, float amount)
{
    pos->x += normal->x * amount;
    pos->z = pos->z + normal->z * amount + 3.0f;
}

int VehicleObstacle_ClampInMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *self, VEC3 *pos, const VEC3 *direction)
{
    VehicleObstacleState *state = self->state;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(&state->trigger, pos)) {
        FlatVec toCenter;

        FlatSub(&toCenter, &state->trigger.pos, pos);
        if (IsAhead(&toCenter, direction) || IsAlong(state, &toCenter)) {
            const FlatVec *normal = &state->across.normal;
            float distance = Dot(normal, &toCenter);

            if (distance > state->across.halfWidth) {
                Push(pos, normal, distance - state->across.halfWidth);
                return 1;
            }
            if (distance < -state->across.halfWidth) {
                Push(pos, normal, distance + state->across.halfWidth);
                return 1;
            }
        }
    }
    return 0;
}
