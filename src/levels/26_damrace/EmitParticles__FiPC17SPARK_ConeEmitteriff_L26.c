/* EmitParticles__FiPC17SPARK_ConeEmitteriff -- 1168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the particles of a cone-shaped spark emitter: each one starts at a
 * random distance from the centre, along a random direction inside the cone,
 * with its own size, speed, length and life, and its age is spread over the
 * step. The retail code also clears each direction before it fills it in, and
 * copies it twice on the stack.
 */

/* The coordinates can also be read as an array. */
typedef struct {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;

typedef struct { VEC3 row[3]; } MATRIX3;

typedef struct SPARK_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float field_18;                         /* 0x18 */
    float length0, length1;                 /* 0x1C */
    unsigned int color;                     /* 0x24 */
} SPARK_Config;

typedef struct SPARK_ConeEmitter {
    MATRIX3 mtx;                            /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float radius0, radius1;                 /* 0x30 */
    float angle;                            /* 0x38, half angle of the cone */
    float field_3C;                         /* 0x3C */
    const SPARK_Config *config;             /* 0x40 */
} SPARK_ConeEmitter;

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

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->u.s.x = scale * in->u.s.x;
    out->u.s.y = scale * in->u.s.y;
    out->u.s.z = scale * in->u.s.z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->u.s.x = base->u.s.x + dir->u.s.x * scale;
    out->u.s.y = base->u.s.y + dir->u.s.y * scale;
    out->u.s.z = base->u.s.z + dir->u.s.z * scale;
}

void EmitParticles__FiPC17SPARK_ConeEmitteriff(int system, const SPARK_ConeEmitter *e, int wanted, float age, float step)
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
    float angleRange = e->angle * 4.656613e-10f;
    float lengthMin = config->length0;
    float lengthRange = (config->length1 - lengthMin) * 4.656613e-10f;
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
            float angleRand = rand();
            float turnRand = rand();
            float lengthRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float width = widthMin + widthRange * widthRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float angle = 0.0f /* the smallest angle */ + angleRange * angleRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float length = lengthMin + lengthRange * lengthRand;
            /* The direction at an angle from the z axis, turned around it. */
            VEC3 local = ({
                float cosAngle = cosf(angle);
                float sinAngle = SineOf(angle, cosAngle);
                float cosTurn = cosf(turn);
                float sinTurn = SineOf(turn, cosTurn);
                VEC3 direction = ({
                    VEC3 made = { sinAngle * sinTurn, sinAngle * cosTurn, cosAngle };
                    made;
                });
                direction;
            });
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
            p->field_30 = e->field_3C;
            time += step;
        }
        wanted -= count;
    }
}
