/* GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC18GENPAR_PointVolumePC4VEC3iff -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles from a point: each one gets a random life and size and drifts with the velocity of the caller.
 */

typedef struct { float x, y, z; } VEC3;

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

extern int rand(void);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

typedef struct UVColorVelParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_UVColorVelConfig *config;  /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float size;                             /* 0x24 */
} UVColorVelParticle;

void GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC18GENPAR_PointVolumePC4VEC3iff(int system, const GENPAR_UVColorVelConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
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

            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            age = 1.0f - start;
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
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
