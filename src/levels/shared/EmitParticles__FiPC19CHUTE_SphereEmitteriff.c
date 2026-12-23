/* EmitParticles__FiPC19CHUTE_SphereEmitteriff -- 828 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits chute particles on the surface of a sphere of random radius.
 * Particles that start late are moved away from its centre.
 *
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC20STREAK_SphereEmitteriff.c.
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

typedef struct CHUTE_Config {
    char pad_00[0x28];
    float fadeTime;                         /* 0x28 */
    float lifeMin;                          /* 0x2C */
    float lifeRange;                        /* 0x30, per unit of rand() */
} CHUTE_Config;

typedef struct CHUTE_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    const CHUTE_Config *config;             /* 0x14 */
} CHUTE_SphereEmitter;

typedef struct CHUTE_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 dir;                               /* 0x14 */
    float fadeRate;                         /* 0x20 */
    const CHUTE_Config *config;             /* 0x24 */
} CHUTE_Particle;

extern CHUTE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(a - b)) * 0.5f;
}

void EmitParticles__FiPC19CHUTE_SphereEmitteriff(int system, const CHUTE_SphereEmitter *e, int wanted, float age, float step)
{
    int count;
    float radiusRand = rand();
    const CHUTE_Config *config = e->config;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;

    do {
        CHUTE_Particle *p = PAR_Emit__FPiii(&count, system, wanted);
        CHUTE_Particle *end;

        if (count == 0) {
            break;
        }
        end = p + count;
        for (; p != end; p++) {
            float lifeRand = rand();
            float heightRand = rand();
            float turnRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float height = heightRand * (2.0f * 4.656613e-10f) + -1.0f;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float life = config->lifeMin + config->lifeRange * lifeRand;
            float rate = 1.0f / life;
            float fade = Max(0.01f, 1.0f - config->fadeTime * rate);
            float fadeRate = 1.0f / fade;
            float cosTurn, sinTurn, ring;
            float dirX, dirY;

            radiusRand = turnRand;
            cosTurn = cosf(turn);
            sinTurn = SineOf(turn, cosTurn);
            ring = sqrtf(1.0f - height * height);

            dirX = cosTurn * ring;
            dirY = sinTurn * ring;
            p->pos.x = centerX + dirX * radius + dirX * age;
            p->pos.y = centerY + dirY * radius + dirY * age;
            p->pos.z = centerZ + height * radius + height * age;
            VEC_Set(&p->dir, dirX, dirY, height);
            p->time = 1.0f - age * rate;
            p->rate = rate;
            p->fadeRate = fadeRate;
            p->config = config;
            age += step;
        }
        wanted -= count;
    } while (wanted > 0);
}
