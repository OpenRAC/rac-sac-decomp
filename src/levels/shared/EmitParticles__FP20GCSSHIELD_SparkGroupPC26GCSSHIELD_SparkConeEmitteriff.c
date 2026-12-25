/* EmitParticles__FP20GCSSHIELD_SparkGroupPC26GCSSHIELD_SparkConeEmitteriff -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits shield sparks inside a cone at a random distance from its tip, flying
 * away from it, each with its own width, life, speed and one of eight colours.
 * Sparks that start late are moved along their path.
 *
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC21GCS_SPARK_ConeEmitteriff.c.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SparkConfig {
    char pad_00[8];
    float width0, width1;                   /* 0x08 */
    float life0, life1;                     /* 0x10 */
    float speed0, speed1;                   /* 0x18 */
    char pad_20[0x48];
    unsigned int colors[8];                 /* 0x68 */
} SparkConfig;

typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct GCSSHIELD_SparkGroup {
    PAR_Group group;                        /* 0x00 */
    const SparkConfig *config;              /* 0x14 */
} GCSSHIELD_SparkGroup;

typedef struct GCSSHIELD_SparkConeEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    VEC3 axis;                              /* 0x14 */
    float cosine0, cosine1;                 /* 0x20 */
} GCSSHIELD_SparkConeEmitter;

typedef struct SparkParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float width;                            /* 0x20 */
    unsigned int color;                     /* 0x24 */
} SparkParticle;

extern int rand(void);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);
extern SparkParticle *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void EmitParticles__FP20GCSSHIELD_SparkGroupPC26GCSSHIELD_SparkConeEmitteriff(GCSSHIELD_SparkGroup *group, const GCSSHIELD_SparkConeEmitter *e, int wanted, float age, float step)
{
    int count;
    const SparkConfig *config = group->config;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float widthMin = config->width0;
    float widthRange = (config->width1 - widthMin) * 4.656613e-10f;
    float lifeMin = config->life0;
    float lifeRange = (config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = config->speed0;
    float speedRange = (config->speed1 - speedMin) * 4.656613e-10f;
    float cosineMin = e->cosine0;
    float cosineRange = (e->cosine1 - cosineMin) * 4.656613e-10f;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    float radiusRand = rand();
    SparkParticle *parts;
    SparkParticle *p;
    SparkParticle *end;

    do {
        parts = PAR_Emit__FPiP9PAR_Groupi(&count, &group->group, wanted);
        if (count == 0) {
            break;
        }
        p = parts;
        end = p + count;
        while (p != end) {
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float cosineRand = rand();
            float turnRand = rand();
            float colorRand = rand();
            float radius, width, life, speed, cosine, turn, rate;
            float dirX, dirY, dirZ, velX, velY, velZ;
            int color;
            VEC3 dir;

            radius = radiusMin + radiusRange * radiusRand;
            width = widthMin + widthRange * widthRand;
            life = lifeMin + lifeRange * lifeRand;
            speed = speedMin + speedRange * speedRand;
            cosine = cosineMin + cosineRange * cosineRand;
            turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            color = (int)(colorRand * (16.0f * 4.656613e-10f)) & 7;
            radiusRand = colorRand;
            MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&dir, &e->axis, cosine, turn);
            dirX = dir.x;
            dirY = dir.y;
            dirZ = dir.z;
            velX = dirX * speed;
            velY = dirY * speed;
            velZ = dirZ * speed;
            p->pos.x = centerX + dirX * radius + velX * time;
            p->pos.y = centerY + dirY * radius + velY * time;
            p->pos.z = centerZ + dirZ * radius + velZ * time;
            VEC_Set(&p->vel, velX, velY, velZ);
            rate = 1.0f / life;
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->width = width;
            p->color = config->colors[color];
            time += step;
            p++;
        }
        wanted -= count;
    } while (wanted > 0);
}
