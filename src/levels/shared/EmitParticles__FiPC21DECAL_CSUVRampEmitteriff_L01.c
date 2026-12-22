/* EmitParticles__FiPC21DECAL_CSUVRampEmitteriff -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits flat decals at random places inside a ring, each one turned so that its edges follow the ring.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

typedef struct DECAL_Life {
    float life0;                            /* 0x00 */
    float unused04;
    float size0;                            /* 0x08 */
    char pad_0C[0xC];
    float lifeRange;                        /* 0x18 */
    float sizeRange;                        /* 0x1C */
} DECAL_Life;

typedef struct DECAL_Ring {
    char pad_00[8];
    float areaMin;                          /* 0x08 */
    float areaRange;                        /* 0x0C */
} DECAL_Ring;

typedef struct DECAL_CSUVRampEmitter {
    const DECAL_Life *config;               /* 0x00 */
    const DECAL_Ring *ring;                 /* 0x04 */
    const VEC3 *center;                     /* 0x08 */
    const VEC3 *axisX;                      /* 0x0C */
    const VEC3 *axisY;                      /* 0x10 */
    const void *parent;                     /* 0x14 */
    float u0, u1, v0, v1;                   /* 0x18 */
} DECAL_CSUVRampEmitter;

typedef struct DECAL_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Life *config;               /* 0x08 */
    int state;                              /* 0x0C */
    VEC3 pos;                               /* 0x10 */
    VEC3 axisX;                             /* 0x1C */
    VEC3 axisY;                             /* 0x28 */
    const void *parent;                     /* 0x34 */
    float u0, u1, v0, v1;                   /* 0x38 */
} DECAL_Particle;

extern DECAL_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(int system, const DECAL_CSUVRampEmitter *e, int wanted, float age, float step)
{
    int count;
    const DECAL_Life *config = e->config;
    const void *parent = e->parent;
    float areaMin = e->ring->areaMin;
    float areaRange = e->ring->areaRange;
    float lifeMin = config->life0;
    float lifeRange = config->lifeRange;
    float sizeMin = config->size0;
    float sizeRange = config->sizeRange;
    float centerX = e->center->x;
    float centerY = e->center->y;
    float centerZ = e->center->z;
    float axisXX = e->axisX->x;
    float axisXY = e->axisX->y;
    float axisXZ = e->axisX->z;
    float axisYX = e->axisY->x;
    float axisYY = e->axisY->y;
    float axisYZ = e->axisY->z;
    float time = age;
    DECAL_Particle *parts;
    DECAL_Particle *p;
    DECAL_Particle *end;

    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float areaRand = rand();
            float angleRand = rand();
            float lifeRand = rand();
            float sizeRand = rand();
            float angle, area, life, size, cosine, sine, rate, radius;
            float x, y, z;
            float sizeXX, sizeXY, sizeXZ, sizeYX, sizeYY, sizeYZ;

            angle = angleRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            area = areaMin + areaRange * areaRand;
            life = lifeMin + lifeRange * lifeRand;
            size = sizeMin + sizeRange * sizeRand;
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            rate = 1.0f / life;
            radius = sqrtf(area);
            x = centerX + (cosine * axisXX + sine * axisYX) * radius;
            y = centerY + (cosine * axisXY + sine * axisYY) * radius;
            z = centerZ + (cosine * axisXZ + sine * axisYZ) * radius;
            sizeXX = size * axisXX;
            sizeXY = size * axisXY;
            sizeXZ = size * axisXZ;
            sizeYX = size * axisYX;
            sizeYY = size * axisYY;
            sizeYZ = size * axisYZ;
            p->time = 1.0f - (1.0f - time) * rate;
            p->rate = rate;
            p->config = config;
            p->state = 0;
            p->parent = parent;
            p->u0 = e->u0;
            p->u1 = e->u1;
            p->v0 = e->v0;
            p->v1 = e->v1;
            VEC_Set(&p->pos, x, y, z);
            VEC_Set(&p->axisX, sizeXX, sizeXY, sizeXZ);
            VEC_Set(&p->axisY, sizeYX, sizeYY, sizeYZ);
            time += step;
        }
        wanted -= count;
    }
}
