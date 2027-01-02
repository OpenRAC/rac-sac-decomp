/* JackHat_Move__FP4MobyPC4VEC3T1b -- 1320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the thrown hat to a new position: it banks into the turn, eases its
 * orientation towards the direction of flight and spins about its own axis.
 * The end of its ribbon trail follows.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef VEC4 QUAT;

typedef struct {
    VEC3 right;   /* 0x00 */
    VEC3 up;      /* 0x0C */
    VEC3 forward; /* 0x18 */
} MATRIX3;

typedef struct {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

typedef struct {
    VEC3 pos;    /* 0x00 */
    VEC3 side;   /* 0x0C */
    float alpha; /* 0x18 */
    int unk_1C;
} RIBBON_LinearPoint;

typedef struct {
    char pad_00[0x38];
    RIBBON_LinearGroup ribbon; /* 0x38 */
    char pad_54[0xC];
    float spin;                /* 0x60 */
    char pad_64[8];
    float turnSpeed[3];        /* 0x6C */
    VEC3 velocity;             /* 0x78 */
    QUAT rotation;             /* 0x84 */
} JackHatState;

typedef struct {
    MATRIX4 matrix;      /* 0x00 */
    char pad_40[0x18];
    JackHatState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern float cosf(float x);
extern float sqrtf(float x);
extern int VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const VEC3 *a, const VEC3 *b, const VEC3 *c);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *out, const QUAT *q);
extern void LeftMulRotateAxisYInternal__FP4VEC3T0PC4VEC3T2ff(VEC3 *outRight, VEC3 *outForward, const VEC3 *right, const VEC3 *forward, float s, float c);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point, float time, int restart);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = Sqrt(lengthSq);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* out = s * a + b * t */
static __inline__ void Combine(VEC3 *out, float s, const VEC3 *a, const VEC3 *b, float t)
{
    float ax = s * a->x;
    float ay = s * a->y;
    float az = s * a->z;
    float bx = b->x * t;
    float by = b->y * t;
    float bz = b->z * t;

    out->x = ax + bx;
    out->y = ay + by;
    out->z = az + bz;
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ unsigned char IsOrthonormal(const MATRIX3 *m)
{
    return VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(&m->right, &m->up, &m->forward);
}

static __inline__ const VEC3 *Up(const MATRIX3 *m)
{
    return &m->up;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* sine of an angle in -pi..pi whose cosine is known */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = SinFromCos(angle, *c);
}

/* height of the cross product: which way b turns from a */
static __inline__ float CrossY(const VEC3 *a, const VEC3 *b)
{
    return a->z * b->x - a->x * b->z;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f) {
        angle -= 6.28318548f;
    } else if (angle < -3.14159274f) {
        angle += 6.28318548f;
    }
    return angle;
}

void JackHat_Move__FP4MobyPC4VEC3T1b(Moby *self, const VEC3 *pos, const VEC3 *velocity, int restart)
{
    JackHatState *state = self->state;
    MATRIX3 basis;
    MATRIX3 target;
    VEC3 right;
    VEC3 up;
    QUAT rotation;
    RIBBON_LinearPoint point;
    float turn;
    float one;
    float bank;
    float s;
    float c;
    int turnsLeft;

    Copy((VEC3 *)&self->matrix.pos, pos);

    turnsLeft = CrossY(&state->velocity, velocity) > 0.0f;
    one = 1.0f;
    turn = (1.0f - Dot(&state->velocity, velocity)) / (1.0f - 0.99f);
    bank = *Min(&turn, &one) * 1.04719758f;
    if (!turnsLeft) {
        bank = -bank;
    }
    SinCos(bank, &s, &c);

    Cross(&right, &G_UpVector, velocity);
    Normalize(&right);
    Cross(&up, velocity, &right);
    Combine(&target.up, s, &right, &up, c);
    Combine(&target.right, c, &right, &up, -s);
    Copy(&target.forward, velocity);

    SetIdentity(&rotation);
    if (IsOrthonormal(&target)) {
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&rotation, &target);
        MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->rotation, state->turnSpeed, &rotation, 15.0f * (1.0f / 25.0f), 0.606530666f);
        Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&basis, &state->rotation);
        Copy(&state->velocity, &basis.forward);

        state->spin = WrapAngle(state->spin + 1.5f * 6.28318548f * (1.0f / 25.0f));
        SinCos(state->spin, &s, &c);
        LeftMulRotateAxisYInternal__FP4VEC3T0PC4VEC3T2ff((VEC3 *)&self->matrix.right, (VEC3 *)&self->matrix.forward, &basis.right, &basis.forward, s, c);
        Copy((VEC3 *)&self->matrix.up, Up(&basis));
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 3.0f, 3.0f, 3.0f);
    }

    Copy(&point.pos, (VEC3 *)&self->matrix.pos);
    point.alpha = 1.0f;
    Copy(&point.side, &basis.right);
    point.unk_1C = 0;
    RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->ribbon, &point, 0.1f, restart);
}
