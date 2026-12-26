/* AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if -- 3216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lens flare of an attention getter. The flare is moved along the line of sight, by
 * the given distance, so that the object it belongs to does not hide it. The unit also holds the
 * renderer of the pieces that fall, land and stay on the ground.
 *
 * Adapted from rac-sac-decomp src/levels/shared/AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if_L01.c.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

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

extern float sqrtf(float x);
typedef struct AttentionGetter_Flare AttentionGetter_Flare;

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    unsigned int pos[2];                    /* 0x08 */
} DRAW_VertexUVColorPos;

typedef struct FLARE_ClusterConfig {
    float baseSize;                         /* 0x00 */
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    unsigned int texture;                   /* 0x00 */
    unsigned int material;                  /* 0x04 */
    FLARE_ClusterConfig cluster;            /* 0x08 */
} AttentionGetter_FlareConfig;

extern MATRIX4 g_cam_worldMat;
extern DRAW_VertexUVColorPos *FLARE_Draw2DBegin__Fii(int clusters, int cards);
extern void FLARE_Draw2DEnd__FiUi(int count, unsigned int material);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int lorez);
extern DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const AttentionGetter_Flare *cluster, const FLARE_ClusterConfig *config, int cards, float size, float cosA, float sinA, const VEC3 *pos, int depth, const DRAW_RenderContext *render, unsigned int material);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return &g_cam_worldMat;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

/* The unit vector of a direction, or the fallback when the direction is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSquared);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

void AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(const AttentionGetter_Flare *flare, AttentionGetter_FlareConfig *config, float size, float cosA, float sinA, const VEC3 *pos, int depth, float distance)
{
    const MATRIX4 *camera = GetCameraMatrix();
    const VEC3 *front = (const VEC3 *)camera->m[2];
    VEC3 toFlare;
    VEC3 direction;
    VEC3 center;
    const FLARE_ClusterConfig *cluster;
    unsigned int material;
    DRAW_VertexUVColorPos *vertices;

    Sub(&toFlare, pos, (const VEC3 *)camera->m[3]);
    NormalizeOr(&direction, &toFlare, front);
    AddScaled(&center, pos, &direction, distance);
    cluster = &config->cluster;
    material = config->material;
    vertices = FLARE_Draw2DBegin__Fii(1, 2);
    if (vertices) {
        const DRAW_RenderContext *render = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(material));
        int count = FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(vertices, flare, cluster, 2, size, cosA, sinA, &center, depth, render, material) - vertices;

        if (count) {
            FLARE_Draw2DEnd__FiUi(count, material);
        }
    }
}

typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int pad_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

/* The axes of a piece and its place. */
typedef struct FallMatrix {
    VEC3 left, up, at, pos;                 /* 0x00 */
} FallMatrix;

typedef struct FallConfig {
    char pad_00[0x38];
    float drag;                             /* 0x38 */
    float gravity;                          /* 0x3C */
    float lowestSpeed;                      /* 0x40 */
} FallConfig;

typedef struct FallParticle {
    float turnSine, turnCosine;             /* 0x00 */
    float cosine, sine;                     /* 0x08 */
    VEC3 vel;                               /* 0x10 */
    int state;                              /* 0x1C: 0 falls, 1 falls and looks for the ground, 2 has found it, 3 at rest */
    VEC3 axis;                              /* 0x20 */
    float fadeRate;                         /* 0x2C */
    VEC3 restAxis;                          /* 0x30 */
    float ground;                           /* 0x3C */
    float life;                             /* 0x40 */
    float lifeStep;                         /* 0x44 */
    const FallConfig *config;               /* 0x48 */
    unsigned int color;                     /* 0x4C */
    float u0, u1, v0, v1;                   /* 0x50 */
    float halfWidth, halfHeight;            /* 0x60 */
    FallMatrix mtx;                         /* 0x68 */
} FallParticle;

extern int rand(void);
extern float cosf(float x);
extern float D_L18_002763C4;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *surface, const VEC3 *from, float bottom, int mask, int flags);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);
typedef int MatrixOpRotateAxisEnum;
extern void MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff(FallMatrix *out, const FallMatrix *m, MatrixOpRotateAxisEnum operation, float x, float y, float z, float sine, float cosine);

