/* EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff -- 1472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits pesticide particles from one point inside a cone around the vertical
 * axis; every particle gets a random life, speed, size, angle and spin.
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

static __inline__ void VEC_Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

typedef struct PESTICIDE_Config {
    float size0, size1;                     /* 0x00 */
    float start0, start1;                   /* 0x08 */
    float fadeTime;                         /* 0x10 */
    float growTime;                         /* 0x14 */
    float field_18;                         /* 0x18 */
    float life0, life1;                     /* 0x1C */
    float speed0, speed1;                   /* 0x24 */
    float field_2C;                         /* 0x2C */
    float spin0, spin1;                     /* 0x30 */
    float turn0, turn1;                     /* 0x38 */
    unsigned int color;                     /* 0x40 */
    float scale0, scale1;                   /* 0x44 */
    float field_4C;                         /* 0x4C */
} PESTICIDE_Config;

typedef struct PESTICIDE_ConeUpEmitter {
    VEC3 center;                            /* 0x00 */
    float cosMin;                           /* 0x0C */
    float field_10;                         /* 0x10 */
    const PESTICIDE_Config *config;         /* 0x14 */
} PESTICIDE_ConeUpEmitter;

typedef struct PESTICIDE_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    float fadeStart;                        /* 0x08 */
    float grow;                             /* 0x0C */
    float growRate;                         /* 0x10 */
    float field_14;                         /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    VEC3 vel;                               /* 0x24 */
    unsigned int color;                     /* 0x30 */
    float size;                             /* 0x34 */
    float growth;                           /* 0x38 */
    float field_3C;                         /* 0x3C */
    float spin;                             /* 0x40 */
    float cosine, sine;                     /* 0x44 */
    float scale;                            /* 0x4C */
    float field_50;                         /* 0x50 */
    float turn;                             /* 0x54 */
    float field_58;                         /* 0x58 */
    int pad_5C;
} PESTICIDE_Particle;

extern PESTICIDE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

void EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(int system, const PESTICIDE_ConeUpEmitter *e, int wanted, float age, float step)
{
    int count;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float startMin = e->config->start0;
    float startRange = (e->config->start1 - startMin) * 4.656613e-10f;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    unsigned int color = e->config->color;
    float cosMin = e->cosMin;
    float cosRange = (1.0f - cosMin) * 4.656613e-10f;
    float turnMin = e->config->turn0;
    float turnRange = (e->config->turn1 - turnMin) * 4.656613e-10f;
    float spinMin = e->config->spin0;
    float spinRange = (e->config->spin1 - spinMin) * 4.656613e-10f;
    float scaleMin = e->config->scale0;
    float scaleRange = (e->config->scale1 - scaleMin) * 4.656613e-10f;
    float field2C = e->config->field_2C;
    float field4C = e->config->field_4C;
    float growRate = 1.0f / e->config->growTime;
    float field18 = e->config->field_18;
    float field10 = e->field_10;
    float fadeTime = e->config->fadeTime;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    PESTICIDE_Particle *parts;
    PESTICIDE_Particle *p;
    PESTICIDE_Particle *end;

    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float sizeRand = rand();
            float startRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float coneRand = rand();
            float phiRand = rand();
            float spinRand = rand();
            float turnRand, scaleRand, signRand;
            float size, start, life, speed, cosTheta, sinTheta, phi, spin, angle, turn, scale;
            float cosPhi, sinPhi, cosine, sine, rate;
            float dirX, dirZ, x, y, z, velX, velY, velZ;

            rand();
            turnRand = rand();
            scaleRand = rand();
            signRand = rand();
            size = sizeMin + sizeRange * sizeRand;
            start = startMin + startRange * startRand;
            turn = turnMin + turnRange * turnRand;
            life = lifeMin + lifeRange * lifeRand;
            speed = speedMin + speedRange * speedRand;
            cosTheta = cosMin + cosRange * coneRand;
            phi = phiRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            spin = spinMin + spinRange * spinRand;
            angle = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            scale = scaleMin + scaleRange * scaleRand;
            if (signRand < 1073741824.0f) {
                spin = -spin;
                turn = -turn;
            }
            cosPhi = cosf(phi);
            sinPhi = SineOf(phi, cosPhi);
            sinTheta = sqrtf(1.0f - cosTheta * cosTheta);
            rate = 1.0f / life;
            dirX = cosPhi * sinTheta;
            dirZ = sinPhi * sinTheta;
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            p->cosine = cosine;
            p->sine = sine;
            velX = dirX * speed;
            velY = cosTheta * speed;
            velZ = dirZ * speed;
            x = centerX + velX * time;
            y = centerY + velY * time;
            z = centerZ + velZ * time;
            VEC_Set(&p->pos, x, y, z);
            VEC_Set(&p->vel, velX, velY, velZ);
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->grow = 1.0f - time * growRate;
            p->scale = scale;
            p->spin = spin;
            p->turn = turn;
            p->field_3C = field2C;
            p->size = start;
            p->growth = size - start;
            p->color = color;
            p->fadeStart = 1.0f - fadeTime / life;
            p->growRate = growRate;
            p->field_50 = field4C;
            p->field_14 = field18;
            p->field_58 = field10;
            time += step;
        }
        wanted -= count;
    }
}
