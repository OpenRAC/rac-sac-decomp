/* Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfofffUib -- 1628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves a footprint decal on a surface, turned like the given matrix. The second
 * function ages the footprints of the system, fades them out and writes two
 * triangles for each one.
 * The retail code moves the decal forward by a distance of zero and ages it by
 * one frame twice; both are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CollSurfaceInfo {
    VEC3 normal;                        /* 0x00 */
} CollSurfaceInfo;

typedef struct Footprint {
    VEC3 pos;                           /* 0x00 */
    VEC3 right;                         /* 0x0C */
    VEC3 forward;                       /* 0x18 */
    float size;                         /* 0x24 */
    float age;                          /* 0x28 */
    float life;                         /* 0x2C */
    float fadeRate;                     /* 0x30 */
    unsigned int color;                 /* 0x34 */
} Footprint;

typedef struct FootprintVertex {
    unsigned int uv;                    /* 0x00 */
    unsigned int color;                 /* 0x04 */
    float x, y, z;                      /* 0x08 */
} FootprintVertex;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Block {
    struct PAR_Block *prev;             /* 0x00 */
    struct PAR_Block *next;             /* 0x04 */
    void *data;                         /* 0x08 */
    unsigned short first;               /* 0x0C */
    unsigned short count;               /* 0x0E */
} PAR_Block;

typedef PAR_Block PAR_Group;

extern Footprint *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-7f)) {
        float inv = 1.0f / sqrtf(lengthSq);

        Scale(v, inv);
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

#define PUT_VERTEX(ptr, coords, tint, px, py, pz) \
    do { \
        (ptr)->uv = (coords); \
        (ptr)->color = (tint); \
        (ptr)->x = (px); \
        (ptr)->y = (py); \
        (ptr)->z = (pz); \
    } while (0)

/* A quad as a strip: its first and its last corner are written twice, which joins it to its neighbours. */
#define PUT_QUAD(v, tint, ax, ay, az, bx, by, bz, cx, cy, cz, dx, dy, dz) \
    do { \
        FootprintVertex *join = &(v)[5]; \
        PUT_VERTEX(&(v)[0], 0, tint, ax, ay, az); \
        PUT_VERTEX(&(v)[1], 0, tint, ax, ay, az); \
        PUT_VERTEX(&(v)[2], 0x80000000, tint, bx, by, bz); \
        PUT_VERTEX(&(v)[3], 0x8000, tint, cx, cy, cz); \
        PUT_VERTEX(&(v)[4], 0x80008000, tint, dx, dy, dz); \
        PUT_VERTEX(join, 0x80008000, tint, dx, dy, dz); \
    } while (0)

void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfofffUib(int system, MATRIX4 *matrix,
    const CollSurfaceInfo *surface, float size, float life, float fadeRate, unsigned int color, int flat);
int func_L03_1497E8(FootprintVertex *out, int maxVerts, PAR_Group *group);

void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfofffUib(int system, MATRIX4 *matrix,
    const CollSurfaceInfo *surface, float size, float life, float fadeRate, unsigned int color, int flat)
{
    int count;
    Footprint *first = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        Footprint *p = first;
        Footprint *end = p + count;

        for (; p != end; p++) {
            Copy(&p->pos, &matrix->row[3]);
            if (flat) {
                Copy(&p->forward, &matrix->row[1]);
                Normalize(&p->forward);
                Negate(&p->forward, &p->forward);
                Cross(&p->right, &surface->normal, &p->forward);
            } else {
                Copy(&p->forward, &matrix->row[0]);
                Negate(&p->forward, &p->forward);
                Cross(&p->right, &surface->normal, &p->forward);
            }
            AddScaled(&p->pos, (const VEC3 *)&matrix->row[2], 0.0f);
            AddScaled(&p->pos, &p->forward, 0.1f);
            p->size = size;
            p->age = 0.0f;
            p->color = color;
            p->life = life;
            p->fadeRate = fadeRate;
        }
    }
}

/* Returns the number of vertices written. */
int func_L03_1497E8(FootprintVertex *out, int maxVerts, PAR_Group *group)
{
    PAR_Block *block;
    FootprintVertex *v = out;
    FootprintVertex *end = out + maxVerts;

    for (block = group->next; block != group; block = block->next) {
        Footprint *p;
        Footprint *last;
        int room = end - v;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (Footprint *)block->data + block->first;
        last = p + block->count;
        do {
            p->age = p->age + 1.0f + 1.0f;
            if (p->life <= p->age) {
                int alpha = (p->color >> 24) - (int)p->fadeRate;

                p->color = (p->color & 0xFFFFFF) | (alpha << 24);
                if (alpha <= 0) {
                    *p = *--last;
                    continue;
                }
            }
            {
                const VEC3 *right = &p->right;
                const VEC3 *forward = &p->forward;
                float size = p->size;
                float rightX = right->x * size;
                float rightY = right->y * size;
                float rightZ = right->z * size;
                float forwardX = forward->x * size;
                float forwardY = forward->y * size;
                float forwardZ = forward->z * size;
                float x0 = p->pos.x - rightX;
                float y0 = p->pos.y - rightY;
                float z0 = p->pos.z - rightZ;
                float x1 = p->pos.x + rightX;
                float y1 = p->pos.y + rightY;
                float z1 = p->pos.z + rightZ;
                float x3 = x1 + forwardX;
                float y3 = y1 + forwardY;
                float z3 = z1 + forwardZ;
                float x2 = x0 + forwardX;
                float y2 = y0 + forwardY;
                float z2 = z0 + forwardZ;
                unsigned int color = p->color;

                x1 -= forwardX;
                y1 -= forwardY;
                z1 -= forwardZ;
                x0 -= forwardX;
                y0 -= forwardY;
                z0 -= forwardZ;
                PUT_QUAD(v, color, x0, y0, z0, x2, y2, z2, x1, y1, z1, x3, y3, z3);
                v += 6;
                p++;
            }
        } while (p != last);
        block->count = last - ((Footprint *)block->data + block->first);
    }
    return v - out;
}