/* The larger of two values. */
static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ void Subtract(float *out, float a, float b)
{
    *out = a - b;
}

static __inline__ float Min(float a, float b)
{
    return (b + a - __builtin_fabsf(a - b)) * 0.5f;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* The square of a value. */
static __inline__ float Square(const float *value)
{
    return *value * *value;
}

/* The unit vector of a direction; does nothing and returns 0 when the direction is almost zero. */
static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = Square(&v->x) + Square(&v->y) + Square(&v->z);

    if (lengthSquared < 1.0f / 1048576.0f) {
        return 0;
    }
    Scale(out, v, 1.0f / sqrtf(lengthSquared));
    return 1;
}

static __inline__ void AddScaledDirect(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Sine of an angle from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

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

/* The turn of an angle by another one. */
static __inline__ void Turn(FallParticle *p)
{
    float cosine = p->cosine, sine = p->sine, c = p->turnCosine, s = p->turnSine;

    p->cosine = cosine * c - sine * s;
    p->sine = sine * c + cosine * s;
}

/* A texture place in one word, each part from 0 to 32768. */
static __inline__ unsigned int PackUV(float u, float v)
{
    return (unsigned int)(u * 32768.0f) | ((unsigned int)(v * 32768.0f) << 16);
}

typedef struct FallVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} FallVertex;

static __inline__ void SetVertex(FallVertex *vertex, unsigned int uv, unsigned int color, float x, float y, float z)
{
    do {
        vertex->uv = uv;
        vertex->color = color;
        vertex->pos.x = x;
        vertex->pos.y = y;
        vertex->pos.z = z;
    } while (0);
}

/* Writes a card with the given center, half sides and texture corners. */
static __inline__ void WriteCard(FallVertex *next, const VEC3 *pos, const VEC3 *left, const VEC3 *up, float halfWidth, float halfHeight, unsigned int uv0, unsigned int uv1, unsigned int uv2, unsigned int uv3, unsigned int color)
{
    float ax = left->x * halfWidth, ay = left->y * halfWidth, az = left->z * halfWidth;
    float bx = up->x * halfHeight, by = up->y * halfHeight, bz = up->z * halfHeight;

    float x0 = pos->x - ax, y0 = pos->y - ay, z0 = pos->z - az;
    float x1 = pos->x + ax, y1 = pos->y + ay, z1 = pos->z + az;
    float x00 = x0 - bx, y00 = y0 - by, z00 = z0 - bz;
    float x01 = x0 + bx, y01 = y0 + by, z01 = z0 + bz;
    float x10 = x1 - bx, y10 = y1 - by, z10 = z1 - bz;
    float x11 = x1 + bx, y11 = y1 + by, z11 = z1 + bz;

    do {
        SetVertex(&next[0], uv0, color, x00, y00, z00);
        SetVertex(&next[1], uv0, color, x00, y00, z00);
        SetVertex(&next[2], uv1, color, x01, y01, z01);
        SetVertex(&next[3], uv2, color, x10, y10, z10);
        SetVertex(&next[4], uv3, color, x11, y11, z11);
        SetVertex(&next[5], uv3, color, x11, y11, z11);
    } while (0);
}

/* The second function of the unit. Moves pieces that fall, slow down and turn. At most fifteen pieces a call that
   fall straight look for the ground below them; a piece that reaches the ground lies down on it with a random
   direction and stays. Writes each piece as a card of six vertices.
   As in the retail code, the test that a piece is not at rest is made twice. The retail code also stores the x and
   the y of the point on the ground, then all of the same point moved off the surface, and reads none of them back:
   only the height of the moved point is used, from a register. When a piece lies down, its up direction is copied
   into a temporary matrix and back. The new vertical speed of a falling piece is stored, then overwritten by the
   same speed times the drag before anything reads it. Each texture coordinate of a card is converted twice. */
