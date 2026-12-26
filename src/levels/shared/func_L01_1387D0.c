/* func_L01_1387D0 -- 3552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares one piece of an effect that is attached to a matrix: gives it a random gray, a random place
 * around the axis within the configured height and spread, a random kind, and the speeds at which its
 * brightness rises and falls. The function that follows moves the small cards of a particle group and
 * writes the six vertices of each one. A card falls until it comes to rest; one that has almost no
 * sideways speed looks for the ground below it, at most fifteen of them per call, takes a random turn on
 * the slope that it finds and is laid down there. Cards whose life is over are replaced by the last one.
 * The first and the last vertex of a card are written twice so that all cards form one strip.
 * The retail code also copies the up direction into a temporary matrix and back when a card is laid down.
 * It stores x and y of the point found on the ground in a temporary, then all three coordinates of the same
 * point moved a little off the ground, and reads none of them back: only the height of the moved point is
 * used, from a register. It also tests a second time that a card is not at rest before it moves the card,
 * although nothing in between can have changed that. The new vertical speed of a falling card is stored, then
 * overwritten by the same speed times the drag before anything reads it. Each texture coordinate of a card is
 * converted twice.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct { VEC3 row[4]; } MATRIX43;

/* How the pieces of an effect are made. */
typedef struct PieceConfig {
    float heightMin, heightMax;             /* 0x00 */
    char pad_08[0x10];
    float alphaMin, alphaMax;               /* 0x18 */
    int kindMin, kindMax;                   /* 0x20 */
    float framesMin, framesMax;             /* 0x28 */
    float spread;                           /* 0x30 */
} PieceConfig;

typedef struct Piece {
    char pad_00[0x18];
    VEC3 local;                             /* 0x18 */
    char pad_24[0xC];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    const PieceConfig *config;              /* 0x40 */
    const MATRIX4 *matrix;                  /* 0x44 */
    char pad_48[4];
    int state;                              /* 0x4C */
    int kind;                               /* 0x50 */
    float riseStep;                         /* 0x54 */
    float fallStep;                         /* 0x58 */
    int level;                              /* 0x5C */
    float peak;                             /* 0x60 */
    unsigned char phase;                    /* 0x64 */
    unsigned char alpha;                    /* 0x65 */
    unsigned int color0;                    /* 0x68 */
    unsigned int color1;                    /* 0x6C */
} Piece;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct CardMotion {
    char pad_00[0x38];
    float drag;                             /* 0x38 */
    float gravity;                          /* 0x3C */
    float fallMax;                          /* 0x40 */
} CardMotion;

typedef struct CardParticle {
    float stepSin, stepCos;                 /* 0x00 */
    float cos, sin;                         /* 0x08 */
    VEC3 vel;                               /* 0x10 */
    int state;                              /* 0x1C */
    VEC3 axis;                              /* 0x20 */
    float fade;                             /* 0x2C */
    VEC3 up;                                /* 0x30 */
    float groundY;                          /* 0x3C */
    float life;                             /* 0x40 */
    float lifeStep;                         /* 0x44 */
    const CardMotion *motion;               /* 0x48 */
    unsigned int color;                     /* 0x4C */
    float u0, u1, v0, v1;                   /* 0x50 */
    float width, height;                    /* 0x60 */
    MATRIX43 matrix;                        /* 0x68 */
} CardParticle;

typedef struct CardVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} CardVertex;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int pad_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int a, unsigned int b, float t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);
extern void MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff(MATRIX43 *out, const MATRIX43 *m, int op, float x, float y, float z, float s, float c);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *pos, float bottom, int mask, int flags);
extern float D_L01_002D7CC4;

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Square(const float *v)
{
    return *v * *v;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return Square(&v->x) + Square(&v->y) + Square(&v->z);
}

/* Makes a vector of length one, unless it is nearly zero. */
static __inline__ unsigned char VEC_NormalizeSafe(VEC3 *out, const VEC3 *v)
{
    float square = LengthSquared(v);

    if (square < 9.5367431640625e-07f)
        return 0;
    VEC_Scale(out, v, 1.0f / sqrtf(square));
    return 1;
}

static __inline__ float Random01(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * Random01();
}

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

/* Random whole number from low up to, but without, high. */
static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ int IsZero(float value, float epsilon)
{
    return fabsf(value) <= epsilon;
}

