/* ArenaSpiderbotShot_InitOrbitPart__FP9OrbitPart -- 876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives an orbiting part of a shot a random orbit plane, a random starting
 * angle and a random turning step. As in the retail code, the cross product is written
 * over one of its own inputs, so its later components use the new values.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct OrbitPart {
    VEC3 axisA; /* 0x00 */
    VEC3 axisB; /* 0x0C */
    float sine; /* 0x18 */
    float cosine; /* 0x1C */
    float stepSine; /* 0x20 */
    float stepCosine; /* 0x24 */
} OrbitPart;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float SineCosine(float angle, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *cosine = c;
    return s;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float t;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    s = SineCosine(angle, &c);
    t = sqrtf(1.0f - out->z * out->z);
    out->x = c * t;
    out->y = s * t;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScalar(VEC3 *out, const VEC3 *v, float n)
{
    Set(out, v->x + n, v->y + n, v->z + n);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ float RandomRange(float from, float to)
{
    float range = to - from;

    return rand() * 4.65661287e-10f * range + from;
}

void ArenaSpiderbotShot_InitOrbitPart__FP9OrbitPart(OrbitPart *self)
{
    RandomDirection(&self->axisA);
    AddScalar(&self->axisB, &self->axisA, 0.330000013f);
    Cross(&self->axisB, &self->axisA, &self->axisB);
    Normalize(&self->axisB);
    self->sine = SineCosine(RandomRange(-3.14159274f, 3.14159274f), &self->cosine);
    self->stepSine = SineCosine(RandomRange(1.04719758f, 0.785398185f), &self->stepCosine);
}
