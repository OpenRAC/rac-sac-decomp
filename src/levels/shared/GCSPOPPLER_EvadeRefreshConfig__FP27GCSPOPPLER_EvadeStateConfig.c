/* GCSPOPPLER_EvadeRefreshConfig__FP27GCSPOPPLER_EvadeStateConfig -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the values the evade move uses from the edited ones: the vector it
 * covers with its length, the timing of its speed curve and the roll angle.
 */

/* The scale that takes a random integer to [0, 1]. */
#define RAND_SCALE 4.656612873077393e-10f

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSPOPPLER_EvadeStateConfig {
    float minDelay;                 /* 0x00 */
    float maxDelay;                 /* 0x04 */
    VEC3 extent;                    /* 0x08 */
    float speed;                    /* 0x14 */
    float acceleration;             /* 0x18 */
    float turns;                    /* 0x1C */
    char pad_20[0x8];
    float delayScale;               /* 0x28 */
    float distance;                 /* 0x2C */
    VEC3 move;                      /* 0x30 */
    float rate;                     /* 0x3C */
    float blend;                    /* 0x40 */
    float rollAngle;                /* 0x44 */
} GCSPOPPLER_EvadeStateConfig;

extern float sqrtf(float x);
extern void MU_FitSCurve__FPfT0fff(float *time, float *blend, float distance, float speed, float acceleration);

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ float LengthVec3(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Sign(float x)
{
    return x < 0.0f ? -1.0f : 1.0f;
}

void GCSPOPPLER_EvadeRefreshConfig__FP27GCSPOPPLER_EvadeStateConfig(GCSPOPPLER_EvadeStateConfig *config)
{
    VEC3 move;
    float time;
    float blend;
    float distance;
    float rate;
    float rollAngle;

    config->delayScale = (config->maxDelay - config->minDelay) * RAND_SCALE;
    ScaleVec3(&move, &config->extent, 2.0f);
    distance = LengthVec3(&move);
    MU_FitSCurve__FPfT0fff(&time, &blend, distance, config->speed, config->acceleration);
    rate = 1.0f / time;
    rollAngle = Sign(move.x) * -6.2831855f * config->turns;
    config->distance = distance;
    config->move = move;
    config->rate = rate;
    config->blend = blend;
    config->rollAngle = rollAngle;
}
