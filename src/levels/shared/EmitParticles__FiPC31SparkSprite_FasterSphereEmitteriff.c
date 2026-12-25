/* EmitParticles__FiPC31SparkSprite_FasterSphereEmitteriff -- 1360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits fast spark sprites on the surface of a sphere of random radius, flying
 * straight away from its centre. Each particle stores where it ends, minus its
 * whole travel, so that its place only depends on the life left.
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff.c.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SparkConfig {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float bright0, bright1;                 /* 0x18 */
    float gravity;                          /* 0x20 */
    unsigned int color;                     /* 0x24 */
} SparkConfig;

typedef struct SparkSprite_FasterSphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    const SparkConfig *config;              /* 0x14 */
} SparkSprite_FasterSphereEmitter;

typedef struct SparkSprite_FasterParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 end;                               /* 0x08, position when the life ends */
    VEC3 back;                              /* 0x14, travel from the end back to the start */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    float fall;                             /* 0x28 */
} SparkSprite_FasterParticle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern SparkSprite_FasterParticle *PAR_Emit__FPiii(int *count, int system, int wanted);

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

static __inline__ unsigned int PackColor(unsigned int a, int b, int g, int r)
{
    unsigned int color = (a << 24) | (b << 16);

    color |= g << 8;
    color |= r;
    return color;
}

void EmitParticles__FiPC31SparkSprite_FasterSphereEmitteriff(int system, const SparkSprite_FasterSphereEmitter *e,
    int wanted, float age, float step)
{
    int count;
    const SparkConfig *config = e->config;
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
    float red = config->color & 0xFF;
    float green = (e->config->color >> 8) & 0xFF;
    float blue = (e->config->color >> 16) & 0xFF;
    unsigned int alpha = e->config->color >> 24;
    float gravity = e->config->gravity;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    float radiusRand = rand();

    while (wanted > 0) {
        SparkSprite_FasterParticle *sparks = PAR_Emit__FPiii(&count, system, wanted);
        SparkSprite_FasterParticle *p;
        SparkSprite_FasterParticle *end;

        if (count == 0) {
            break;
        }
        end = sparks + count;
        for (p = sparks; p != end; p++) {
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float brightRand = rand();
            float heightRand = rand();
            float turnRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float width = widthMin + widthRange * widthRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float bright = brightMin + brightRange * brightRand;
            float height = heightRand * (2.0f * 4.656613e-10f) + -1.0f;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float cosTurn, sinTurn, ring;
            float dirX, dirY, dirZ, velX, velY, velZ, posX, posY, posZ, fall, rate, startX, startY, startZ;

            radiusRand = turnRand;
            cosTurn = cosf(turn);
            sinTurn = SineOf(turn, cosTurn);
            ring = sqrtf(1.0f - height * height);
            dirX = cosTurn * ring;
            dirY = sinTurn * ring;
            dirZ = height;
            startX = centerX + dirX * radius;
            startY = centerY + dirY * radius;
            startZ = centerZ + dirZ * radius;
            velX = dirX * speed;
            velY = dirY * speed;
            velZ = dirZ * speed;
            fall = gravity * -0.5f * life * life;
            rate = 1.0f / life;
            posX = startX + velX * life;
            posY = startY + velY * life + fall;
            posZ = startZ + velZ * life;
            VEC_Set(&p->end, posX, posY, posZ);
            VEC_Set(&p->back, -velX * life, -velY * life - 2.0f * fall, -velZ * life);
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->color = PackColor(alpha, bright * blue, bright * green, bright * red);
            p->width = width;
            p->fall = fall;
            time += step;
        }
        wanted -= count;
    }
}
