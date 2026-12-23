/* GCSLANCER_StrafeRefreshConfig__FP27GCSLANCER_StrafeStateConfig -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the values that follow from the settings of a state: the random time
 * scale, the full range of the move, its length and the timing of its speed curve.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct GCSLANCER_StrafeStateConfig {
    float minTime;                          /* 0x00 */
    float maxTime;                          /* 0x04 */
    VEC3 halfRange;                         /* 0x08 */
    float maxSpeed;                         /* 0x14 */
    float maxAccel;                         /* 0x18 */
    char pad_1C[0xC];
    float timeScale;                        /* 0x28 */
    float distance;                         /* 0x2C */
    VEC3 range;                             /* 0x30 */
    float invDuration;                      /* 0x3C */
    float easeTime;                         /* 0x40 */
} GCSLANCER_StrafeStateConfig;

extern float sqrtf(float x);
extern void MU_FitSCurve__FPfT0fff(float *duration, float *ease, float distance, float speed, float accel);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void GCSLANCER_StrafeRefreshConfig__FP27GCSLANCER_StrafeStateConfig(GCSLANCER_StrafeStateConfig *config)
{
    VEC3 range;
    float duration;
    float ease;
    float distance;

    config->timeScale = (config->maxTime - config->minTime) * 4.656612873e-10f;
    Scale(&range, &config->halfRange, 2.0f);
    distance = Length(&range);
    MU_FitSCurve__FPfT0fff(&duration, &ease, distance, config->maxSpeed, config->maxAccel);
    config->distance = distance;
    config->range = range;
    config->invDuration = 1.0f / duration;
    config->easeTime = ease;
}
