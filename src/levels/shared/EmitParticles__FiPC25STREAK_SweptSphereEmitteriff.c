/* EmitParticles__FiPC25STREAK_SweptSphereEmitteriff -- 1480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits streak particles on a band of a sphere of random radius that moves
 * from one point to another during the frame, turned by a matrix, flying away from
 * its centre, each with its own width, life, speed and brightness.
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

typedef struct STREAK_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float bright0, bright1;                 /* 0x18 */
    float fall;                             /* 0x20 */
    char pad_24[4];
    unsigned int color;                     /* 0x28 */
} STREAK_Config;

typedef struct MATRIX3 { float m[3][3]; } MATRIX3;

typedef struct STREAK_SweptSphereEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float radius0, radius1;                 /* 0x18 */
    float height0, height1;                 /* 0x20 */
    float turn0, turn1;                     /* 0x28 */
    const MATRIX3 *mtx;                     /* 0x30 */
    const STREAK_Config *config;            /* 0x34 */
} STREAK_SweptSphereEmitter;

typedef struct STREAK_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    const STREAK_Config *config;            /* 0x28 */
} STREAK_Particle;

extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *dst, const MATRIX3 *m, const VEC3 *src);
extern STREAK_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ unsigned int PackColor(unsigned int a, float b, float g, float r)
{
    unsigned int color = (a << 24) | ((int)b << 16);

    color |= (int)g << 8;
    color |= (int)r;
    return color;
}

void EmitParticles__FiPC25STREAK_SweptSphereEmitteriff(int system, const STREAK_SweptSphereEmitter *e, int wanted, float age, float step)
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
    float heightMin = e->height0;
    float heightRange = (e->height1 - heightMin) * 4.656613e-10f;
    float turnMin = e->turn0;
    float turnRange = (e->turn1 - turnMin) * 4.656613e-10f;
    float red = config->color & 0xFF;
    float green = (config->color >> 8) & 0xFF;
    float blue = (config->color >> 16) & 0xFF;
    unsigned int alpha = config->color >> 24;
    float startX = e->start.x;
    float startY = e->start.y;
    float startZ = e->start.z;
    float moveX = e->end.x - startX;
    float moveY = e->end.y - startY;
    float moveZ = e->end.z - startZ;
    const MATRIX3 *mtx = e->mtx;
    float time = age;
    float radiusRand = rand();
    STREAK_Particle *p;
    STREAK_Particle *end;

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
            float turn = turnMin + turnRange * turnRand;
            float cosTurn, sinTurn, ring, rate;
            VEC3 local, dir;
            float dirX, dirY, dirZ, velX, velY, velZ, posX, posY, posZ, left;

            radiusRand = turnRand;
            cosTurn = cosf(turn);
            sinTurn = SineOf(turn, cosTurn);
            ring = sqrtf(1.0f - height * height);

            VEC_Set(&local, cosTurn * ring, sinTurn * ring, height);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, mtx, &local);
            left = 1.0f - time;
            rate = 1.0f / life;
            velX = dir.x * speed;
            velY = dir.y * speed - left * config->fall;
            velZ = dir.z * speed;
            posX = startX + moveX * time;
            posY = startY + moveY * time;
            posZ = startZ + moveZ * time;
            posX += dir.x * radius;
            posY += dir.y * radius;
            posZ += dir.z * radius;
            posX += velX * left;
            posY += velY * left;
            posZ += velZ * left;
            VEC_Set(&p->pos, posX, posY, posZ);
            VEC_Set(&p->vel, velX, velY, velZ);
            p->time = 1.0f - left * rate;
            p->rate = rate;
            p->color = PackColor(alpha, bright * blue, bright * green, bright * red);
            p->width = width;
            p->config = config;
            time += step;
        }
        wanted -= count;
    } while (wanted > 0);
}
