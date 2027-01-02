/* Activate__21OperaAlienSmallLaunchP4VEC3 -- 336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters the launch state and works out the velocity that carries the alien to
 * the target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct LaunchData {
    VEC3 velocity;                          /* 0x00 */
    float gravity;                          /* 0x0C */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *data;                       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} State;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern float sqrtf(float x);

/* Makes a vector one unit long and returns the length it had. */
static __inline__ float Normalize2(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

void Activate__21OperaAlienSmallLaunchP4VEC3(State *self, VEC3 *target)
{
    Moby *moby = self->machine->moby;
    LaunchData *data;
    VEC2 direction;
    float distance;
    float time;

    SetActiveState__12StateMachineP5State(self->machine, self);
    data = self->machine->data;
    direction.x = target->x - moby->matrix.pos.x;
    direction.y = target->z - moby->matrix.pos.z;
    distance = Normalize2(&direction, &direction);
    time = distance / 40.0f;
    data->gravity = 2.0f * (target->y - moby->matrix.pos.y) / (time * time) * (1.0f / 25.0f) * (1.0f / 25.0f);
    data->velocity.x = direction.x * (40.0f * (1.0f / 25.0f));
    data->velocity.z = direction.y * (40.0f * (1.0f / 25.0f));
    data->velocity.y = 0.0f;
}
