/* CubicLaser_Emit__FP16CubicLaserTroupePC4VEC2T1i -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a number of laser particles, each on a cubic from one point to another
 * with random speed, drift, start offset and spin.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct Cubic2D { VEC2 coeff[4]; } Cubic2D;

typedef struct CubicLaserConfig {
    char pad_00[0x08];
    float widthMin;             /* 0x08 */
    float widthMax;             /* 0x0C */
    char pad_10[0x04];
    float startScale;           /* 0x14 */
    float endScale;             /* 0x18 */
    float driftMin;             /* 0x1C */
    float driftMax;             /* 0x20 */
    float speedMin;             /* 0x24 */
    float speedMax;             /* 0x28 */
    float spinMin;              /* 0x2C */
    float spinMax;              /* 0x30 */
} CubicLaserConfig;

typedef struct CubicLaserTroupe {
    char pad_00[0x1C];
    CubicLaserConfig *config;   /* 0x1C */
} CubicLaserTroupe;

typedef struct CubicLaserActor {
    Cubic2D path;               /* 0x00 */
    float time;                 /* 0x20 */
    float speed;                /* 0x24 */
    float width;                /* 0x28 */
    VEC2 drift;                 /* 0x2C */
    float spinSin;              /* 0x34 */
    float spinCos;              /* 0x38 */
} CubicLaserActor;

extern const VEC2 D_L05_002392D0;
extern const VEC2 D_L05_002392D8;
extern CubicLaserActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, CubicLaserTroupe *troupe, int count);
extern void MU_CalcHermiteCubic__FP7Cubic2DPC4VEC2N31(Cubic2D *out, const VEC2 *p0, const VEC2 *v0, const VEC2 *p1, const VEC2 *v1);
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.6566128730773926e-10f);
}

static __inline__ void Scale(VEC2 *out, float s, const VEC2 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
}

static __inline__ void ScaleBy(VEC2 *v, float s)
{
    v->x *= s;
    v->y *= s;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    *s = sine;
    *c = cosine;
}

void CubicLaser_Emit__FP16CubicLaserTroupePC4VEC2T1i(CubicLaserTroupe *self, const VEC2 *start, const VEC2 *end, int count)
{
    CubicLaserConfig *config = self->config;

    while (count > 0) {
        int emitted;
        CubicLaserActor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, self, count);
        int i;

        if (emitted == 0) {
            return;
        }
        count -= emitted;
        for (i = 0; i < emitted; i++, actor++) {
            VEC2 startVelocity;
            VEC2 endVelocity;
            float angle;
            float spin;

            Scale(&startVelocity, config->startScale, start);
            Scale(&endVelocity, config->endScale, end);
            MU_CalcHermiteCubic__FP7Cubic2DPC4VEC2N31(&actor->path, &D_L05_002392D0, &startVelocity, &D_L05_002392D8, &endVelocity);
            actor->time = 0.0f;
            actor->speed = RandomRange(config->speedMin, config->speedMax);
            angle = RandomUnit() * 2.0f * 3.1415927f;
            actor->drift.x = cosf(angle);
            actor->drift.y = sinf(angle);
            ScaleBy(&actor->drift, RandomRange(config->driftMin, config->driftMax));
            actor->width = RandomRange(config->widthMin, config->widthMax);
            spin = RandomRange(config->spinMin, config->spinMax);
            if (rand() & 1) {
                spin = -spin;
            }
            SinCos(spin, &actor->spinSin, &actor->spinCos);
        }
    }
}
