/* TeleporterRing_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1576 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the rings of the teleporters along their axis and draws each one as a rotated card.
 * Inside the radius of the teleporter a ring opens or closes along a sphere; rings that are
 * done are replaced by the last one. Returns the number of vertices written.
 * Adapted from rac-sac-decomp src/levels/30_boss/AcidSplat_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext.c.
 */

typedef struct { float x, y, z; } VEC3;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

struct PAR_UpdateAndTesselateContext;

typedef struct RingVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} RingVertex;

typedef struct Moby {
    float axes[3][4];                       /* 0x00 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;                     /* 0x64 */
} Moby;

/* What all the rings of one teleporter share. */
typedef struct TeleporterFrame {
    VEC3 normal;                            /* 0x00 */
    VEC3 field_0C;                          /* 0x0C */
    VEC3 tangent;                           /* 0x18 */
    const Moby *moby;                       /* 0x24 */
} TeleporterFrame;

typedef struct TeleporterRingConfig {
    unsigned int color;                     /* 0x00 */
    int field_04;                           /* 0x04 */
    float minSize;                          /* 0x08 */
    float speed;                            /* 0x0C, per second */
    float radius;                           /* 0x10 */
} TeleporterRingConfig;

typedef struct TeleporterRing {
    VEC3 pos;                               /* 0x00 */
    float size;                             /* 0x0C */
    float cosine;                           /* 0x10 */
    float sine;                             /* 0x14 */
    const TeleporterFrame *frame;           /* 0x18 */
    const TeleporterRingConfig *config;     /* 0x1C */
    float phase;                            /* 0x20 */
    float phaseStep;                        /* 0x24 */
    unsigned char closing;                  /* 0x28 */
} TeleporterRing;

extern float g_cam_worldMat[4][4];
extern float fabsf(float x);
extern float sqrtf(float x);
extern unsigned int fptoui(float x);

static __inline__ int IsNearZero(float x)
{
    return fabsf(x) <= 0.00001f;
}

static __inline__ float SafeDivide(float a, float b)
{
    unsigned char zero = IsNearZero(b);

    return zero ? 0.0f : a / b;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void PutVertex(RingVertex *v, unsigned int st, unsigned int rgba, float x, float y, float z)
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

int TeleporterRing_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *vertices,
    int maxVertices, const PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context)
{
    RingVertex *v = (RingVertex *)vertices;
    RingVertex *end = v + maxVertices;
    PAR_Group *block;
    PAR_Group *next;
    TeleporterRing *p;
    TeleporterRing *last;

    for (block = group->next, next = block->next; block != group; block = next, next = block->next) {
        p = (TeleporterRing *)block->data + block->first;
        last = p + block->count;
        do {
            const TeleporterFrame *frame = p->frame;
            const TeleporterRingConfig *config = p->config;
            VEC3 step;
            VEC3 offset;
            unsigned int color;
            float height;
            float size;
            unsigned char flat;

            if (frame->moby->flags & 6) {
                *p = *--last;
                continue;
            }
            Scale(&step, &frame->normal, config->speed * (1.0f / 25.0f));
            Add(&p->pos, &p->pos, &step);
            Subtract(&offset, &p->pos, &frame->moby->pos);
            color = config->color;
            height = fabsf(p->pos.y - g_cam_worldMat[3][1]);
            /* Fade the ring near the height of the camera. */
            if (height <= 0.1f) {
                color = (color & 0xFFFFFF) | (fptoui(SafeDivide(0.1f, height) * 255.0f) << 24);
            }
            size = p->size;
            if (LengthSquared(&offset) <= config->radius * config->radius) {
                if (p->closing) {
                    p->phase -= p->phaseStep;
                    if (p->phase < 0.0f) {
                        p->phase = 0.0f;
                        p->closing = 0;
                        p++;
                        continue;
                    }
                } else {
                    p->phase += p->phaseStep;
                    if (1.0f < p->phase) {
                        *p = *--last;
                        continue;
                    }
                }
                flat = IsNearZero(config->radius);
                if (!flat) {
                    float across = p->phase * config->radius;

                    size = config->radius * config->radius - across * across;
                    size = sqrtf(size);
                    if (size < config->minSize) {
                        size = config->minSize;
                    }
                }
            } else if (!p->closing) {
                *p = *--last;
                continue;
            }
            p->size = size;
            if (end - v >= 6) {
                float nx = frame->normal.x;
                float ny = frame->normal.y;
                float nz = frame->normal.z;
                const VEC3 *tangent = &frame->tangent;
                float tx = tangent->x;
                float ty = tangent->y;
                float tz = tangent->z;
                float sideX = ty * nz - tz * ny;
                float sideY = tz * nx - tx * nz;
                float sideZ = tx * ny - ty * nx;
                float upX = ny * sideZ - nz * sideY;
                float upY = nz * sideX - nx * sideZ;
                float upZ = nx * sideY - ny * sideX;
                float b = size * (p->cosine + p->sine);
                float a = size * (p->cosine - p->sine);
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

                PUT_CARD(v, color, 0, 1, 2, 3);
                v += 6;
            }
            p++;
        } while (p != last);
        block->count = last - ((TeleporterRing *)block->data + block->first);
    }
    return v - (RingVertex *)vertices;
}
