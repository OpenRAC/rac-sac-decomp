/* GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC24GENPAR_SweptSphereVolumePC4VEC3iff -- 1388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits flame particles inside a sphere that moved during the frame: the center is interpolated between the two positions. The particles follow the velocity of the caller and are pushed away from the center.
 */

typedef struct { float x, y, z; } VEC3;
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

typedef struct GENPAR_FireConfig {
    float minLife;                          /* 0x00 */
    float maxLife;                          /* 0x04 */
    float minSpin;                          /* 0x08 */
    float maxSpin;                          /* 0x0C */
    float size;                             /* 0x10 */
    float pad_14;                           /* 0x14 */
    float minRise;                          /* 0x18 */
    float maxRise;                          /* 0x1C */
    float minPitch;                         /* 0x20 */
    float maxPitch;                         /* 0x24 */
    float lifeScale;                        /* 0x28 */
    float spinScale;                        /* 0x2C */
    float pad_30[2];                        /* 0x30 */
    float riseScale;                        /* 0x38 */
    float pitchScale;                       /* 0x3C */
} GENPAR_FireConfig;

typedef struct GENPAR_SweptSphereVolume {
    VEC3 center;                            /* 0x00 */
    VEC3 previousCenter;                    /* 0x0C */
    float minRadius;                        /* 0x18 */
    float maxRadius;                        /* 0x1C */
    float radiusScale;                      /* 0x20 */
} GENPAR_SweptSphereVolume;

typedef struct FireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_FireConfig *config;        /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw, sinYaw;                   /* 0x24 */
    float cosPitch, sinPitch;               /* 0x2C */
} FireParticle;

void GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC24GENPAR_SweptSphereVolumePC4VEC3iff(int system, const GENPAR_FireConfig *config, const GENPAR_SweptSphereVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSpin = config->minSpin;
    float spinScale = config->spinScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float minRise = config->minRise;
    float riseScale = config->riseScale;
    float minRadius = volume->minRadius;
    float radiusScale = volume->radiusScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float moveX = volume->previousCenter.x - centerX;
    float moveY = volume->previousCenter.y - centerY;
    float moveZ = volume->previousCenter.z - centerZ;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        FireParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FireParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, spin, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float velX, velY, velZ, posX, posY, posZ;
            float radius, height, angle, cosAngle, sinAngle, ring, dirX, dirY, speed;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            spin = minSpin + spinScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + moveX * start;
            posY = centerY + moveY * start;
            posZ = centerZ;
            posY += moveZ * start; /* the original adds the z movement to y */
            posX += velX * age;
            posY += velY * age;
            posZ += velZ * age;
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
            speed = minRise + riseScale * random;
            velX += dirX * speed;
            velY += dirY * speed;
            velZ += height * speed;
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
            p->cosYaw = cosYaw * spin;
            p->sinYaw = sinYaw * spin;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->config = config;
            p->life = 1.0f - age * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}
