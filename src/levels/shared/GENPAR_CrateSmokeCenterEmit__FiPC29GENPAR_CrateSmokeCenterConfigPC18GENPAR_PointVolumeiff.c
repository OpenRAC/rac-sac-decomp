/* GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke in the middle of a breaking crate. The particles stay at a point and turns at a random speed one way or the other.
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

typedef struct GENPAR_CrateSmokeCenterConfig {
    char pad_00[0x14];
    float minPitch;                         /* 0x14 */
    char pad_18[0x4];
    float decay;                            /* 0x1C */
    char pad_20[0x10];
    float pitchScale;                       /* 0x30 */
} GENPAR_CrateSmokeCenterConfig;

typedef struct CrateSmokeCenterParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_CrateSmokeCenterConfig *config; /* 0x10 */
    float cosYaw;                           /* 0x14 */
    float sinYaw;                           /* 0x18 */
    float cosPitch;                         /* 0x1C */
    float sinPitch;                         /* 0x20 */
} CrateSmokeCenterParticle;

void GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_CrateSmokeCenterConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep)
{
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        CrateSmokeCenterParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        CrateSmokeCenterParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ;

            age = 1.0f - start;
            posX = centerX;
            posY = centerY;
            posZ = centerZ;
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
            p->cosYaw = cosYaw;
            p->sinYaw = sinYaw;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            p->life = 1.0f - age * config->decay;
            p->config = config;
            start += timeStep;
        }
        wanted -= count;
    }
}
