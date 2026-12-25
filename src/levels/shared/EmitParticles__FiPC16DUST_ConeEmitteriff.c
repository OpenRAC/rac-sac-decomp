/* EmitParticles__FiPC16DUST_ConeEmitteriff -- 1724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits rotating dust particles inside a cone: each one starts at a random distance along its
 * direction and also gets the velocity of the emitter.
 * The retail code also copies the direction twice before it rotates it and draws one random number
 * before the loop without using it.
 */

/* The coordinates can also be read as an array. */
typedef struct VEC3 {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;

typedef struct DUST_Config {
    float size0, size1;                     /* 0x00 */
    float start0, start1;                   /* 0x08 */
    float life0, life1;                     /* 0x10 */
    float speed0, speed1;                   /* 0x18 */
    float drag;                             /* 0x20 */
    float spin;                             /* 0x24 */
    unsigned int color;                     /* 0x28 */
    float scale0, scale1;                   /* 0x2C */
    unsigned char scaleBoth;                /* 0x34 */
} DUST_Config;

typedef struct MATRIX3 {
    float m[9];
} MATRIX3;

typedef struct DUST_ConeEmitter {
    MATRIX3 matrix;                         /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float height0;                          /* 0x30, the cosine of the opening angle */
    float radius0, radius1;                 /* 0x34 */
    const DUST_Config *config;              /* 0x3C */
    VEC3 velocity;                          /* 0x40 */
    int state;                              /* 0x4C */
} DUST_ConeEmitter;

typedef struct DUST_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float drag;                             /* 0x24 */
    float size;                             /* 0x28 */
    float growth;                           /* 0x2C */
    float cosine, sine;                     /* 0x30 */
    float spinCosine, spinSine;             /* 0x38 */
    float alpha;                            /* 0x40 */
    float scaleX;                           /* 0x44 */
    float scaleY;                           /* 0x48 */
    int state;                              /* 0x4C */
} DUST_Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern DUST_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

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
    dst->u.s.x = x;
    dst->u.s.y = y;
    dst->u.s.z = z;
}

static __inline__ float RandomAngle(float random)
{
    return random * (6.2831855f * 4.656613e-10f) + -3.1415927f;
}

void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *e, int wanted, float age, float step)
{
    int count;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float startMin = e->config->start0;
    float startRange = (e->config->start1 - startMin) * 4.656613e-10f;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    float heightMin = e->height0;
    float heightRange = (1.0f - heightMin) * 4.656613e-10f;
    float spinMin = -e->config->spin;
    float spinRange = (e->config->spin + e->config->spin) * 4.656613e-10f;
    float scaleMin = e->config->scale0;
    float scaleRange = (e->config->scale1 - scaleMin) * 4.656613e-10f;
    unsigned int color = e->config->color & 0xFFFFFF;
    float alpha = (float)((e->config->color >> 24) & 0xFF) + 0.9f;
 float drag = e->config->drag;  unsigned char scaleBoth = e->config->scaleBoth;  int state = e->state; 
    float centerX = e->center.u.s.x;
    float centerY = e->center.u.s.y;
    float centerZ = e->center.u.s.z;
    float velX = e->velocity.u.s.x;
    float velY = e->velocity.u.s.y;
    float velZ = e->velocity.u.s.z;
    float time = age;
    DUST_Particle *parts;
    DUST_Particle *p;
    DUST_Particle *end;

    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float sizeRand = rand();
            float startRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float heightRand = rand();
            float azimuthRand = rand();
            float spinRand = rand();
            float turnRand = rand();
            float scaleRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float size = sizeMin + sizeRange * sizeRand;
            float start = startMin + startRange * startRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float height = heightMin + heightRange * heightRand;
            float azimuth = RandomAngle(azimuthRand);
            float spin = spinMin + spinRange * spinRand;
            float turn = RandomAngle(turnRand);
            float scale = scaleMin + scaleRange * scaleRand;
            float azimuthCosine = cosf(azimuth);
            float azimuthSine = SineOf(azimuth, azimuthCosine);
            float ring = sqrtf(1.0f - height * height);
            float rate = 1.0f / life;
            float dirX, dirY, dirZ, turnCosine, turnSine, spinCosine, spinSine;
            VEC3 local, axis;
            VEC3 dir = { azimuthCosine * ring, azimuthSine * ring, height }; 

            axis = dir;
            local = axis;
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, &e->matrix, &local);
            turnCosine = cosf(turn);
            turnSine = SineOf(turn, turnCosine);
            p->cosine = turnCosine;
            p->sine = turnSine;
            spinCosine = cosf(spin);
            spinSine = SineOf(spin, spinCosine);
            p->spinSine = spinSine;
            p->spinCosine = spinCosine;
            dirX = dir.u.s.x;
            dirY = dir.u.s.y;
            dirZ = dir.u.s.z;
            VEC_Set(&p->pos, centerX + dirX * radius, centerY + dirY * radius, centerZ + dirZ * radius);
            VEC_Set(&p->vel, dirX * speed + velX, dirY * speed + velY, dirZ * speed + velZ);
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->drag = drag;
            p->color = color;
            p->size = start;
            p->growth = size - start;
            p->alpha = alpha;
            p->scaleX = scale;
            p->state = state;
            p->scaleY = scaleBoth ? scale : 1.0f;
            time += step;
        }
        wanted -= count;
    }
}
