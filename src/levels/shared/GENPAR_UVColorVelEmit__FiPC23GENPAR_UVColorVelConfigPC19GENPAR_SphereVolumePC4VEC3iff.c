/* GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC19GENPAR_SphereVolumePC4VEC3iff -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles at random places of a hollow sphere. They follow the velocity of the caller and are pushed away from the center.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float cosf(float x);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

typedef struct GENPAR_UVColorVelConfig {
    float minLife;                          /* 0x00 */
    float pad_04;
    float minSize;                          /* 0x08 */
    char pad_0C[0x14];
    float minSpeed;                         /* 0x20 */
    float pad_24;
    float lifeScale;                        /* 0x28 */
    float sizeScale;                        /* 0x2C */
    char pad_30[0x10];
    float speedScale;                       /* 0x40 */
} GENPAR_UVColorVelConfig;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                            /* 0x00 */
    float minRadius;                        /* 0x0C */
    float maxRadius;                        /* 0x10 */
    float radiusScale;                      /* 0x14 */
} GENPAR_SphereVolume;

typedef struct UVColorVelParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_UVColorVelConfig *config;  /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float size;                             /* 0x24 */
} UVColorVelParticle;

void GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const GENPAR_UVColorVelConfig *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minRadius = volume->minRadius;
    float radiusScale = volume->radiusScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        UVColorVelParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        UVColorVelParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, size, velX, velY, velZ, posX, posY, posZ;
            float radius, height, angle, cosAngle, sinAngle, ring, dirX, dirY, speed;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
            random = (float)rand();
            radius = minRadius + radiusScale * random;
            random = (float)rand();
            height = random * 9.313226e-10f + -1.0f;
            random = (float)rand();
            angle = random * 2.9258362e-09f + -3.1415927f;
            cosAngle = cosf(angle);
            sinAngle = SinFromCos(angle, cosAngle);
            ring = sqrtf(1.0f - height * height);
            dirX = cosAngle * ring;
            dirY = sinAngle * ring;
            posX += dirX * radius;
            posY += dirY * radius;
            posZ += height * radius;
            random = (float)rand();
            speed = minSpeed + speedScale * random;
            velX += dirX * speed;
            velY += dirY * speed;
            velZ += height * speed;
            p->size = size;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->config = config;
            p->life = 1.0f - age * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}
