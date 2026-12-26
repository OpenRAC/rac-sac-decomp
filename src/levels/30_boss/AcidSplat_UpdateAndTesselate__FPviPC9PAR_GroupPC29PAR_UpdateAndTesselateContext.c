/* AcidSplat_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates and draws the acid splats: a splat grows, then fades over the end of its life,
 * throws up a spark now and then, and is drawn as a rotated card in its own plane while
 * the vertex buffer has room. Splats that are done are replaced by the last one. Returns
 * the number of vertices written. The first and the last corner of each card are stored
 * twice, to join its strip to the neighbours.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SplatVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} SplatVertex;

typedef struct AcidSplat {
    VEC3 pos;                               /* 0x00 */
    VEC3 axis;                              /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    unsigned int color;                     /* 0x24 */
    float size;                             /* 0x28 */
    float sinA;                             /* 0x2C */
    float cosA;                             /* 0x30 */
    float growth;                           /* 0x34 */
    float fade;                             /* 0x38 */
    unsigned int life;                      /* 0x3C */
    unsigned int fadeTime;                  /* 0x40 */
    unsigned int growthEnd;                 /* 0x44 */
    float sparkTimer;                       /* 0x48 */
    unsigned int sparkColor;                /* 0x4C */
} AcidSplat;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

struct PAR_UpdateAndTesselateContext;

extern int rand(void);
/* The two colors of the sparks. */
extern unsigned int D_L30_0029A208[2];
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(
    unsigned int delay, const VEC3 *position, const VEC3 *velocity, float size, float sizeRate, float life,
    float fadeTime, float drag, float gravity, unsigned int color, float alpha, int blendMode,
    unsigned int texture, float spin, int flag1, int flag2, int arg16);

static __inline__ float Random(float size)
{
    return size * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ float RandomFloat(float low, float high)
{
    return low + Random(high - low);
}

/* A random offset within a size, half of it on each side. */
static __inline__ float Jitter(const AcidSplat *p)
{
    float size = p->size;

    return size * ((float)rand() * (1.0f / 2147483648.0f)) - p->size * 0.5f;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void SpawnSpark(const VEC3 *pos, const VEC3 *velocity, float size, float life, unsigned int color)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(1, pos, velocity, size, -0.0015f, life, 15.0f,
        0.02f, 0.0f, color, 1.0f, 1, 0x7D, 0.0f, 1, 0, 0);
}

static __inline__ void PutVertex(SplatVertex *v, unsigned int st, unsigned int rgba, float x, float y, float z)
{
    v->st = st;
    v->rgba = rgba;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
}

#define PUT_VERTEX(v, s, color, px, py, pz) \
    do { \
        PutVertex(v, s, color, px, py, pz); \
    } while (0)

/* Two triangles as a strip, with the first and last corner doubled to join it to its neighbours. */
#define PUT_CARD(v, color, a, b, c, d) \
    do { \
        PUT_VERTEX(&(v)[0], 0, color, x##a, y##a, z##a); \
        PUT_VERTEX(&(v)[1], 0, color, x##a, y##a, z##a); \
        PUT_VERTEX(&(v)[2], 0x80000000, color, x##b, y##b, z##b); \
        PUT_VERTEX(&(v)[3], 0x8000, color, x##c, y##c, z##c); \
        PUT_VERTEX(&(v)[4], 0x80008000, color, x##d, y##d, z##d); \
        PUT_VERTEX(&(v)[5], 0x80008000, color, x##d, y##d, z##d); \
    } while (0)

int AcidSplat_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *vertices,
    int maxVertices, const PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context)
{
    SplatVertex *v = (SplatVertex *)vertices;
    SplatVertex *end = v + maxVertices;
    PAR_Group *block;
    PAR_Group *next;
    AcidSplat *p;
    AcidSplat *last;

    for (block = group->next, next = block->next; block != group; block = next, next = block->next) {
        p = (AcidSplat *)block->data + block->first;
        last = p + block->count;
        do {
            if (--p->life == 0) {
                *p = *--last;
                continue;
            }
            if (p->life >= p->growthEnd) {
                p->size += p->growth;
            } else if (p->life < p->fadeTime) {
                int alpha = (int)((float)p->life * p->fade);

                p->color = (p->color & 0xFFFFFF) | (alpha << 24);
            }
            p->sparkTimer -= 1.0f;
            if (p->sparkTimer <= 0.0f) {
                VEC3 velocity;
                VEC3 pos;

                if (p->life < p->fadeTime) {
                    p->sparkTimer = 16000.0f;
                } else {
                    p->sparkTimer = RandomFloat(15.0f, 30.0f);
                }
                Scale(&velocity, &p->axis, RandomFloat(0.005f, 0.04f));
                pos.x = p->pos.x + Jitter(p);
                pos.y = p->pos.y;
                pos.z = p->pos.z + Jitter(p);
                SpawnSpark(&pos, &velocity, p->size * 0.7f, RandomFloat(16.0f, 50.0f), D_L30_0029A208[p->sparkColor]);
            }
            if (end - v >= 6) {
                float nx = p->axis.x;
                float ny = p->axis.y;
                float nz = p->axis.z;
                float tx = p->normal.x;
                float ty = p->normal.y;
                float tz = p->normal.z;
                float sideX = ty * nz - tz * ny;
                float sideY = tz * nx - tx * nz;
                float sideZ = tx * ny - ty * nx;
                float upX = ny * sideZ - nz * sideY;
                float upY = nz * sideX - nx * sideZ;
                float upZ = nx * sideY - ny * sideX;
                float b = p->size * (p->sinA + p->cosA);
                float a = p->size * (p->sinA - p->cosA);
                float x = p->pos.x;
                float y = p->pos.y;
                float z = p->pos.z;
                float sideBX = b * sideX;
                float sideBY = b * sideY;
                float sideBZ = b * sideZ;
                float sideAX = a * sideX;
                float sideAY = a * sideY;
                float sideAZ = a * sideZ;
                float upBX = b * upX;
                float upBY = b * upY;
                float upBZ = b * upZ;
                float upAX = a * upX;
                float upAY = a * upY;
                float upAZ = a * upZ;
                float x0 = x - sideBX - upAX;
                float y0 = y - sideBY - upAY;
                float z0 = z - sideBZ - upAZ;
                float x1 = x + sideAX - upBX;
                float y1 = y + sideAY - upBY;
                float z1 = z + sideAZ - upBZ;
                float x2 = x - sideAX + upBX;
                float y2 = y - sideAY + upBY;
                float z2 = z - sideAZ + upBZ;
                float x3 = x + sideBX + upAX;
                float y3 = y + sideBY + upAY;
                float z3 = z + sideBZ + upAZ;

                unsigned int color = p->color;

                PUT_CARD(v, color, 0, 1, 2, 3);
                v += 6;
            }
            p++;
        } while (p != last);
        block->count = last - ((AcidSplat *)block->data + block->first);
    }
    return v - (SplatVertex *)vertices;
}
