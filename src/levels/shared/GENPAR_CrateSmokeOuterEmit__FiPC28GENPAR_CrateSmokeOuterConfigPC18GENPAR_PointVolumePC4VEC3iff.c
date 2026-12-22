/* GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC18GENPAR_PointVolumePC4VEC3iff -- 832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke of a breaking crate at a point. Each one follows the velocity of the caller and turns at a random speed one way or the other.
 */

typedef struct { float x, y, z; } VEC3;

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

extern int rand(void);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float cosf(float x);
extern float floorf(float x);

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

typedef struct GENPAR_CrateSmokeOuterConfig {
    char pad_00[0x4];
    float minSize;                          /* 0x04 */
    char pad_08[0x14];
    float minPitch;                         /* 0x1C */
    char pad_20[0x8];
    float decay;                            /* 0x28 */
    float sizeScale;                        /* 0x2C */
    char pad_30[0x10];
    float pitchScale;                       /* 0x40 */
} GENPAR_CrateSmokeOuterConfig;

typedef struct CrateSmokeOuterParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_CrateSmokeOuterConfig *config; /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosYaw;                           /* 0x20 */
    float sinYaw;                           /* 0x24 */
    float cosPitch;                         /* 0x28 */
    float sinPitch;                         /* 0x2C */
} CrateSmokeOuterParticle;

void GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC18GENPAR_PointVolumePC4VEC3iff(int system, const GENPAR_CrateSmokeOuterConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        CrateSmokeOuterParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        CrateSmokeOuterParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, size, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ, velX, velY, velZ;

            random = (float)rand();
            size = minSize + sizeScale * random;
            age = 1.0f - start;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw * size;
            p->sinYaw = sinYaw * size;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->life = 1.0f - age * config->decay;
            p->config = config;
            start += timeStep;
        }
        wanted -= count;
    }
}
