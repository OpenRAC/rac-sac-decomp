/* RynoRocket_TrackTarget__FP4Mobyf -- 1464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns a rocket toward its target by at most the step of its rate, dropping a
 * target that is gone or more than a quarter turn away; without a target it
 * rolls at random. Then it recomputes the flight direction.
 * The retail code multiplies the pitch limit by zero, and resets the position
 * just before restoring the saved one; it also adds a lower limit of zero to the
 * random number of the roll. All three are kept.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1A4660.c.
 */

extern int rand(void);
extern float sqrtf(float x);
extern float atan2f(float y, float x);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Moby Moby;

typedef struct Matrix {
    Vec4 rows[4];
} Matrix;

typedef struct Aim {
    char pad00[4];
    Moby *target;
    int rate;
    Vec3 direction;
    char pad18[4];
    signed char roll;
    char pad1D[7];
    float pitch;
    float yaw;
} Aim;

struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[0x18];
    Aim *aim;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Vec3 D_L03_002D2D68;
extern float D_L03_002D80D0[];

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(Moby *moby, Vec3 *out, int follow, int drift);
extern void VEC_ConstructRotZMat4__FP7MATRIX4f(Matrix *out, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(Moby *out, Matrix *a, Moby *b);
extern void VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(Moby *moby, float yaw, float pitch);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, Moby *moby, Vec3 *v);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ void Copy4(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ void Set4(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void Move(Vec3 *v, Vec4 *b)
{
    v->x -= b->x;
    v->y -= b->y;
    v->z -= b->z;
}

#define LIFETIME 30.0f

#define WRAP_ANGLE(angle)           \
    {                               \
        if ((angle) > 3.1415927f)   \
            (angle) -= 6.2831855f;  \
        if ((angle) < -3.1415927f)  \
            (angle) += 6.2831855f;  \
    }

static __inline__ float *Clamp(float *value, float *low, float *high)
{
    if (*value < *low)
        return low;
    if (*value > *high)
        return high;
    return value;
}

static __inline__ float RandRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(s < 9.5367431640625e-07f)) {
        inv = 1.0f / Sqrt(s);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void RynoRocket_TrackTarget__FP4Mobyf(Moby *self, float dt)
{
    Vec4 pos;
    Aim *aim = self->aim;
    Vec3 v;

    Copy4(&pos, &self->pos);
    if (aim->target != 0) {
        if (aim->target->flags & 6)
            aim->target = 0;
        if (aim->target != 0) {
            float delta;

            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(aim->target, &v, 0, 0);
            Move(&v, &self->pos);
            delta = atan2f(v.x, v.z) - aim->yaw;
            WRAP_ANGLE(delta);
            if (delta > 1.5707964f || delta < -1.5707964f) {
                aim->target = 0;
            } else {
                float limit = D_L03_002D80D0[aim->rate];
                float low = -limit;
                float low2;

                delta = *Clamp(&delta, &low, &limit);
                aim->yaw += delta;
                WRAP_ANGLE(aim->yaw);
                delta = atan2f(-v.y, sqrtf(Square(v.x) + Square(v.z))) - aim->pitch;
                WRAP_ANGLE(delta);
                limit *= 0.0f;
                low2 = -limit;
                delta = *Clamp(&delta, &low2, &limit);
                aim->pitch += delta;
                WRAP_ANGLE(aim->pitch);
                VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(self, aim->yaw, aim->pitch);
                Set4(&self->pos, 0.0f, 0.0f, 0.0f, 1.0f);
                Copy4(&self->pos, &pos);
            }
        }
    }
    v = D_L03_002D2D68;
    if (aim->target == 0 && self->timer > LIFETIME * 0.1f) {
        Matrix roll;
        float angle;
        float left = (LIFETIME - self->timer) / LIFETIME;

        angle = RandRange(0.0f, 1.0f) * left * (float)aim->roll;
        VEC_ConstructRotZMat4__FP7MATRIX4f(&roll, angle);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(self, &roll, self);
        v.x = 0.0f;
        v.y = 0.1f;
        v.z = 0.9f;
    }
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&aim->direction, self, &v);
    Normalize(&aim->direction);
}
