/* EmitParticles__FiPC27XPAR_ShimmerParticleEmitteriff -- 2008 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits shimmer particles at a point, each with a random value from the ranges of
 * the emitter. The second function ages and turns the particles of a group and
 * writes a fan of six vertices for each one on the screen, which shows the picture
 * behind it with its centre displaced.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct XPAR_ShimmerParticleEmitter {
    VEC3 center;                            /* 0x00 */
    float life0, life1;                     /* 0x0C */
    float spread;                           /* 0x14 */
    VEC3 vel0;                              /* 0x18 */
    VEC3 vel1;                              /* 0x24 */
} XPAR_ShimmerParticleEmitter;

typedef struct ShimmerSpark {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 vel;                               /* 0x10 */
    float spreadX;                          /* 0x1C */
    float spreadY;                          /* 0x20 */
} ShimmerSpark;

typedef struct ShimmerParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float gravity;                          /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float size;                             /* 0x28 */
    float axisX;                            /* 0x2C */
    float axisY;                            /* 0x30 */
    float spinCos;                          /* 0x34 */
    float spinSin;                          /* 0x38 */
} ShimmerParticle;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

/* The view of the frame: the projection matrix, then the screen. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    VEC3 center;                            /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
    unsigned short width;                   /* 0x04, of the picture behind */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

typedef struct ShimmerVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} ShimmerVertex;

extern int rand(void);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

/* The smaller of two values, without a branch. */
static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static __inline__ int MaxInt(int a, int b)
{
    return b < a ? a : b;
}

static __inline__ int MinInt(int a, int b)
{
    return a < b ? a : b;
}

void EmitParticles__FiPC27XPAR_ShimmerParticleEmitteriff(int system, const XPAR_ShimmerParticleEmitter *e,
    int wanted, float age, float step)
{
    while (wanted > 0) {
        int count;
        ShimmerSpark *sparks = (ShimmerSpark *)PAR_Emit__FPiii(&count, system, wanted);
        ShimmerSpark *p;
        ShimmerSpark *end;

        if (count == 0) {
            break;
        }
        end = sparks + count;
        for (p = sparks; p != end; p++) {
            p->vel.x = RandomRange(e->vel0.x, e->vel1.x);
            p->vel.y = RandomRange(e->vel0.y, e->vel1.y);
            p->vel.z = RandomRange(e->vel0.z, e->vel1.z);
            p->pos.x = e->center.x;
            p->pos.y = e->center.y;
            p->pos.z = e->center.z;
            p->life = RandomRange(e->life0, e->life1);
            p->spreadX = RandomRange(-e->spread, e->spread);
            p->spreadY = RandomRange(-e->spread, e->spread);
        }
        wanted -= count;
    }
}

#define PUT_VERTEX(v, coord, color, px, py, pz) \
    do { \
        ShimmerVertex *vertex = (v); \
        vertex->st = coord; \
        vertex->rgba = color; \
        vertex->x = px; \
        vertex->y = py; \
        vertex->z = pz; \
    } while (0)

int func_L03_16FB78(void *vertices, int maxVertices, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    int maxX = context->width - 1;
    int maxY = context->height - 1;
    ShimmerVertex *v = (ShimmerVertex *)vertices;
    ShimmerVertex *end = v + maxVertices;
    const DRAW_RenderContext *render = context->render;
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
        int room = end - v;
        ShimmerParticle *first;
        ShimmerParticle *last;
        ShimmerParticle *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        first = (ShimmerParticle *)block->data + block->first;
        last = first + block->count;
        p = first;
        do {
            float time = p->time + 1.0f / 25.0f;
            float t = 1.0f - time * p->rate;

            if (t < 0.0f) {
                if (p == first) {
                    first++;
                } else {
                    *p = *--last;
                    continue;
                }
            } else {
                float speedY = p->vel.y + p->gravity;
                float axisX = p->axisX;
                float axisY = p->axisY;
                float spinSin = p->spinSin;
                float spinCos = p->spinCos;
                float x = p->pos.x + p->vel.x;
                float y = p->pos.y + speedY;
                float z = p->pos.z + p->vel.z;
                float size = p->size * t;
                int left, top, right, bottom, depth;

                p->time = time;
                p->vel.y = speedY;
                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                p->axisX = spinCos * axisX - spinSin * axisY;
                p->axisY = spinCos * axisY + spinSin * axisX;
                /* Skip the particle when it is behind the camera or off the screen. */
                do {
                    float sx = x * m00 + y * m10 + z * m20 + m30;
                    float sy = x * m01 + y * m11 + z * m21 + m31;
                    float sz = x * m02 + y * m12 + z * m22 + m32;
                    float w = x * m03 + y * m13 + z * m23 + m33;
                    float inv, dx, dy, dz, halfW, halfH, edgeX, edgeY;

                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    dx = sx * inv;
                    dy = sy * inv;
                    dz = sz * inv;
                    halfW = MinFloat(scaleX * (size * inv), 20.0f);
                    halfH = MinFloat(scaleY * (size * inv), 20.0f);
                    left = centerX + dx - halfW;
                    top = centerY + dy - halfH;
                    right = centerX + dx + halfW;
                    bottom = centerY + dy + halfH;
                    depth = centerZ + dz;
                    edgeX = fabsf(dx) - halfW;
                    edgeY = fabsf(dy) - halfH;
                    if (limitX < edgeX || limitY < edgeY) goto next;
                } while (0);
                {
                    int middleX, middleY, shiftX, shiftY;
                    unsigned int center, topLeft, bottomLeft, bottomRight, topRight;
                    float strength = 1.0f - t * t;

                    left = MaxInt(left, 0);
                    top = MaxInt(top, 0);
                    right = MinInt(right, maxX);
                    bottom = MinInt(bottom, maxY);
                    middleX = (left + right) >> 1;
                    middleY = (top + bottom) >> 1;
                    shiftX = (middleX - left) * axisX * strength;
                    shiftY = (middleY - top) * axisY * strength;
                    center = (middleX + shiftX) | ((middleY + shiftY) << 16);
                    topLeft = left | (top << 16);
                    bottomLeft = left | (bottom << 16);
                    bottomRight = right | (bottom << 16);
                    topRight = right | (top << 16);
                    PUT_VERTEX(&v[0], center, p->color, middleX, middleY, depth);
                    PUT_VERTEX(&v[1], topLeft, 0xFFFFFFFF, left, top, depth);
                    PUT_VERTEX(&v[2], bottomLeft, 0xFFFFFFFF, left, bottom, depth);
                    PUT_VERTEX(&v[3], bottomRight, 0xFFFFFFFF, right, bottom, depth);
                    PUT_VERTEX(&v[4], topRight, 0xFFFFFFFF, right, top, depth);
                    PUT_VERTEX(&v[5], topLeft, 0xFFFFFFFF, left, top, depth);
                    v += 6;
                }
            }
        next:
            p++;
        } while (p != last);
        block->count = last - first;
        block->first = first - (ShimmerParticle *)block->data;
    }
    return v - (ShimmerVertex *)vertices;
}
