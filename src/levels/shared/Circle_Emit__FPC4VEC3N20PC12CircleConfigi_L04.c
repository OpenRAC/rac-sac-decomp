/* Circle_Emit__FPC4VEC3N20PC12CircleConfigi -- 3208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts one expanding circle with a random life, speed and size taken from the ranges
 * of the configuration. The flake particle system of the level follows in the same file:
 * it ages, turns and drops the flakes, looks for the ground below the ones that no longer
 * drift sideways, at most fifteen in one call, lays them flat where they land, and writes
 * the six vertices of each card. The retail code also builds the whole landing point in a
 * stack temporary, stores its x and y twice and never reads it back: only the height is
 * used. It also tests a second time that a flake has not landed yet before it turns it,
 * although nothing sets that state in between. The new vertical speed of a falling flake is
 * stored, then overwritten by the same speed times the drag before anything reads it. Each
 * texture coordinate of a card is converted twice. The axes of a flake that lands are built
 * in a matrix whose first axis is never read and whose w components and position are never set.
 * Adapted from rac-sac-decomp src/levels/shared/Circle_Emit__FPC4VEC3N20PC12CircleConfigi_L20.c.
 */

typedef struct { float x, y, z; } VEC3;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

extern float sqrtf(float x);
extern float fabsf(float x);

typedef struct CircleConfig {
    float minRadius;                        /* 0x00 */
    float maxRadius;                        /* 0x04 */
    float minSpeed;                         /* 0x08 */
    float maxSpeed;                         /* 0x0C */
    float minLife;                          /* 0x10 */
    float maxLife;                          /* 0x14 */
    unsigned int segments;                  /* 0x18 */
    float unk_1C;                           /* 0x1C */
    float startScale;                       /* 0x20 */
    float unk_24;                           /* 0x24 */
    float width;                            /* 0x28 */
} CircleConfig;

typedef struct CircleParticle {
    float age;                              /* 0x00 */
    float speed;                            /* 0x04 */
    float life;                             /* 0x08 */
    float stepCos;                          /* 0x0C */
    float stepSin;                          /* 0x10 */
    float innerRadius;                      /* 0x14 */
    float startRadius;                      /* 0x18 */
    float radius;                           /* 0x1C */
    const CircleConfig *config;             /* 0x20 */
    const VEC3 *pos;                        /* 0x24 */
    const VEC3 *right;                      /* 0x28 */
    const VEC3 *up;                         /* 0x2C */
} CircleParticle;

extern CircleParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);
extern float cosf(float x);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* The sine follows from the cosine and takes the sign of the angle. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    *sine = s;
}

void Circle_Emit__FPC4VEC3N20PC12CircleConfigi(const VEC3 *pos, const VEC3 *right, const VEC3 *up, const CircleConfig *config, int system)
{
    int count = 0;
    CircleParticle *p = PAR_Emit__FPiii(&count, system, 1);

    if (count) {
        float life = RandomRange(config->minLife, config->maxLife);

        p->age = 0.0f;
        p->life = life;
        p->speed = RandomRange(config->minSpeed, config->maxSpeed);
        SinCos(6.2831855f / (float)config->segments, &p->stepSin, &p->stepCos);
        p->pos = pos;
        p->right = right;
        p->up = up;
        p->config = config;
        p->radius = RandomRange(config->minRadius, config->maxRadius);
        p->startRadius = p->radius * config->startScale;
        p->innerRadius = p->radius * (1.0f - config->width);
    }
}

typedef struct MATRIX43 {
    VEC3 right;                             /* 0x00 */
    VEC3 up;                                /* 0x0C */
    VEC3 forward;                           /* 0x18 */
    VEC3 pos;                               /* 0x24 */
} MATRIX43;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int pad_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

/* How a flake moves. */
typedef struct FlakeConfig {
    char pad_00[0x38];
    float drag;                             /* 0x38 */
    float gravity;                          /* 0x3C */
    float minFallSpeed;                     /* 0x40 */
} FlakeConfig;

typedef enum FlakeState { FLAKE_FALLING, FLAKE_SEARCHING, FLAKE_LANDING, FLAKE_LANDED } FlakeState;

