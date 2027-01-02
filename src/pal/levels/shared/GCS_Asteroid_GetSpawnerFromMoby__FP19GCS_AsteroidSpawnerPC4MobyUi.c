/* GCS_Asteroid_GetSpawnerFromMoby__FP19GCS_AsteroidSpawnerPC4MobyUi -- 1188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fills an asteroid spawner from its moby: orthonormal axes, radius, period,
 * drift and spin speeds, and either a random or a configured orientation.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix43 {
    Vec3 row[4];
} Matrix43;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix4 {
    Vec4 row[4];
} Matrix4;

typedef struct GCS_AsteroidParams {
    float period;                   /* 0x00 */
    float speedMin;                 /* 0x04 */
    float speedMax;                 /* 0x08 */
    float spinMin;                  /* 0x0C */
    float spinMax;                  /* 0x10 */
    unsigned char randomAxis;       /* 0x14 */
    float angle;                    /* 0x18 */
    float yaw;                      /* 0x1C */
    float pitch;                    /* 0x20 */
} GCS_AsteroidParams;

typedef struct Moby {
    Matrix4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    GCS_AsteroidParams *params;     /* 0x54 */
} Moby;

typedef struct GCS_AsteroidSpawner {
    Matrix43 matrix;                /* 0x00 */
    float period;                   /* 0x30 */
    float speed;                    /* 0x34 */
    float spin;                     /* 0x38 */
    float angle;                    /* 0x3C */
    float radius;                   /* 0x40 */
    Vec3 axis;                      /* 0x44 */
} GCS_AsteroidSpawner;

#define PI 3.14159265f
#define DEG_TO_RAD 0.0174532925f
#define RAND_SCALE (1.0f / 2147483648.0f)

extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(Matrix43 *out, const Matrix4 *in);
extern float sqrtf(float x);
extern float cosf(float x);
extern float floorf(float x);
extern int rand(void);

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    float x = scale * v->x;
    float y = scale * v->y;
    float z = scale * v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = Length(v);
    float scale = 1.0f / length;

    Scale(v, v, scale);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / (2.0f * PI)) + 0.5f) * (2.0f * PI);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetDirection(Vec3 *out, float yaw, float pitch)
{
    float yawSin;
    float yawCos;
    float pitchSin;
    float pitchCos;

    SinCos(yaw, &yawSin, &yawCos);
    SinCos(pitch, &pitchSin, &pitchCos);
    Set(out, pitchCos * yawSin, -pitchSin, pitchCos * yawCos);
}

void GCS_Asteroid_GetSpawnerFromMoby__FP19GCS_AsteroidSpawnerPC4MobyUi(GCS_AsteroidSpawner *self, const Moby *moby,
                                                                    unsigned int seed)
{
    const GCS_AsteroidParams *params = moby->params;
    float speedRoll;
    float spinRoll;
    int i;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&self->matrix, &moby->matrix);
    for (i = 0; i < 3; i++) {
        Normalize(&self->matrix.row[i]);
    }
    self->radius = Length((const Vec3 *)&moby->matrix.row[2]);
    self->period = params->period <= 0.0f ? 1.0e30f : params->period;

    speedRoll = seed;
    spinRoll = rand();
    self->speed = Lerp(params->speedMin, params->speedMax, speedRoll * RAND_SCALE) * (1.0f / 25.0f);
    self->spin = Lerp(params->spinMin, params->spinMax, spinRoll * RAND_SCALE) * (DEG_TO_RAD / 25.0f);

    if (params->randomAxis) {
        float angleRoll = rand();
        float heightRoll = rand();
        float turnRoll = rand();
        float height = heightRoll * (2.0f * RAND_SCALE) - 1.0f;
        float turn = turnRoll * (2.0f * PI * RAND_SCALE) - PI;
        float sine;
        float cosine;
        float ring;

        self->angle = angleRoll * (2.0f * PI * RAND_SCALE) - PI;
        SinCos(turn, &sine, &cosine);
        ring = sqrtf(1.0f - height * height);
        Set(&self->axis, cosine * ring, sine * ring, height);
    } else {
        self->angle = params->angle * DEG_TO_RAD;
        SetDirection(&self->axis, WrapAngle(params->yaw * DEG_TO_RAD), WrapAngle(params->pitch * DEG_TO_RAD));
    }
}
