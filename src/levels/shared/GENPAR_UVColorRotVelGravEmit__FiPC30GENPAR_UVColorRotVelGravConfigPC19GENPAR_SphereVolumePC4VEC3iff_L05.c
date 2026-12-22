/* GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff -- 1300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles that are thrown out of a sphere: each one starts at a random place of the sphere, follows the given
 * velocity plus a push away from the center, falls with the gravity of the configuration and turns at a random speed.
 * In most levels the routine that moves and draws the particle system declared next follows.
 */

typedef struct { float x, y, z; } VEC3;
extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* rand() goes up to 2^31. */

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_UVColorRotVelGravConfig {
    float lifetime;                         /* 0x00 */
    float pad_04;
    float size;                             /* 0x08 */
    char pad_0C[0x14];
    float speed;                            /* 0x20 */
    char pad_24[4];
    float spin;                             /* 0x28 */
    char pad_2C[4];
    float gravity;                          /* 0x30 */
    float lifetimeStep;                     /* 0x34 */
    float sizeStep;                         /* 0x38 */
    char pad_3C[0x10];
    float speedStep;                        /* 0x4C */
    float spinStep;                         /* 0x50 */
} GENPAR_UVColorRotVelGravConfig;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float pad_10;
    float radiusStep;                       /* 0x14 */
} GENPAR_SphereVolume;

typedef struct UVColorRotVelGravParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_UVColorRotVelGravConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA;                             /* 0x24 */
    float sinA;                             /* 0x28 */
    float cosStep;                          /* 0x2C */
    float sinStep;                          /* 0x30 */
} UVColorRotVelGravParticle;

void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system,
    const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float lifetime = config->lifetime;
    float lifetimeStep = config->lifetimeStep;
    float size = config->size;
    float sizeStep = config->sizeStep;
    float spin = config->spin;
    float spinStep = config->spinStep;
    float speed = config->speed;
    float speedStep = config->speedStep;
    float radius = volume->radius;
    float radiusStep = volume->radiusStep;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        UVColorRotVelGravParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        UVColorRotVelGravParticle *end;
        UVColorRotVelGravParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->velocity;
            float r, decay, scale, age, vx, vy, vz, x, y, z, push;
            float dist, theta, cosT, sinT, sinP, dirX, dirY, dirZ;
            float heading, spinAngle, cosH, sinH, cosS, sinS;

            r = rand();
            age = 1.0f - now;
            decay = 1.0f / (lifetime + lifetimeStep * r);
            p->decay = decay;
            r = rand();
            scale = size + sizeStep * r;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            x = centerX + vx * age;
            y = centerY + vy * age;
            z = centerZ + vz * age;
            vy += config->gravity * age;

            /* A random direction around the center, at a random distance. */
            r = rand();
            dist = radius + radiusStep * r;
            r = rand();
            dirZ = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            r = rand();
            theta = -3.14159265f + (6.2831853f * 4.6566128730773926e-10f) * r;
            cosT = cosf(theta);
            sinT = SinFromCos(theta, cosT);
            sinP = sqrtf(1.0f - dirZ * dirZ);
            dirX = cosT * sinP;
            dirY = sinT * sinP;
            x += dirX * dist;
            y += dirY * dist;
            z += dirZ * dist;
            r = rand();
            push = speed + speedStep * r;
            vx += dirX * push;
            vy += dirY * push;
            vz += dirZ * push;

            r = rand();
            heading = -3.14159265f + (6.2831853f * 4.6566128730773926e-10f) * r;
            r = rand();
            spinAngle = spin + spinStep * r;
            r = rand();
            r = floorf(r * 4.6566128730773926e-10f + 0.5f);
            spinAngle *= 1.0f - 2.0f * r;
            cosH = cosf(heading);
            sinH = SinFromCos(heading, cosH);
            cosS = cosf(spinAngle);
            sinS = SinFromCos(spinAngle, cosS);
            p->cosA = cosH * scale;
            p->sinA = sinH * scale;
            p->cosStep = cosS;
            p->sinStep = sinS;
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            v->x = vx;
            v->y = vy;
            v->z = vz;
            p->config = config;
            p->life = 1.0f - age * decay;
            now += timeStep;
        }
        wanted -= count;
    }
}