static int TesselateFallingPieces(FallVertex *vertices, int maxVertices, PAR_Group *group)
{
    FallVertex *next = vertices;
    FallVertex *limit = vertices + maxVertices;
    PAR_Group *node;
    unsigned int searches = 0;

    for (node = group->next; node != group; node = node->next) {
        FallParticle *p, *end;

        if ((unsigned int)(limit - next) < node->count * 6) {
            node->count = (unsigned int)(limit - next) / 6;
            if (node->count == 0)
                continue;
        }
        p = (FallParticle *)node->data + node->first;
        end = p + node->count;
        do {
            float life = p->life;
            const FallConfig *config;

            p->life = life - p->lifeStep;
            config = p->config;
            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            if (p->state != 3) {
                CollSurfaceInfo surface;
                VEC3 dir, random, hit;
                MATRIX4 mtx;
                float velX, velY, velZ, x, y, z, absX, absZ, speed;

                velX = p->vel.x;
                Subtract(&speed, p->vel.y, config->gravity);
                velY = *Max(&speed, &config->lowestSpeed);
                x = p->mtx.pos.x + velX;
                absX = __builtin_fabsf(velX);
                y = p->mtx.pos.y + velY;
                velZ = p->vel.z;
                z = p->mtx.pos.z + velZ;
                absZ = __builtin_fabsf(velZ);
                if (p->state == 1 && absX <= 1e-4f && absZ <= 1e-4f && searches++ < 15) {
                    float distance = 1e30f;

                    surface.type = 0;
                    if (!Normalize(&dir, &p->vel)) {
                        p->state = 0;
                    } else if (!(unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &surface, &p->mtx.pos, p->mtx.pos.y - D_L18_002763C4, 0x29, 0)) {
                        p->state = 0;
                    } else {
                        RandomDirection(&random);
                        Cross(&p->restAxis, &random, &surface.normal);
                        if (Normalize(&p->restAxis, &p->restAxis)) {
                            AddScaledDirect(&hit, &p->mtx.pos, &dir, distance);
                            AddScaledDirect(&hit, &hit, &surface.normal, 0.02f);
                            p->ground = hit.y;
                            p->state = 2;
                            p->vel.x = 0.0f;
                            p->vel.z = 0.0f;
                        } else {
                            p->state = 0;
                        }
                    }
                }
                if (p->state == 2 && y <= p->ground) {
                    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3((VEC3 *)mtx.m[0], (VEC3 *)mtx.m[2], &p->restAxis);
                    Copy((VEC3 *)mtx.m[1], &p->restAxis);
                    Copy(&p->mtx.up, (const VEC3 *)mtx.m[1]);
                    Copy(&p->mtx.left, (const VEC3 *)mtx.m[2]);
                    p->state = 3;
                } else if (p->state != 3) {
                    Turn(p);
                    MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff(&p->mtx, &p->mtx, 0, p->axis.x, p->axis.y, p->axis.z, p->sine, p->cosine);
                    p->vel.y = velY;
                    p->mtx.pos.x = x;
                    p->mtx.pos.y = y;
                    p->mtx.pos.z = z;
                    Set(&p->vel, p->vel.x * config->drag, p->vel.y * config->drag, p->vel.z * config->drag);
                }
            }
            {
                unsigned int uv0, uv1, uv2, uv3, color;
                float u0 = p->u0, v0 = p->v0, v1 = p->v1, u1 = p->u1;

                uv0 = PackUV(u0, v0);
                uv1 = PackUV(u0, v1);
                uv2 = PackUV(u1, v0);
                uv3 = PackUV(u1, v1);
                color = (p->color & 0xFFFFFF) | ((unsigned int)(int)(Min(1.0f, p->fadeRate * life) * 255.0f) << 24);
                WriteCard(next, &p->mtx.pos, &p->mtx.left, &p->mtx.up, p->halfWidth, p->halfHeight, uv0, uv1, uv2, uv3, color);
            }
            next += 6;
            p++;
        } while (p != end);
        node->count = end - ((FallParticle *)node->data + node->first);
    }
    return next - vertices;
}