typedef struct Flake {
    float spinSin;                          /* 0x00 */
    float spinCos;                          /* 0x04 */
    float cosine;                           /* 0x08 */
    float sine;                             /* 0x0C */
    VEC3 velocity;                          /* 0x10 */
    int state;                              /* 0x1C */
    VEC3 axis;                              /* 0x20 */
    float fade;                             /* 0x2C */
    VEC3 landedUp;                          /* 0x30, an axis in the ground, up axis of the card once it has landed */
    float floorY;                           /* 0x3C */
    float life;                             /* 0x40 */
    float decay;                            /* 0x44 */
    const FlakeConfig *config;              /* 0x48 */
    unsigned int color;                     /* 0x4C */
    float u0, u1;                           /* 0x50 */
    float v0, v1;                           /* 0x58 */
    float halfWidth;                        /* 0x60 */
    float halfHeight;                       /* 0x64 */
    MATRIX43 matrix;                        /* 0x68 */
} Flake;

typedef struct FlakeVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} FlakeVertex;

extern float D_L04_002F8744;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance,
    CollSurfaceInfo *info, const VEC3 *pos, float bottom, int mask, int flags);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *forward, const VEC3 *up);
extern void MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff(MATRIX43 *out, const MATRIX43 *m, int op,
    float x, float y, float z, float s, float c);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* One of the three components of a vector. */
static __inline__ const float *Component(const VEC3 *v, int i)
{
    return &v->x + i;
}

