/* ZillaBot_UpdateRelocate__FP4Moby -- 1500 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the giant robot's move to another building: sink out of the current
 * pose, rise, travel along a curve to the new spot, then settle down on it and
 * damage the buildings nearby.
 */

typedef float MATRIX4[4][4];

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

typedef struct SpringParams SpringParams;

typedef struct MobyAnimState {
    char pad_00[0x10];
    float speed; /* 0x10 */
} MobyAnimState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    unsigned char phase; /* 0x46 */
    char pad_47;
    MobyAnimState *anim; /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    void *state; /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer; /* 0x70 */
} Moby;

typedef struct ZillaBotTarget {
    char pad_00[0x20];
    VEC4 pos; /* 0x20 */
} ZillaBotTarget;

typedef struct ZillaBotState {
    char pad_000[0x11C];
    float turnSpeed;         /* 0x11C */
    float heading;           /* 0x120 */
    VEC2 start;              /* 0x124 */
    VEC2 end;                /* 0x12C */
    VEC3 middle;             /* 0x134 */
    float baseHeight;        /* 0x140 */
    char pad_144[0x180 - 0x144];
    ZillaBotTarget *target;  /* 0x180 */
    char pad_184[0x19C - 0x184];
    unsigned char location;  /* 0x19C */
    unsigned char relocating; /* 0x19D */
    char pad_19E[0x1A7 - 0x19E];
    unsigned char nextMode;  /* 0x1A7 */
} ZillaBotState;

extern float D_L05_00203568;
extern float D_L05_00238E38[];
extern SpringParams D_L05_00238E40;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned anim, float blend, int a, int b, float start);
extern void ZillaBot_SetupRelocatePos__FP4Moby(Moby *self);
extern void ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(const VEC4 *point);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *m, float *speed, float *target, unsigned flags, const SpringParams *spring);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *speed, float *target, const VEC3 *point, const SpringParams *spring);
extern void func_L05_0D1C00(Moby *self, int mode);

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ float SmoothStep(float from, float to, float t)
{
    float tt;

    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return to;
    tt = t * t;
    return (to - from) * (-2.0f * tt * t + 3.0f * tt) + from;
}

static __inline__ void AdvanceTimer(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Advances the timer and eases the value; true once the timer is full. */
static __inline__ unsigned char EaseTo(float *value, float from, float to, float *timer, float step)
{
    unsigned char done;

    AdvanceTimer(timer, step);
    *value = SmoothStep(from, to, *timer);
    done = NearlyEqual(*timer, 1.0f);
    if (done)
        return 1;
    return 0;
}

/* Quadratic curve from a to c, pulled towards b; the time is passed by reference. */
static __inline__ void Curve(VEC2 *out, const VEC2 *a, const VEC2 *b, const VEC2 *c, const float *time)
{
    float t = *time;
    float s = 1.0f - t;
    float kb = s * (t + t);
    float ka = s * s;

    t *= t;
    out->x = a->x * ka + b->x * kb + c->x * t;
    out->z = a->z * ka + b->z * kb + c->z * t;
}

/* Places the robot on the curve between the two buildings. */
static __inline__ void MoveAlongPath(Moby *self, ZillaBotState *state)
{
    VEC2 pos;
    VEC2 middle;

    middle.x = state->middle.x;
    middle.z = state->middle.z;
    Curve(&pos, &state->start, &middle, &state->end, &self->timer);
    self->pos.x = pos.x;
    self->pos.z = pos.z;
}

static __inline__ void TurnToTarget(Moby *self, ZillaBotState *state)
{
    VEC4 target;

    CopyVec4(&target, &state->target->pos);
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams((MATRIX4 *)self, &state->turnSpeed, &state->heading, (VEC3 *)&target, &D_L05_00238E40);
}

void ZillaBot_UpdateRelocate__FP4Moby(Moby *self)
{
    ZillaBotState *state = (ZillaBotState *)self->state;

    if (self->phase == 0) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.6666667f) {
            self->timer = 0.0f;
            self->phase = 1;
        }
    } else if (self->phase == 1) {
        unsigned char sunk;

        state->relocating = 1;
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 0x1C && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
        self->pos.y += self->timer * -0.40930232f + 0.40930232f;
        sunk = NearlyEqual(self->timer, 1.0f);
        if (sunk) {
            self->timer = 0.0f;
            self->phase = 2;
            state->baseHeight = self->pos.y;
        } else {
            AdvanceTimer(&self->timer, 1.0f / (1.4333333f * 25.0f));
        }
    } else if (self->phase == 2) {
        state->relocating = 1;
        if (EaseTo(&self->pos.y, state->baseHeight, D_L05_00238E38[state->location] + 7.5f, &self->timer, 1.0f / (0.5f * 25.0f)))
            ZillaBot_SetupRelocatePos__FP4Moby(self);
    } else if (self->phase == 3) {
        state->relocating = 1;
        GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams((MATRIX4 *)self, &state->turnSpeed, &state->heading, 0, &D_L05_00238E40);
        MoveAlongPath(self, state);
        if (self->timer >= 0.8f) {
            self->pos.y += 2.0f * (1.0f / 25.0f);
            if (self->timer >= 1.0f) {
                if (state->nextMode == 9) {
                    func_L05_0D1C00(self, state->nextMode);
                } else {
                    self->phase = 4;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 15, 0.125f, 0, 1, 0.0f);
                    self->anim->speed = 0.5f;
                    self->timer = 0.0f;
                    state->baseHeight = self->pos.y;
                }
            }
            AdvanceTimer(&self->timer, D_L05_00203568 * 0.5f);
        } else {
            AdvanceTimer(&self->timer, D_L05_00203568);
        }
    } else if (self->phase == 4) {
        if (state->nextMode == 11)
            TurnToTarget(self, state);
        if (EaseTo(&self->pos.y, state->baseHeight, D_L05_00238E38[state->location], &self->timer, 0.02f))
            func_L05_0D1C00(self, state->nextMode);
        ZillaBot_DamageBuildingsNearPoint__FPC4VEC4((VEC4 *)&self->pos);
    }
}
