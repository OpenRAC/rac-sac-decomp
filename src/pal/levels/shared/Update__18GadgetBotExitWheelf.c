/* Update__18GadgetBotExitWheelf -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Eases the bot three quarters of a metre away from the wheel in half a second
 * while it turns to face the way it goes.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct ExitWheelData {
    float time;                     /* 0x00 */
    VEC2 direction;                 /* 0x04 */
    VEC2 start;                     /* 0x0C */
    VEC2 turnSpeed;                 /* 0x14 */
} ExitWheelData;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct SpringParams SpringParams;

extern SpringParams D_L04_002CCCF4;

extern void GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(
    Moby *matrix, VEC2 *speed, const VEC2 *direction, const SpringParams *params);
extern void MOBY_Moved__FP4Moby(Moby *moby);

/* Eases from a to b, slow at both ends. */
static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ void AddScaled(VEC2 *out, const VEC2 *a, const VEC2 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
}

static __inline__ void SmoothStepXZ(VEC4 *out, const VEC2 *a, const VEC2 *b, float t)
{
    out->x = SmoothStep(&a->x, &b->x, t);
    out->z = SmoothStep(&a->y, &b->y, t);
}

void Update__18GadgetBotExitWheelf(State *self, float dt)
{
    ExitWheelData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    VEC2 target;

    data->time += 1.0f / (0.5f * 25.0f);
    if (data->time > 1.0f)
        data->time = 1.0f;

    AddScaled(&target, &data->start, &data->direction, 0.75f);
    SmoothStepXZ(&moby->pos, &data->start, &target, data->time);
    GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(moby, &data->turnSpeed,
                                                                 &data->direction, &D_L04_002CCCF4);
    MOBY_Moved__FP4Moby(moby);
}
