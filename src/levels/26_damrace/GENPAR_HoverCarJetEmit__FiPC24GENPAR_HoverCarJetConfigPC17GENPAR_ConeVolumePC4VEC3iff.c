/* GENPAR_HoverCarJetEmit__FiPC24GENPAR_HoverCarJetConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 1272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the jet of a hovering car inside a cone. Each one follows the velocity of the caller and is pushed away from the tip.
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

typedef struct GENPAR_HoverCarJetConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0x10];
    float minSpeed;                         /* 0x1C */
    char pad_20[0x4];
    float lifeScale;                        /* 0x24 */
    float sizeScale;                        /* 0x28 */
    char pad_2C[0xC];
    float speedScale;                       /* 0x38 */
} GENPAR_HoverCarJetConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 apex;                              /* 0x24 */
    char pad_30[4];
    float minDistance;                      /* 0x34 */
    float maxDistance;                      /* 0x38 */
    float minTurn;                          /* 0x3C */
    float maxTurn;                          /* 0x40 */
    float distanceScale;                    /* 0x44 */
    float spreadScale;                      /* 0x48 */
    float turnScale;                        /* 0x4C */
} GENPAR_ConeVolume;

typedef struct HoverCarJetParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_HoverCarJetConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float size;                             /* 0x24 */
} HoverCarJetParticle;

/* Brings an angle that is at most one turn out of range back to -pi..pi. */
static __inline__ float NormalizeAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

void GENPAR_HoverCarJetEmit__FiPC24GENPAR_HoverCarJetConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_HoverCarJetConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minDistance = volume->minDistance;
    float distanceScale = volume->distanceScale;
    float spreadScale = volume->spreadScale;
    float minTurn = volume->minTurn;
    float turnScale = volume->turnScale;
    float apexX = volume->apex.x;
    float apexY = volume->apex.y;
    float apexZ = volume->apex.z;
    float m00 = volume->axisX.x;
    float m01 = volume->axisX.y;
    float m02 = volume->axisX.z;
    float m10 = volume->axisY.x;
    float m11 = volume->axisY.y;
    float m12 = volume->axisY.z;
    float m20 = volume->axisZ.x;
    float m21 = volume->axisZ.y;
    float m22 = volume->axisZ.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        HoverCarJetParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        HoverCarJetParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, size;
            float posX, posY, posZ, velX, velY, velZ, speed;
            float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = apexX + velX * age;
            posY = apexY + velY * age;
            posZ = apexZ + velZ * age;
            random = (float)rand();
            distance = minDistance + distanceScale * random;
            random = (float)rand();
            turn = NormalizeAngle(minTurn + turnScale * random);
            cosTurn = cosf(turn);
            sinTurn = SinFromCos(turn, cosTurn);
            random = (float)rand();
            spread = spreadScale * random + 0.0f;
            cosSpread = cosf(spread);
            sinSpread = SinFromCos(spread, cosSpread);
            alongX = cosTurn * sinSpread;
            alongY = sinTurn * sinSpread;
            dirX = cosSpread * m20 + alongY * m10 + alongX * m00;
            dirY = cosSpread * m21 + alongY * m11 + alongX * m01;
            dirZ = cosSpread * m22 + alongY * m12 + alongX * m02;
            posX += dirX * distance;
            posY += dirY * distance;
            posZ += dirZ * distance;
            random = (float)rand();
            speed = minSpeed + speedScale * random;
            velX += dirX * speed;
            velY += dirY * speed;
            velZ += dirZ * speed;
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