static __inline__ void SetHorizontal(VEC3 *out, const VEC2 *direction, float length)
{
    out->x = length * direction->x;
    out->z = length * direction->y;
}

void func_L01_1387D0(Piece *self)
{
    const PieceConfig *config = self->config;
    float height;
    float spread;

    self->color1 = self->color0 = MU_LerpColor__FUiUif(0xAAAAAA, 0x707070, Random01());
    height = RandomFloat(config->heightMin, config->heightMax);
    spread = config->spread;
    if ((unsigned char)IsZero(spread, 1e-5f)) {
        self->local.x = 0.0f;
        self->local.y = height;
        self->local.z = 0.0f;
    } else {
        float tilt = spread * Random01();
        float turn = Random01() * 2.0f * 3.1415927f;
        VEC2 around;
        float side;

        around.x = cosf(turn);
        around.y = sinf(turn);
        self->local.y = cosf(tilt) * height;
        side = sinf(tilt) * height;
        SetHorizontal(&self->local, &around, side);
    }
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->pos, self->matrix, &self->local);
    self->phase = RandomBelow(0x100);
    self->alpha = (int)(RandomFloat(config->alphaMin, config->alphaMax) * 256.0f);
    if (self->alpha == 0)
        self->alpha = 1;
    self->kind = RandomInt(config->kindMin, config->kindMax);
    self->state = 0;
    self->peak = RandomInt(0x50, 0x7F);
    self->level = 0;
    self->riseStep = self->peak / RandomInt((int)config->framesMin, (int)config->framesMax);
    self->fallStep = -self->peak / RandomInt((int)config->framesMin, (int)config->framesMax);
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float *Subtract(float *out, float a, float b)
{
    *out = a - b;
    return out;
}

static __inline__ float Min1(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, ring;

    out->z = rand() * 9.313226e-10f - 1.0f;
    angle = rand() * (6.2831855f * 4.656613e-10f) - 3.1415927f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = c * ring;
    out->y = s * ring;
}

static __inline__ unsigned int PackUV(float u, float v)
{
    return (unsigned int)(u * 32768.0f) | ((unsigned int)(v * 32768.0f) << 16);
}

#define SET_VERTEX(place, vertexUV, vertexColor, vertexX, vertexY, vertexZ) \
    do {                                                                    \
        CardVertex *vertex = (place);                                       \
        vertex->uv = vertexUV;                                              \
        vertex->color = vertexColor;                                        \
        vertex->x = vertexX;                                                \
        vertex->y = vertexY;                                                \
        vertex->z = vertexZ;                                                \
    } while (0)

/* Two triangles; the ends are doubled to join the strip with the next one. */
#define SET_CARD(vertices, color)                                 \
    do {                                                          \
        SET_VERTEX(&(vertices)[0], uv00, color, x0, y0, z0);      \
        SET_VERTEX(&(vertices)[1], uv00, color, x0, y0, z0);      \
        SET_VERTEX(&(vertices)[2], uv01, color, x1, y1, z1);      \
        SET_VERTEX(&(vertices)[3], uv10, color, x2, y2, z2);      \
        SET_VERTEX(&(vertices)[4], uv11, color, x3, y3, z3);      \
        SET_VERTEX(&(vertices)[5], uv11, color, x3, y3, z3);      \
    } while (0)

