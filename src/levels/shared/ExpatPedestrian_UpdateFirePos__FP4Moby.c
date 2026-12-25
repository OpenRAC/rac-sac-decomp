/* ExpatPedestrian_UpdateFirePos__FP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out where the pedestrian aims: at the vehicle of the player, moved sideways by
 * the spread of the gun. The step between two shots is kept, its second component
 * raised by 4.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PedestrianState {
    char pad_00[0x10];
    VEC3 target;                    /* 0x10 */
    VEC2 step;                      /* 0x1C */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    PedestrianState *state;         /* 0x58 */
} Moby;

typedef struct FireShoulderInfo {
    char pad_00[0x54];
    float spread;                   /* 0x54 */
} FireShoulderInfo;

extern Moby *g_cvPMoby;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern const FireShoulderInfo *ExpatShared_GetFireShoulderInfo__Fv(void);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength2D(VEC2 *out, const VEC3 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->z * v->z);

    out->x = scale * v->x;
    out->y = scale * v->z;
}

static __inline__ void StepBack(VEC3 *pos, const VEC2 *step)
{
    pos->x -= step->x;
    pos->z -= step->y;
}

void ExpatPedestrian_UpdateFirePos__FP4Moby(Moby *self)
{
    PedestrianState *state = self->state;
    VEC3 dir;
    VEC3 side;

    Copy(&state->target, &g_cvPMoby->pos);
    Subtract(&dir, &state->target, &self->pos);
    Cross(&side, &dir, &G_UpVector);
    SetLength2D(&state->step, &side, ExpatShared_GetFireShoulderInfo__Fv()->spread);
    state->step.y += 4.0f;
    StepBack(&state->target, &state->step);
}
