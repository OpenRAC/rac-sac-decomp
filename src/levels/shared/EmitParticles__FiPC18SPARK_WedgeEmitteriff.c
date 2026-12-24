/* EmitParticles__FiPC18SPARK_WedgeEmitteriff -- 1268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits spark particles inside a wedge turned by a matrix, flying away from its
 * tip, each with its own width, life, speed and length. Part of them leave
 * through the front, the others through the back. As in the retail code, the
 * forward part of the direction is negated in place for the back; the variable
 * is not read again after the vector is made.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 row[3]; } MATRIX3;

typedef struct SPARK_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float field_18;                         /* 0x18 */
    float length0, length1;                 /* 0x1C */
    unsigned int color;                     /* 0x24 */
} SPARK_Config;

typedef struct SPARK_WedgeEmitter {
    MATRIX3 mtx;                            /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float radius0, radius1;                 /* 0x30 */
    float yaw;                              /* 0x38, half angles of the wedge */
    float pitch;                            /* 0x3C */
    float field_40;                         /* 0x40 */
    float frontChance;                      /* 0x44, 0 to 1 */
    const SPARK_Config *config;             /* 0x48 */
} SPARK_WedgeEmitter;

typedef struct SPARK_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    float field_28;                         /* 0x28 */
    float length;                           /* 0x2C */
    float field_30;                         /* 0x30 */
} SPARK_Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* A vector as a value. */
#define MAKE_VEC3(x, y, z) \
    ({ \
        VEC3 made = { x, y, z }; \
        made; \
    })

/* Direction between the x and z axes, raised by the pitch, or its mirror image in x. */
#define WEDGE_DIRECTION(yaw, pitch, front) \
    ({ \
        float cosYaw = cosf(yaw); \
        float sinYaw = SineOf(yaw, cosYaw); \
        float cosPitch = cosf(pitch); \
        float sinPitch = SineOf(pitch, cosPitch); \
        float forward = cosPitch * cosYaw; \
        VEC3 direction = MAKE_VEC3(forward = (front) ? forward : -forward, sinPitch, cosPitch * sinYaw); \
        direction; \
    })

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *e, int wanted, float age, float step)
{
    const SPARK_Config *config = e->config;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float widthMin = config->width0;
    float widthRange = (config->width1 - widthMin) * 4.656613e-10f;
    float lifeMin = config->life0;
    float lifeRange = (config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = config->speed0;
    float speedRange = (config->speed1 - speedMin) * 4.656613e-10f;
    float yawMin = -e->yaw;
    float yawRange = (e->yaw + e->yaw) * 4.656613e-10f;
    float pitchMin = -e->pitch;
    float pitchRange = (e->pitch + e->pitch) * 4.656613e-10f;
    float lengthMin = config->length0;
    float lengthRange = (config->length1 - lengthMin) * 4.656613e-10f;
    float frontChance = e->frontChance;
    float field_18 = config->field_18;
    unsigned int color = config->color;
    const VEC3 *center = &e->center;
    float time = age;

    rand();
    while (wanted > 0) {
        int count;
        SPARK_Particle *parts = PAR_Emit__FPiii(&count, system, wanted);
        SPARK_Particle *p;
        SPARK_Particle *end;

        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float yawRand = rand();
            float pitchRand = rand();
            float lengthRand = rand();
            float frontRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float width = widthMin + widthRange * widthRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float yaw = yawMin + yawRange * yawRand;
            float pitch = pitchMin + pitchRange * pitchRand;
            float length = lengthMin + lengthRange * lengthRand;
            int front = frontRand * 4.656613e-10f <= frontChance;
            VEC3 local = WEDGE_DIRECTION(yaw, pitch, front);
            VEC3 dir;
            float rate;

            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, &e->mtx, &local);
            AddScaled(&p->pos, center, &dir, radius);
            Scale(&p->vel, &dir, speed);
            rate = 1.0f / life;
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->width = width;
            p->field_28 = field_18;
            p->length = length;
            p->color = color;
            p->field_30 = e->field_40;
            time += step;
        }
        wanted -= count;
    }
}
