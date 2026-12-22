/* EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff -- 1256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits fast spark sprites inside a cone. Each particle stores where
 * it ends, minus its whole travel, so that its place only depends on the life left.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);

typedef struct SparkConfig {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float bright0, bright1;                 /* 0x18 */
    float gravity;                          /* 0x20 */
    unsigned int color;                     /* 0x24 */
} SparkConfig;

typedef struct SparkSprite_FasterConeEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    VEC3 axis;                              /* 0x14 */
    float minCosine;                        /* 0x20, cosine of the half angle */
    const SparkConfig *config;              /* 0x24 */
} SparkSprite_FasterConeEmitter;

typedef struct SparkSprite_FasterParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 end;                               /* 0x08, position when the life ends */
    VEC3 back;                              /* 0x14, travel from the end back to the start */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    float fall;                             /* 0x28 */
} SparkSprite_FasterParticle;

extern SparkSprite_FasterParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);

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

void EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff(int system, const SparkSprite_FasterConeEmitter *e, int wanted, float age, float step)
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
    float cosineMin = e->minCosine;
    float cosineRange = (1.0f - cosineMin) * 4.656613e-10f;
    float red = config->color & 0xFF;
    float green = (config->color >> 8) & 0xFF;
    float blue = (config->color >> 16) & 0xFF;
    unsigned int alpha = config->color >> 24;
    float gravity = e->config->gravity;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    float radiusRand = rand();

    do {
        SparkSprite_FasterParticle *p = PAR_Emit__FPiii(&count, system, wanted);
        SparkSprite_FasterParticle *end;

        if (count == 0) {
            break;
        }
        end = p + count;
        for (; p != end; p++) {
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float brightRand = rand();
            float cosineRand = rand();
            float turnRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float width = widthMin + widthRange * widthRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float bright = brightMin + brightRange * brightRand;
            float cosine = cosineMin + cosineRange * cosineRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            VEC3 dir;
            float dirX, dirY, dirZ, velX, velY, velZ, posX, posY, posZ, fall, rate;

            radiusRand = turnRand;
            MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&dir, &e->axis, cosine, turn);
            dirX = dir.x;
            dirY = dir.y;
            dirZ = dir.z;
            velX = dirX * speed;
            velY = dirY * speed;
            velZ = dirZ * speed;
            dirX *= radius;
            dirY *= radius;
            dirZ *= radius;
            fall = gravity * -0.5f * life * life;
            rate = 1.0f / life;
            posX = centerX + dirX + velX * life;
            posY = centerY + dirY + velY * life + fall;
            posZ = centerZ + dirZ + velZ * life;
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
    } while (wanted > 0);
}
