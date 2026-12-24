/* GCSPAR_StreckSetDragMotion__FRC4VEC3 -- 1628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the drift of the streaks, then the routine that moves the streaks of a giant battle for one
 * frame. It turns each streak, pulls it toward the camera and draws it as a rotated card; the dead
 * ones are removed from their block. Returns the number of vertices written.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the centre and the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    VEC3 center;                            /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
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

/* A vertex that is already in screen space. */
typedef struct ScreenVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} ScreenVertex;

typedef struct StreakConfig {
    char pad_00[0x14];
    float size;                             /* 0x14 */
    char pad_18[0xC];
    float pull;                             /* 0x24 */
    char pad_28[8];
    float growth;                           /* 0x30 */
    unsigned int color;                     /* 0x34 */
    float alpha;                            /* 0x38 */
} StreakConfig;

typedef struct Streak {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const StreakConfig *config;             /* 0x10 */
    float lifeStep;                         /* 0x14 */
    float cosine;                           /* 0x18 */
    float sine;                             /* 0x1C */
    float stepCosine;                       /* 0x20 */
    float stepSine;                         /* 0x24 */
} Streak;

extern VEC3 D_L11_00285FB0;
extern float fabsf(float x);
extern float sqrtf(float x);

static __inline__ void PutVertex(ScreenVertex *v, unsigned int st, unsigned int rgba, int x, int y, int z)
{
    v->st = st;
    v->rgba = rgba;
    v->x = x;
    v->y = y;
    v->z = z;
}

#define PUT_VERTEX(v, st, rgba, x, y, z) \
    do { \
        PutVertex(v, st, rgba, x, y, z); \
    } while (0)

/* Two triangles as a strip, with the first and last corner doubled to join it to its neighbours. */
#define PUT_CARD(v, rgba, a, b, c, d) \
    do { \
        PUT_VERTEX(&(v)[0], 0, rgba, x##a, y##a, depth); \
        PUT_VERTEX(&(v)[1], 0, rgba, x##a, y##a, depth); \
        PUT_VERTEX(&(v)[2], height, rgba, x##b, y##b, depth); \
        PUT_VERTEX(&(v)[3], width, rgba, x##c, y##c, depth); \
        PUT_VERTEX(&(v)[4], corner, rgba, x##d, y##d, depth); \
        PUT_VERTEX(&(v)[5], corner, rgba, x##d, y##d, depth); \
    } while (0)

void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *motion)
{
    D_L11_00285FB0 = *motion;
}

int func_L11_156FA8(void *data, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    ScreenVertex *vertices = (ScreenVertex *)data;
    ScreenVertex *v = vertices;
    ScreenVertex *end = vertices + maxVertices;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int corner = width | height;
    const DRAW_RenderContext *render = context->render;
    float eyeX = render->eye.x;
    float eyeY = render->eye.y;
    float eyeZ = render->eye.z;
    float centerX = render->center.x;
    float centerY = render->center.y;
    float centerZ = render->center.z;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->m[0][0];
    float m01 = render->m[0][1];
    float m02 = render->m[0][2];
    float m03 = render->m[0][3];
    float m10 = render->m[1][0];
    float m11 = render->m[1][1];
    float m12 = render->m[1][2];
    float m13 = render->m[1][3];
    float m20 = render->m[2][0];
    float m21 = render->m[2][1];
    float m22 = render->m[2][2];
    float m23 = render->m[2][3];
    float m30 = render->m[3][0];
    float m31 = render->m[3][1];
    float m32 = render->m[3][2];
    float m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        Streak *p;
        Streak *last;

        /* Each streak needs room for six vertices. */
        if (end - v < block->count * 6) {
            block->count = (end - v) / 6;
            if (block->count == 0) continue;
        }
        p = (Streak *)block->data + block->first;
        last = p + block->count;
        do {
            const StreakConfig *config = p->config;
            float life = p->life - p->lifeStep;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                float x = p->pos.x;
                float y = p->pos.y;
                float z = p->pos.z;
                float toEyeX = eyeX - x;
                float toEyeY = eyeY - y;
                float toEyeZ = eyeZ - z;
                float distSq = toEyeX * toEyeX + toEyeY * toEyeY + toEyeZ * toEyeZ;
                float cosine, sine, oldCosine, oldSine, stepCosine, stepSine, size;
                float sx, sy, sz, w, inv, screenX, screenY, screenZ, extent, extentX, extentY;
                float cosX, sinX, cosY, sinY, edgeX, edgeY, midX, midY;
                int x0, y0, x1, y1, x2, y2, x3, y3, depth;

                p->life = life;
                if (distSq > 9.5367431640625e-07f) {
                    float length = sqrtf(distSq);
                    float inverse = 1.0f / length;
                    float scale = config->pull * inverse;

                    x += toEyeX * scale;
                    y += toEyeY * scale;
                    z += toEyeZ * scale;
                }
                oldCosine = p->cosine;
                oldSine = p->sine;
                stepSine = p->stepSine;
                stepCosine = p->stepCosine;
                cosine = stepCosine * oldCosine - stepSine * oldSine;
                sine = stepCosine * oldSine + stepSine * oldCosine;
                size = config->size + config->growth * life;
                p->cosine = cosine;
                p->sine = sine;
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    sx = x * m00 + y * m10 + z * m20 + m30;
                    sy = x * m01 + y * m11 + z * m21 + m31;
                    sz = x * m02 + y * m12 + z * m22 + m32;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    screenX = sx * inv;
                    screenY = sy * inv;
                    screenZ = sz * inv;
                    extent = size * inv;
                    extentX = scaleX * extent;
                    extentY = scaleY * extent;
                    cosX = cosine * extentX;
                    sinX = sine * extentX;
                    sinY = sine * extentY;
                    cosY = cosine * extentY;
                    edgeX = fabsf(screenX) - fabsf(cosX) - fabsf(sinX);
                    edgeY = fabsf(screenY) - fabsf(sinY) - fabsf(cosY);
                    midX = centerX + screenX;
                    midY = centerY + screenY;
                    x0 = (int)(midX - cosX - sinX);
                    y0 = (int)(midY - sinY + cosY);
                    x1 = (int)(midX - cosX + sinX);
                    y1 = (int)(midY - sinY - cosY);
                    x2 = (int)(midX + cosX - sinX);
                    y2 = (int)(midY + sinY + cosY);
                    x3 = (int)(midX + cosX + sinX);
                    y3 = (int)(midY + sinY - cosY);
                    depth = (int)(centerZ + screenZ);
                    if (limitX < edgeX || limitY < edgeY) goto next;
                } while (0);
                {
                    unsigned int color = config->color | ((int)(config->alpha * life) << 24);

                    PUT_CARD(v, color, 0, 1, 2, 3);
                    v += 6;
                }
            next:
                p++;
            }
        } while (p != last);
        block->count = last - ((Streak *)block->data + block->first);
    }
    return v - vertices;
}
