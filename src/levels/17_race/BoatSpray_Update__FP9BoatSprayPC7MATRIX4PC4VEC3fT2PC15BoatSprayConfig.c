/* BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig -- 1120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the spray behind a boat. The speed of the boat sets the opening, the size
 * and the reach of the cone, and the cone is laid out along the axes of the boat.
 * The clamped speed ratio is written back to its variable, a store that is never
 * read again, as in the retail code.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct GENPAR_BoatSprayConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                     /* 0x00 */
    VEC3 axisY;                     /* 0x0C */
    VEC3 axisZ;                     /* 0x18 */
    VEC3 apex;                      /* 0x24 */
    float angle;                    /* 0x30 */
    float minDistance;              /* 0x34 */
    float maxDistance;              /* 0x38 */
    float minTurn;                  /* 0x3C */
    float maxTurn;                  /* 0x40 */
    float distanceScale;            /* 0x44 */
    float spreadScale;              /* 0x48 */
    float turnScale;                /* 0x4C */
} GENPAR_ConeVolume;

typedef struct GENPAR_BoatSprayEmitter {
    const struct GENPAR_BoatSprayConfig *config; /* 0x00 */
    const GENPAR_ConeVolume *volume; /* 0x04 */
    const VEC3 *velocity;           /* 0x08 */
} GENPAR_BoatSprayEmitter;

typedef struct BoatSpray {
    float accumulator;              /* 0x00 */
} BoatSpray;

typedef struct BoatSprayConfig {
    float maxSpeed;                 /* 0x00 */
    float minSpeed;                 /* 0x04 */
    float rate;                     /* 0x08 */
    float minAngle;                 /* 0x0C */
    float maxAngle;                 /* 0x10 */
    float minDistance;              /* 0x14 */
    float maxDistance;              /* 0x18 */
    float velocityScale;            /* 0x1C */
    const struct GENPAR_BoatSprayConfig *particles; /* 0x20 */
} BoatSprayConfig;

extern int D_L17_001FABAC;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern void GENPAR_BoatSprayEmit__FiPC22GENPAR_BoatSprayConfigPC17GENPAR_ConeVolumePC4VEC3iff(
    int system, const struct GENPAR_BoatSprayConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity,
    int wanted, float time, float timeStep);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float ClampFloat(float value, float low, float high)
{
    return *Clamp(&value, &low, &high);
}

static __inline__ float Clamp01(float value)
{
    float low = 0.0f;
    float high = 1.0f;

    value = *Clamp(&value, &low, &high);
    return value;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *v, const VEC3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Sets the limits of a cone and the factors that turn rand() into a value between them. */
static __inline__ void SetLimits(GENPAR_ConeVolume *volume, float minDistance, float maxDistance, float minTurn, float maxTurn)
{
    volume->minDistance = minDistance;
    volume->maxDistance = maxDistance;
    volume->minTurn = minTurn;
    volume->maxTurn = maxTurn;
    volume->distanceScale = (volume->maxDistance - volume->minDistance) * (1.0f / 2147483648.0f);
    volume->spreadScale = volume->angle * (1.0f / 2147483648.0f);
    volume->turnScale = (volume->maxTurn - volume->minTurn) * (1.0f / 2147483648.0f);
}

/* Emits the particles that are due in this frame, spread evenly over it. */
static __inline__ void EmitContinuous(int system, const GENPAR_BoatSprayEmitter *emitter, float *accumulator, float rate)
{
    float interval;
    float start;
    float total;
    float whole;

    interval = rate != 0.0f ? 1.0f / rate : 0.0f;
    start = *accumulator;
    total = start + rate;
    whole = floorf(total);
    if (whole > 0.0f) {
        GENPAR_BoatSprayEmit__FiPC22GENPAR_BoatSprayConfigPC17GENPAR_ConeVolumePC4VEC3iff(
            system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - start) * interval, interval);
        *accumulator = total - whole;
    } else {
        *accumulator = total;
    }
}

void BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(
    BoatSpray *self, const MATRIX4 *matrix, const VEC3 *velocity, float speed, const VEC3 *offset,
    const BoatSprayConfig *config)
{
    GENPAR_ConeVolume volume;
    GENPAR_BoatSprayEmitter emitter;
    VEC3 sprayVelocity;
    float t;
    float angle;
    float cosine;
    float sine;
    float scale;
    float inverse;

    t = Clamp01((speed - config->minSpeed) / (config->maxSpeed - config->minSpeed));
    Copy(&volume.axisX, (const VEC3 *)&matrix->row[0]);
    volume.angle = (config->maxAngle - config->minAngle) * t + config->minAngle;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&volume.apex, matrix, offset);
    Subtract(&volume.apex, velocity);
    angle = volume.angle;
    cosine = cosf(angle);
    sine = SinFromCos(angle, cosine);
    Scale(&volume.axisZ, (const VEC3 *)&matrix->row[2], -cosine);
    AddScaled(&volume.axisZ, (const VEC3 *)&matrix->row[1], sine);
    Cross(&volume.axisY, &volume.axisZ, &volume.axisX);
    scale = ClampFloat(speed / config->maxSpeed, 0.001f, 1.0f) * 0.5f + 0.5f;
    inverse = 1.0f / scale;
    ScaleBy(&volume.axisX, scale);
    ScaleBy(&volume.axisY, scale);
    ScaleBy(&volume.axisZ, scale);
    SetLimits(&volume, config->minDistance * inverse, config->maxDistance * inverse, -3.14159274f, 3.14159274f);
    emitter.config = config->particles;
    emitter.volume = &volume;
    Scale(&sprayVelocity, velocity, config->velocityScale);
    emitter.velocity = &sprayVelocity;
    EmitContinuous(D_L17_001FABAC, &emitter, &self->accumulator, config->rate);
}
