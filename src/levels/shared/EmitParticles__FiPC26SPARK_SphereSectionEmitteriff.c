/* EmitParticles__FiPC26SPARK_SphereSectionEmitteriff -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits spark particles in a section of a sphere around a point, flying away from it,
 * each with its own width, life, speed and length.
 * As in the retail code, one random number is drawn first and dropped.
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC18SPARK_WedgeEmitteriff.c.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SPARK_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float field_18;                         /* 0x18 */
    float length0, length1;                 /* 0x1C */
    unsigned int color;                     /* 0x24 */
} SPARK_Config;

typedef struct SPARK_SphereSectionEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    char pad_14[4];
    float height;                           /* 0x18, half height of the section, 1 for the whole sphere */
    float field_1C;                         /* 0x1C */
    const SPARK_Config *config;             /* 0x20 */
} SPARK_SphereSectionEmitter;

typedef struct SPARK_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    float field_28;                         /* 0x28 */
    float length;                           /* 0x2C */
    float field_30;                         /* 0x30 */
} SPARK_Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(int system, const SPARK_SphereSectionEmitter *e, int wanted, float age, float step)
{
    const SPARK_Config *config = e->config;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float widthMin = config->width0;
    float widthRange = (config->width1 - widthMin) * 4.656613e-10f;
    float lifeMin = config->life0;
    float lifeRange = (config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = config->speed0;
    float speedRange = (config->speed1 - speedMin) * 4.656613e-10f;
    float heightMin = -e->height;
    float heightRange = (e->height + e->height) * 4.656613e-10f;
    float lengthMin = config->length0;
    float lengthRange = (config->length1 - lengthMin) * 4.656613e-10f;
    float field_18 = config->field_18;
    unsigned int color = config->color;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;

    rand();
    while (wanted > 0) {
        int count;
        SPARK_Particle *parts = PAR_Emit__FPiii(&count, system, wanted);
        SPARK_Particle *p;
        SPARK_Particle *end;

        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float heightRand = rand();
            float turnRand = rand();
            float lengthRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float width = widthMin + widthRange * widthRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float height = heightMin + heightRange * heightRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float length = lengthMin + lengthRange * lengthRand;
            float cosine = cosf(turn);
            float sine = SineOf(turn, cosine);
            float ring = sqrtf(1.0f - height * height);
            float dirX = cosine * ring;
            float dirZ = sine * ring;
            float rate;

            p->pos.x = centerX + dirX * radius;
            p->pos.y = centerY + height * radius;
            p->pos.z = centerZ + dirZ * radius;
            VEC_Set(&p->vel, dirX * speed, height * speed, dirZ * speed);
            rate = 1.0f / life;
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->width = width;
            p->field_28 = field_18;
            p->length = length;
            p->color = color;
            p->field_30 = e->field_1C;
            time += step;
        }
        wanted -= count;
    }
}
