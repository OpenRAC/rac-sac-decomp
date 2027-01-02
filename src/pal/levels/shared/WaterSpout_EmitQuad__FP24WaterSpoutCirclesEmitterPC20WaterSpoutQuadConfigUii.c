/* WaterSpout_EmitQuad__FP24WaterSpoutCirclesEmitterPC20WaterSpoutQuadConfigUii -- 2408 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits water drops, drawn as square cards, that fly in an arc from a random point of one circle
 * to a random point of another.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, z; } FlatVector;

typedef struct WaterSpoutCirclesEmitter {
    VEC3 startCenter;                       /* 0x00 */
    VEC3 startNormal;                       /* 0x0C */
    VEC3 endCenter;                         /* 0x18 */
    VEC3 endNormal;                         /* 0x24 */
    float startRadius;                      /* 0x30 */
    float endRadius;                        /* 0x34 */
    float minSpeed;                         /* 0x38 */
    float maxSpeed;                         /* 0x3C */
    float minRise;                          /* 0x40 */
    float maxRise;                          /* 0x44 */
} WaterSpoutCirclesEmitter;

typedef struct WaterSpoutQuadConfig {
    float minSize;                          /* 0x00 */
    float maxSize;                          /* 0x04 */
    float minFadeIn;                        /* 0x08 */
    float maxFadeIn;                        /* 0x0C */
    float minFadeOut;                       /* 0x10 */
    float maxFadeOut;                       /* 0x14 */
    unsigned int firstColor;                /* 0x18 */
    unsigned int lastColor;                 /* 0x1C */
} WaterSpoutQuadConfig;

typedef struct WaterSpoutQuad {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float gravity;                          /* 0x18 */
    float floorY;                           /* 0x1C */
    float size;                             /* 0x20 */
    float fade;                             /* 0x24 */
    float fadeOut;                          /* 0x28 */
    float fadeIn;                           /* 0x2C */
    unsigned int color;                     /* 0x30 */
    char pad_34[0xC];
} WaterSpoutQuad;

extern const VEC3 G_UpVector;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

#define PI 3.14159274f
#define FRAME_TIME (1.0f / 25.0f)

/* rand() goes up to 2^31. */
static __inline__ float Random01(void)
{
    return (float)rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * Random01();
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - PI;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* A vector that is too short becomes the fallback. */
static __inline__ void Normalize(VEC3 *v, const VEC3 *fallback, float minSquared)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < minSquared) {
        SetVec3(v, fallback->x, fallback->y, fallback->z);
    } else {
        float inv = 1.0f / sqrtf(lengthSquared);

        SetVec3(v, inv * v->x, inv * v->y, inv * v->z);
    }
}

#define SAME_VEC3(a, b) \
    ((unsigned char)NearlyEqual((a)->x, (b)->x) && (unsigned char)NearlyEqual((a)->y, (b)->y) && (unsigned char)NearlyEqual((a)->z, (b)->z))

/* A random unit vector in the horizontal plane. */
static __inline__ void RandomFlatDirection(VEC3 *out)
{
    float angle = Random01() * 2.0f * PI;

    out->x = cosf(angle);
    out->z = sinf(angle);
    out->y = 0.0f;
}

/* A random unit vector in the plane with this normal. */
#define RANDOM_IN_PLANE(out, normal) \
    { \
        VEC3 direction; \
        if (SAME_VEC3(&G_UpVector, normal)) { \
            RandomFlatDirection(out); \
        } else { \
            RandomDirection(&direction); \
            Cross(out, &direction, normal); \
            Normalize(out, &G_UpVector, 9.53674316e-07f); \
        } \
    }

/* Goes a distance along a direction; the direction becomes the point reached. */
static __inline__ void MoveAlong(VEC3 *v, const VEC3 *from, float distance)
{
    v->x = from->x + v->x * distance;
    v->y = from->y + v->y * distance;
    v->z = from->z + v->z * distance;
}

/* Gives the vector a new length and returns the one it had. */
static __inline__ float SetFlatLength(FlatVector *v, float newLength)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

void WaterSpout_EmitQuad__FP24WaterSpoutCirclesEmitterPC20WaterSpoutQuadConfigUii(WaterSpoutCirclesEmitter *self, const WaterSpoutQuadConfig *config, unsigned int wanted, int system)
{
    int count = 0;
    WaterSpoutQuad *first = PAR_Emit__FPiii(&count, system, wanted);
    int i;

    if (count == 0)
        return;
    for (i = 0; i < count; i++) {
        WaterSpoutQuad *p = &first[i];
        VEC3 start;

        RANDOM_IN_PLANE(&start, &self->startNormal)
        MoveAlong(&start, &self->startCenter, RandomRange(0.0f, self->startRadius));
        {
            VEC3 end;
            float speed, rise;

            RANDOM_IN_PLANE(&end, &self->endNormal)
            MoveAlong(&end, &self->endCenter, RandomRange(0.0f, self->endRadius));
            speed = RandomRange(self->minSpeed, self->maxSpeed);
            rise = RandomRange(self->minRise, self->maxRise);
            {
                FlatVector direction;
                float distance, time, drop;

                direction.x = end.x - start.x;
                direction.z = end.z - start.z;
                distance = SetFlatLength(&direction, 1.0f);
                time = distance / speed;
                drop = 2.0f * (start.y - end.y + rise * time);
                if (drop > 0.0f)
                    drop = -drop;
                p->gravity = drop / (time * time) * FRAME_TIME * FRAME_TIME;
                p->pos.x = start.x;
                p->pos.y = start.y;
                p->pos.z = start.z;
                p->velocity.x = speed * FRAME_TIME * direction.x;
                p->velocity.z = speed * FRAME_TIME * direction.z;
                p->velocity.y = rise * FRAME_TIME;
                p->floorY = end.y;
            }
        }
        p->size = RandomRange(config->minSize, config->maxSize);
        p->fade = 0.0f;
        p->fadeIn = RandomRange(config->minFadeIn, config->maxFadeIn);
        p->fadeOut = RandomRange(config->minFadeOut, config->maxFadeOut);
        p->color = MU_LerpColor__FUiUif(config->firstColor, config->lastColor, RandomRange(0.0f, 1.0f));
    }
}