/* Writes v with unit length, unless it is too short for that. */
static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *v)
{
    float square = *Component(v, 0) * *Component(v, 0) + *Component(v, 1) * *Component(v, 1)
                 + *Component(v, 2) * *Component(v, 2);
    float scale;

    if (square < 9.5367431640625e-07f)
        return 0;
    scale = 1.0f / sqrtf(square);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Picks a random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

/* The vertical speed of a flake after one more step of gravity. */
static __inline__ void AddGravity(float *speed, const Flake *p, const FlakeConfig *config)
{
    *speed = p->velocity.y - config->gravity;
}

static __inline__ const float *MaxOf(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* Turns a sine and cosine pair by another angle. */
static __inline__ void Turn(Flake *p)
{
    float c = p->cosine * p->spinCos - p->sine * p->spinSin;
    float s = p->sine * p->spinCos + p->cosine * p->spinSin;

    p->sine = s;
    p->cosine = c;
}

static __inline__ unsigned int PackUV(float u, float v)
{
    return (unsigned int)u | ((unsigned int)v << 16);
}

static __inline__ void PutVertex(FlakeVertex *vertex, unsigned int uv, unsigned int color, float x, float y, float z)
{
    do {
        vertex->uv = uv;
        vertex->color = color;
        vertex->x = x;
        vertex->y = y;
        vertex->z = z;
    } while (0);
}

/* Writes the four corners of a card as a strip; the first and the last corner are written twice. */
#define PUT_STRIP(v, color, uvA, xA, yA, zA, uvB, xB, yB, zB, uvC, xC, yC, zC, uvD, xD, yD, zD) \
    do { \
        PutVertex(&(v)[0], uvA, color, xA, yA, zA); \
        PutVertex(&(v)[1], uvA, color, xA, yA, zA); \
        PutVertex(&(v)[2], uvB, color, xB, yB, zB); \
        PutVertex(&(v)[3], uvC, color, xC, yC, zC); \
        PutVertex(&(v)[4], uvD, color, xD, yD, zD); \
        PutVertex(&(v)[5], uvD, color, xD, yD, zD); \
    } while (0)

/* Moves the flakes of a group and writes their vertices; returns how many were written. */
static int func_L04_151E20(void *data, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    FlakeVertex *start = (FlakeVertex *)data;
    FlakeVertex *vertices = start;
    FlakeVertex *end = start + maxVertices;
    PAR_Group *node;
    unsigned int searches = 0;

    for (node = group->next; node != group; node = node->next) {
        int room = end - vertices;
        Flake *p;
        Flake *last;

        /* Each flake needs room for six vertices. */
        if (room < node->count * 6u) {
            node->count = room / 6u;
            if (node->count == 0)
                continue;
        }
        p = (Flake *)node->data + node->first;
        last = p + node->count;
        do {
            float life = p->life;
            const FlakeConfig *config = p->config;

            p->life = life - p->decay;
            if (life < 0.0f) {
                *p = *--last;
                continue;
            }
            if (p->state != FLAKE_LANDED) {
                float fall, velX, velY, velZ, x, y, z, absX, absZ;

                velX = p->velocity.x;
                AddGravity(&fall, p, config);
                velY = *MaxOf(&config->minFallSpeed, &fall);
                velZ = p->velocity.z;
                x = p->matrix.pos.x + velX;
                y = p->matrix.pos.y + velY;
                z = p->matrix.pos.z + velZ;
                absX = fabsf(velX);
                absZ = fabsf(velZ);
                if (p->state == FLAKE_SEARCHING && absX <= 0.0001f && absZ <= 0.0001f && searches++ < 15) {
                    float distance;
                    CollSurfaceInfo info;
                    VEC3 direction;

                    distance = 1e30f;
                    info.type = 0;
                    if (!Normalize(&direction, &p->velocity)) {
                        p->state = FLAKE_FALLING;
                    } else if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info,
                                   &p->matrix.pos, p->matrix.pos.y - D_L04_002F8744, 0x29, 0)) {
                        VEC3 random;

                        RandomDirection(&random);
                        Cross(&p->landedUp, &random, &info.normal);
                        if (Normalize(&p->landedUp, &p->landedUp)) {
                            VEC3 landing;

                            AddScaled(&landing, &p->matrix.pos, &direction, distance);
                            AddScaled(&landing, &landing, &info.normal, 0.02f);
                            p->floorY = landing.y;
                            p->state = FLAKE_LANDING;
                            p->velocity.x = 0.0f;
                            p->velocity.z = 0.0f;
                        } else {
                            p->state = FLAKE_FALLING;
                        }
                    } else {
                        p->state = FLAKE_FALLING;
                    }
                }
                if (p->state == FLAKE_LANDING && y <= p->floorY) {
                    MATRIX4 basis;

                    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3((VEC3 *)&basis.right, (VEC3 *)&basis.forward, &p->landedUp);
                    Copy((VEC3 *)&basis.up, &p->landedUp);
                    Copy(&p->matrix.up, (VEC3 *)&basis.up);
                    Copy(&p->matrix.right, (VEC3 *)&basis.forward);
                    p->state = FLAKE_LANDED;
                } else if (p->state != FLAKE_LANDED) {
                    Turn(p);
                    MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff(&p->matrix, &p->matrix, 0,
                        p->axis.x, p->axis.y, p->axis.z, p->sine, p->cosine);
                    p->velocity.y = velY;
                    p->matrix.pos.x = x;
                    p->matrix.pos.y = y;
                    p->matrix.pos.z = z;
                    ScaleBy(&p->velocity, config->drag);
                }
            }
            {
                float u0, u1, v0, v1;
                unsigned int uv0, uv1, uv2, uv3, color;
                const VEC3 *right, *up, *pos;
                float rightX, rightY, rightZ, upX, upY, upZ, x, y, z;
                float x0, y0, z0, x1, y1, z1;
                float ax, ay, az, bx, by, bz, cx, cy, cz, dx, dy, dz;

                v0 = p->v0;
                v0 *= 32768.0f;
                v1 = p->v1;
                v1 *= 32768.0f;
                u0 = p->u0;
                u0 *= 32768.0f;
                u1 = p->u1;
                u1 *= 32768.0f;
                uv0 = PackUV(u0, v0);
                uv1 = PackUV(u0, v1);
                uv2 = PackUV(u1, v0);
                uv3 = PackUV(u1, v1);
                color = (p->color & 0xFFFFFF) | ((int)(MinFloat(1.0f, p->fade * life) * 255.0f) << 24);

                /* The four corners of the card. */
                right = &p->matrix.right;
                up = &p->matrix.up;
                pos = &p->matrix.pos;
                rightX = right->x * p->halfWidth;
                rightY = right->y * p->halfWidth;
                rightZ = right->z * p->halfWidth;
                upX = up->x * p->halfHeight;
                upY = up->y * p->halfHeight;
                upZ = up->z * p->halfHeight;
                x = pos->x;
                y = pos->y;
                z = pos->z;
                x1 = x - rightX;
                y1 = y - rightY;
                z1 = z - rightZ;
                x0 = x + rightX;
                y0 = y + rightY;
                z0 = z + rightZ;
                cx = x1 - upX;
                cy = y1 - upY;
                cz = z1 - upZ;
                dx = x0 - upX;
                dy = y0 - upY;
                dz = z0 - upZ;
                bx = x1 + upX;
                by = y1 + upY;
                bz = z1 + upZ;
                ax = x0 + upX;
                ay = y0 + upY;
                az = z0 + upZ;

                PUT_STRIP(vertices, color, uv0, cx, cy, cz, uv1, bx, by, bz, uv2, dx, dy, dz, uv3, ax, ay, az);
                vertices += 6;
            }
            p++;
        } while (p != last);
        node->count = last - ((Flake *)node->data + node->first);
    }
    return vertices - start;
}
