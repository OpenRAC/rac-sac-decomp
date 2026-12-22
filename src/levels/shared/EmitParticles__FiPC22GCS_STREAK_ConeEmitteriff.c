/* EmitParticles__FiPC22GCS_STREAK_ConeEmitteriff -- 1196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits streak particles inside a cone at a random distance from its tip,
 * flying away from it, each with its own width, life, speed and brightness.
 * Particles that start late are moved along their path.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);

typedef struct STREAK_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float bright0, bright1;                 /* 0x18 */
    char pad_20[8];
    unsigned int color;                     /* 0x28 */
} STREAK_Config;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    VEC3 axis;                              /* 0x14 */
    float minCosine;                        /* 0x20, cosine of the half angle */
    const STREAK_Config *config;            /* 0x24 */
} STREAK_ConeEmitter;

typedef struct STREAK_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    const STREAK_Config *config;            /* 0x28 */
} STREAK_Particle;

extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);
extern STREAK_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ unsigned int PackColor(unsigned int a, int b, int g, int r)
{
    unsigned int color = (a << 24) | (b << 16);

    color |= g << 8;
    color |= r;
    return color;
}

void EmitParticles__FiPC22GCS_STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *e, int wanted, float age, float step)
{
    int count;
    const STREAK_Config *config = e->config;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float widthMin = config->width0;
    float widthRange = (config->width1 - widthMin) * 4.656613e-10f;
    float lifeMin = config->life0;
    float lifeRange = (config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = config->speed0;
    float speedRange = (config->speed1 - speedMin) * 4.656613e-10f;
    float brightMin = config->bright0;
    float brightRange = (config->bright1 - brightMin) * 4.656613e-10f;
    float cosineMin = e->minCosine;
    float cosineRange = (1.0f - cosineMin) * 4.656613e-10f;
    float red = config->color & 0xFF;
    float green = (config->color >> 8) & 0xFF;
    float blue = (config->color >> 16) & 0xFF;
    unsigned int alpha = config->color >> 24;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    float radiusRand = rand();
    STREAK_Particle *parts;
    STREAK_Particle *p;
    STREAK_Particle *end;

    do {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        p = parts;
        end = p + count;
        while (p != end) {
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float brightRand = rand();
            float cosineRand = rand();
            float turnRand = rand();
            float radius, width, life, speed, bright, cosine, turn, rate;
            float dirX, dirY, dirZ, velX, velY, velZ;
            VEC3 dir;

            radius = radiusMin + radiusRange * radiusRand;
            width = widthMin + widthRange * widthRand;
            life = lifeMin + lifeRange * lifeRand;
            speed = speedMin + speedRange * speedRand;
            bright = brightMin + brightRange * brightRand;
            cosine = cosineMin + cosineRange * cosineRand;
            turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            radiusRand = turnRand;
            MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&dir, &e->axis, cosine, turn);
            dirX = dir.x;
            dirY = dir.y;
            dirZ = dir.z;
            velX = dirX * speed;
            velY = dirY * speed;
            velZ = dirZ * speed;
            VEC_Set(&p->vel, velX, velY, velZ);
            p->pos.x = centerX + dirX * radius + velX * time;
            p->pos.y = centerY + dirY * radius + velY * time;
            p->pos.z = centerZ + dirZ * radius + velZ * time;
            rate = 1.0f / life;
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->color = PackColor(alpha, bright * blue, bright * green, bright * red);
            p->width = width;
            p->config = config;
            time += step;
            p++;
        }
        wanted -= count;
    } while (wanted > 0);
}