/* Moves the cards of a particle group and writes their vertices; returns the number of vertices. */
static int func_L01_138B38(void *data, int maxVertices, PAR_Group *group)
{
    CardVertex *vertices = (CardVertex *)data;
    CardVertex *start = (CardVertex *)data;
    CardVertex *end = start + maxVertices;
    PAR_Group *block;
    unsigned int rays = 0;

    for (block = group->next; block != group; block = block->next) {
        unsigned int space = end - vertices;
        CardParticle *p;
        CardParticle *last;

        /* Each card needs room for six vertices. */
        if (space < block->count * 6) {
            block->count = space / 6u;
            if (block->count == 0)
                continue;
        }
        p = (CardParticle *)block->data + block->first;
        last = p + block->count;
        do {
            float life = p->life;
            const CardMotion *motion = p->motion;

            p->life = life - p->lifeStep;
            if (life < 0.0f) {
                *p = *--last;
            } else {
                if (p->state != 3) {
                    float fall;
                    float velX = p->vel.x;
                    float velY = *Max(&motion->fallMax, Subtract(&fall, p->vel.y, motion->gravity));
                    float velZ = p->vel.z;
                    float x = p->matrix.row[3].x + velX;
                    float y = p->matrix.row[3].y + velY;
                    float z = p->matrix.row[3].z + velZ;
                    float speedX = fabsf(velX);
                    float speedZ = fabsf(velZ);

                    if (p->state == 1 && speedX <= 1e-4f && speedZ <= 1e-4f && rays++ < 15) {
                        CollSurfaceInfo info;
                        VEC3 dir;
                        float distance;

                        info.type = 0;
                        distance = 1e30f;
                        if (!VEC_NormalizeSafe(&dir, &p->vel)) {
                            p->state = 0;
                        } else if (!(unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info,
                                       &p->matrix.row[3], p->matrix.row[3].y - D_L01_002D7CC4, 0x29, 0)) {
                            p->state = 0;
                        } else {
                            VEC3 random;

                            RandomDirection(&random);
                            VEC_Cross(&p->up, &random, &info.normal);
                            if (VEC_NormalizeSafe(&p->up, &p->up)) {
                                VEC3 hit;

                                VEC_AddScaled(&hit, &p->matrix.row[3], &dir, distance);
                                VEC_AddScaled(&hit, &hit, &info.normal, 0.02f);
                                p->groundY = hit.y;
                                p->state = 2;
                                p->vel.x = 0.0f;
                                p->vel.z = 0.0f;
                            } else {
                                p->state = 0;
                            }
                        }
                    }
                    if (p->state == 2 && y <= p->groundY) {
                        MATRIX4 m;

                        VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3((VEC3 *)&m.row[0], (VEC3 *)&m.row[2], &p->up);
                        VEC_Copy((VEC3 *)&m.row[1], &p->up);
                        VEC_Copy(&p->matrix.row[1], (VEC3 *)&m.row[1]);
                        VEC_Copy(&p->matrix.row[0], (VEC3 *)&m.row[2]);
                        p->state = 3;
                    } else if (p->state != 3) {
                        float cosine = p->cos;
                        float sine = p->sin;
                        float stepCos = p->stepCos;
                        float stepSin = p->stepSin;
                        float c = cosine * stepCos - sine * stepSin;
                        float s = sine * stepCos + cosine * stepSin;

                        p->sin = s;
                        p->cos = c;
                        MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff(&p->matrix, &p->matrix, 0, p->axis.x, p->axis.y, p->axis.z, s, c);
                        p->vel.y = velY;
                        p->matrix.row[3].x = x;
                        p->matrix.row[3].y = y;
                        p->matrix.row[3].z = z;
                        VEC_ScaleBy(&p->vel, motion->drag);
                    }
                }
                {
                    float u0 = p->u0;
                    float v0 = p->v0;
                    float v1 = p->v1;
                    float u1 = p->u1;
                    unsigned int uv00 = PackUV(u0, v0);
                    unsigned int uv01 = PackUV(u0, v1);
                    unsigned int uv10 = PackUV(u1, v0);
                    unsigned int uv11 = PackUV(u1, v1);
                    unsigned int color = (p->color & 0xFFFFFF) | ((int)(Min1(p->fade * life, 1.0f) * 255.0f) << 24);
                    const VEC3 *left = &p->matrix.row[0];
                    const VEC3 *up = &p->matrix.row[1];
                    const VEC3 *pos = &p->matrix.row[3];
                    float width = p->width;
                    float height = p->height;
                    float ax = left->x * width;
                    float ay = left->y * width;
                    float az = left->z * width;
                    float bx = up->x * height;
                    float by = up->y * height;
                    float bz = up->z * height;
                    float leftX = pos->x - ax;
                    float leftY = pos->y - ay;
                    float leftZ = pos->z - az;
                    float rightX = pos->x + ax;
                    float rightY = pos->y + ay;
                    float rightZ = pos->z + az;
                    float x0 = leftX - bx, y0 = leftY - by, z0 = leftZ - bz;
                    float x1 = leftX + bx, y1 = leftY + by, z1 = leftZ + bz;
                    float x2 = rightX - bx, y2 = rightY - by, z2 = rightZ - bz;
                    float x3 = rightX + bx, y3 = rightY + by, z3 = rightZ + bz;

                    SET_CARD(vertices, color);
                    vertices += 6;
                }
                p++;
            }
        } while (p != last);
        block->count = last - ((CardParticle *)block->data + block->first);
    }
    return vertices - (CardVertex *)data;
}
