/* WaterSpout_EmitStreak__FP24WaterSpoutCirclesEmitterPC22WaterSpoutStreakConfigUii -- 3516 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits water streaks that fly in an arc from a random point of one circle to a random point of
 * another. The second routine updates and draws the drops of the particle system declared next in
 * the module: they fall, fade out once they reach the floor and are then removed.
 *
 * The size of a streak is first set to 1 and then replaced by a random one before it is
 * read, as in the original code.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, z; } FlatVector;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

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

typedef struct WaterSpoutStreakConfig {
    float field_00;                         /* 0x00 */
    float field_04;
    float minSize;                          /* 0x08 */
    float maxSize;                          /* 0x0C */
    float minFadeIn;                        /* 0x10 */
    float maxFadeIn;                        /* 0x14 */
    float minFadeOut;                       /* 0x18 */
    float maxFadeOut;                       /* 0x1C */
    unsigned int firstColor;                /* 0x20 */
    unsigned int lastColor;                 /* 0x24 */
} WaterSpoutStreakConfig;

typedef struct WaterSpoutStreak {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float gravity;                          /* 0x18 */
    float floorY;                           /* 0x1C */
    float size;                             /* 0x20 */
    float fade;                             /* 0x24 */
    float fadeOut;                          /* 0x28 */
    float fadeIn;                           /* 0x2C */
    float field_30;                         /* 0x30 */
    unsigned int color;                     /* 0x34 */
} WaterSpoutStreak;

typedef struct WaterDrop {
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
} WaterDrop;

extern const VEC3 G_UpVector;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]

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

void WaterSpout_EmitStreak__FP24WaterSpoutCirclesEmitterPC22WaterSpoutStreakConfigUii(WaterSpoutCirclesEmitter *self, const WaterSpoutStreakConfig *config, unsigned int wanted, int system)
{
    int count = 0;
    WaterSpoutStreak *first = PAR_Emit__FPiii(&count, system, wanted);
    int i;

    if (count == 0)
        return;
    for (i = 0; i < count; i++) {
        WaterSpoutStreak *p = &first[i];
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
                p->size = 1.0f;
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
        p->field_30 = RandomRange(config->field_00, config->field_04);
        p->color = MU_LerpColor__FUiUif(config->firstColor, config->lastColor, RandomRange(0.0f, 1.0f));
    }
}

/* Draws a square card with the whole texture of a particle system. */
#define DRAW_CARD(pos, size, color, group) \
        DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, pos, PAR_GetSystemMaterial__Fi((group)->system), \
            size, size, color, 0, 0.0f, 1.0f, 0.0f, 1.0f)

static __inline__ void AddVec3(VEC3 *v, const VEC3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

/* Adds a step to a value that may not go above a limit. */
static __inline__ void AddLimited(float *value, float step, const float *limit)
{
    *value += step;
    if (*value > *limit)
        *value = *limit;
}

static int func_L27_0FF660(u128 *buffer, int size, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    u128 *bufferEnd = buffer + size;
    const DRAW_RenderContext *view;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        unsigned int capacity = bufferEnd - buffer;
        WaterDrop *p, *end;

        if (capacity < node->count * 2) {
            node->count = capacity / 2;
            if (node->count == 0)
                continue;
        }
        p = (WaterDrop *)node->data + node->first;
        end = p + node->count;
        do {
            float half;
            float x, y, w, inv, screenX, screenY, sx, sy, extentX, extentY;

            if (p->pos.y <= p->floorY) {
                if (p->fade <= 1.0f)
                    p->fade -= p->fadeOut;
                if (p->fade <= 0.0f) {
                    *p = *--end;
                    continue;
                }
            } else {
                if (p->fade <= 1.0f) {
                    float limit = 1.0f;

                    AddLimited(&p->fade, p->fadeIn, &limit);
                }
                p->velocity.y += p->gravity;
                AddVec3(&p->pos, &p->velocity);
            }
            half = p->size * p->fade;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = p->pos.x * m00 + p->pos.y * m10 + p->pos.z * m20 + m30;
                y = p->pos.x * m01 + p->pos.y * m11 + p->pos.z * m21 + m31;
                w = p->pos.x * m03 + p->pos.y * m13 + p->pos.z * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                screenX = x * inv;
                screenY = y * inv;
                sx = scaleX * (half * inv);
                sy = scaleY * (half * inv);
                extentX = fabsf(screenX) - sx;
                extentY = fabsf(screenY) - sy;
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            DRAW_CARD(&p->pos, half, p->color, group);
next:
            p++;
        } while (p != end);
        node->count = end - ((WaterDrop *)node->data + node->first);
    }
    return 0;
}
