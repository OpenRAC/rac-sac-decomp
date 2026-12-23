/* Begin__12Piggy_Wander -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point four to six units around the home position as the next
 * wander target and a random time to spend walking there.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct PiggyState {
    char pad_00[0x20];
    MATRIX3 basis; /* 0x20 */
} PiggyState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    PiggyState *state; /* 0x58 */
} Moby;

typedef struct PiggyContext {
    VEC3 target; /* 0x00 */
} PiggyContext;

typedef struct StateMachine {
    char pad_00[0xC];
    PiggyContext *context; /* 0x0C */
    Moby *moby;            /* 0x10 */
} StateMachine;

typedef struct Piggy_Wander {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
    char pad_08[8];
    float time; /* 0x10 */
} Piggy_Wander;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(VEC3 *out, const MATRIX3 *m, const VEC2 *v);

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    return low + RandomUnit() * (high - low);
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void Begin__12Piggy_Wander(Piggy_Wander *self)
{
    Moby *moby = self->machine->moby;
    PiggyContext *context = self->machine->context;
    PiggyState *state = moby->state;
    VEC2 offset;
    float angle;
    float radius;

    angle = RandomUnit() * 2.0f * 3.14159265f;
    offset.x = cosf(angle);
    offset.y = sinf(angle);
    radius = RandomRange(4.0f, 6.0f);
    offset.x *= radius;
    offset.y *= radius;
    VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(&context->target, &state->basis, &offset);
    Add(&context->target, &context->target, &moby->pos);
    self->time = RandomRange(1.5f, 2.5f);
}
