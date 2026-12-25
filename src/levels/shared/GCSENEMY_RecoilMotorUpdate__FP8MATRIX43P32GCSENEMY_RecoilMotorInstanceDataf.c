/* GCSENEMY_RecoilMotorUpdate__FP8MATRIX43P32GCSENEMY_RecoilMotorInstanceDataf -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings a part of an enemy back after a recoil: advances the spring, turns the
 * part around the recoil axis and pushes it along the recoil direction, both
 * scaled by the given weight.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { VEC3 row[3]; VEC3 pos; } MATRIX43;
static __inline__ void Vec3ScaleBy(VEC3 *out, float s, const VEC3 *a) { out->x = s * a->x; out->y = s * a->y; out->z = s * a->z; }
typedef struct SpringCoeff { float xx, xv, vx, vv; } SpringCoeff;

typedef struct RecoilMotorConfig {
    float push;                     /* 0x00 */
    float angle;                    /* 0x04 */
    float field_08;
    float field_0C;
    SpringCoeff spring;             /* 0x10 */
} RecoilMotorConfig;

typedef struct RecoilMotor {
    const RecoilMotorConfig *config; /* 0x00 */
    float offset;                   /* 0x04 */
    float speed;                    /* 0x08 */
    VEC3 axis;                      /* 0x0C */
    VEC3 direction;                 /* 0x18 */
} RecoilMotor;

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);

static __inline__ void Transform(float *x, float *v, float xx, float xv, float vx, float vv)
{
    float nx = xx * *x + xv * *v;
    float nv = vx * *x + vv * *v;

    *x = nx;
    *v = nv;
}

static __inline__ void ApplySpring(float *x, float *v, const SpringCoeff *c)
{
    Transform(x, v, c->xx, c->xv, c->vx, c->vv);
}

static __inline__ float Wrap(float value, float low, float high)
{
    if (value < low)
        value = high - (low - value);
    else if (high < value)
        value = value - high + low;
    return value;
}

void GCSENEMY_RecoilMotorUpdate__FP8MATRIX43P32GCSENEMY_RecoilMotorInstanceDataf(MATRIX43 *mat, RecoilMotor *motor, float weight)
{
    const RecoilMotorConfig *config = motor->config;
    float amount, angle;

    ApplySpring(&motor->offset, &motor->speed, &config->spring);
    amount = motor->offset * weight;
    angle = Wrap(config->angle * amount, -3.1415927f, 3.1415927f);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f((MATRIX3 *)mat, &motor->axis, angle);
    Vec3ScaleBy(&mat->pos, config->push * amount, &motor->direction);
}
