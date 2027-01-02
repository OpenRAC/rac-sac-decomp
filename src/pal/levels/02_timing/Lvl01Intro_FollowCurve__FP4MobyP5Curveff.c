/* Lvl01Intro_FollowCurve__FP4MobyP5Curveff -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the intro camera one step along a curve. The speed is eased towards the wanted speed and
 * the allowed turn grows up to its limit; the camera is then turned towards the last point of the
 * curve by at most that angle. Returns whether the end of the curve was reached.
 *
 * As in the retail code, the limited cosine of the angle is stored back on the stack and never read
 * there, the absolute value of the angle is taken although an arc cosine is never negative, and a
 * camera that looks straight up or down leaves its flat direction unset, although it is read afterwards.
 */

typedef struct VEC2 {
    float x; /* 0x00 */
    float y; /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3]; /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Curve {
    int unk_00; /* 0x00 */
    VEC4 *points; /* 0x04 */
    char pad_08[0xC];
    unsigned short numPoints; /* 0x14 */
} Curve;

typedef struct IntroState {
    char pad_00[0x6C];
    VEC3 curveTarget; /* 0x6C: the point that moves along the curve, ahead of the camera */
    float speed; /* 0x78 */
    float acceleration; /* 0x7C */
    float turn; /* 0x80 */
    char pad_84[4];
    unsigned char curveIndex; /* 0x88 */
} IntroState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    IntroState *state; /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern float acosf(float x);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *position, VEC3 *target, const Curve *curve, unsigned char *index, float speed, float lookAhead, int forward, VEC3 *direction, float *progress, int snap);
extern int GU_IsPointToLeft__H2Z4VEC2Z4VEC2_PCX01PCX11_b(const VEC2 *direction, const VEC2 *point);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *a, const MATRIX3 *b);

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

static __inline__ void Flatten(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void NormalizeFlat(VEC2 *out, const VEC4 *in)
{
    float scale = in->x * in->x + in->z * in->z; /* the squared length first */

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(scale);
    out->x = scale * in->x;
    out->y = scale * in->z;
}

static __inline__ void Scale(VEC2 *out, const VEC2 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
}

static __inline__ void Normalize(VEC2 *out, const VEC2 *in)
{
    float one = 1.0f;
    float scale = in->x * in->x + in->y * in->y; /* the squared length first */
    float length;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(scale);
    scale = one / length;
    Scale(out, in, scale);
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC2 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->z;
}

static __inline__ float Dot(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float AngleBetween(const VEC2 *a, const VEC2 *b)
{
    float cosine = Dot(a, b);
    float low = -1.0f;
    float high = 1.0f;

    cosine = *Clamp(&cosine, &low, &high);
    return acosf(cosine);
}

int Lvl01Intro_FollowCurve__FP4MobyP5Curveff(Moby *self, Curve *curve, float speed, float maxTurn)
{
    IntroState *state = self->state;
    VEC2 end;
    VEC2 forward;
    VEC2 toEnd;
    MATRIX3 rotation;
    int arrived;
    float angle;

    SpringTo(&state->speed, &state->acceleration, speed, 3.0f * (1.0f / 25.0f), 0.98f);
    state->turn += 0.003f;
    if (state->turn > maxTurn) {
        state->turn = maxTurn;
    }
    arrived = GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&self->matrix.pos, &state->curveTarget, curve,
        &state->curveIndex, state->speed, 1.1f, 1, 0, 0, 1);
    Flatten(&end, &curve->points[curve->numPoints - 1]);
    NormalizeFlat(&forward, &self->matrix.forward);
    SubtractFlat(&toEnd, &end, &self->matrix.pos);
    Normalize(&toEnd, &toEnd);
    {
        float full = AngleBetween(&toEnd, &forward);
        float size = Abs(full);

        angle = full;
        if (size >= state->turn) {
            angle = state->turn;
        }
    }
    if (!GU_IsPointToLeft__H2Z4VEC2Z4VEC2_PCX01PCX11_b(&forward, &toEnd)) {
        angle = -angle;
    }
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const VEC3 *)&self->matrix.up, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    return arrived;
}
