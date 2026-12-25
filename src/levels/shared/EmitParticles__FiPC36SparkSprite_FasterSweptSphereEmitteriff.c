/* EmitParticles__FiPC36SparkSprite_FasterSweptSphereEmitteriff -- 1516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits sparks on a band of a sphere of random radius that moves from one point
 * to another during the frame, turned by a matrix, flying away from its centre
 * under gravity, each with its own width, life, speed and brightness.
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC29GCS_STREAK_SweptSphereEmitteriff.c
 * and src/levels/shared/EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff.c.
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

typedef struct SparkSprite_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float bright0, bright1;                 /* 0x18 */
    float gravity;                          /* 0x20 */
    unsigned int color;                     /* 0x24 */
} SparkSprite_Config;

typedef struct MATRIX3 { float m[3][3]; } MATRIX3;

typedef struct SparkSprite_FasterSweptSphereEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float radius0, radius1;                 /* 0x18 */
    float height0, height1;                 /* 0x20 */
    const MATRIX3 *mtx;                     /* 0x28 */
    const SparkSprite_Config *config;       /* 0x2C */
} SparkSprite_FasterSweptSphereEmitter;

typedef struct SparkSprite_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 end;                               /* 0x08, position when the life ends */
    VEC3 back;                              /* 0x14, travel from the end back to the start */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    float fall;                             /* 0x28 */
} SparkSprite_Particle;

extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *dst, const MATRIX3 *m, const VEC3 *src);
extern SparkSprite_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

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

void EmitParticles__FiPC36SparkSprite_FasterSweptSphereEmitteriff(int system, const SparkSprite_FasterSweptSphereEmitter *e, int wanted, float age, float step)
{
    int count;
    const SparkSprite_Config *config = e->config;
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
    float heightMin = e->height0;
    float heightRange = (e->height1 - heightMin) * 4.656613e-10f;
    float red = config->color & 0xFF;
    float green = (config->color >> 8) & 0xFF;
    float blue = (config->color >> 16) & 0xFF;
    unsigned int alpha = config->color >> 24;
    float gravity = e->config->gravity;
    float startX = e->start.x;
    float startY = e->start.y;
    float startZ = e->start.z;
    float moveX = e->end.x - startX;
    float moveY = e->end.y - startY;
    float moveZ = e->end.z - startZ;
    const MATRIX3 *mtx = e->mtx;
    float time = age;
    float radiusRand = rand();
    SparkSprite_Particle *p;
    SparkSprite_Particle *end;

    do {
        p = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = p + count;
        for (; p != end; p++) {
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
            float height = heightMin + heightRange * heightRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float cosTurn, sinTurn, ring, rate, fall;
            VEC3 local, dir;
            float dirX, dirY, dirZ, velX, velY, velZ, posX, posY, posZ;
            unsigned int color;

            radiusRand = turnRand;
            cosTurn = cosf(turn);
            sinTurn = SineOf(turn, cosTurn);
            ring = sqrtf(1.0f - height * height);

            VEC_Set(&local, cosTurn * ring, sinTurn * ring, height);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, mtx, &local);
            dirX = dir.x;
            dirY = dir.y;
            dirZ = dir.z;
            fall = gravity * -0.5f * life * life;
            rate = 1.0f / life;
            posX = startX + moveX * time + dirX * radius;
            posY = startY + moveY * time + dirY * radius;
            posZ = startZ + moveZ * time + dirZ * radius;
            velX = dirX * speed;
            velY = dirY * speed;
            velZ = dirZ * speed;
            VEC_Set(&p->end, posX + velX * life, posY + velY * life + fall, posZ + velZ * life);
            VEC_Set(&p->back, -velX * life, -velY * life - 2.0f * fall, -velZ * life);
            color = PackColor(alpha, bright * blue, bright * green, bright * red);
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->color = color;
            p->width = width;
            p->fall = fall;
            time += step;
        }
        wanted -= count;
    } while (wanted > 0);
}
