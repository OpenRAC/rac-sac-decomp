/* func_L23_0EEBF0 -- 3668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The first function tells whether a moby may be targeted by another one. The
 * two others age the flat particles of a group, drop the finished ones, and
 * write one textured card of six vertices for each particle left; they differ
 * in the texture coordinates, fixed in one and kept per particle in the other.
 * As in the retail code, the first function reads the owner through the state
 * even when the type flag is clear and the state is still 0, and it tests the
 * owner against 0 before comparing it. The texture coordinates of a particle
 * are packed before its life is tested, so those of a finished one are unused.
 * A particle whose moby is gone still takes its six vertices, left unwritten.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float field_3C;                 /* 0x3C */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyForm;

typedef struct MobyType {
    char pad_00[0x10];
    MobyForm *form;                 /* 0x10 */
} MobyType;

struct Moby;

typedef struct TargetState {
    struct Moby *owner;             /* 0x00 */
} TargetState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    TargetState *state;             /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

/* One span of the life of a particle: start values and slopes. */
typedef struct CardKey {
    float start;                    /* 0x00 */
    unsigned int color;             /* 0x04 */
    float size;                     /* 0x08 */
    float end;                      /* 0x0C */
    float sizeRate;                 /* 0x10 */
    float redRate;                  /* 0x14 */
    float greenRate;                /* 0x18 */
    float blueRate;                 /* 0x1C */
    float alphaRate;                /* 0x20 */
} CardKey;

typedef struct CardConfig {
    char pad_00[0x10];
    CardKey *keys;                  /* 0x10 */
} CardConfig;

typedef struct Card {
    float life;                     /* 0x00 */
    float rate;                     /* 0x04 */
    CardConfig *config;             /* 0x08 */
    int key;                        /* 0x0C */
    VEC3 frame[3];                  /* 0x10: position, right, up */
    Moby *moby;                     /* 0x34 */
} Card;

typedef struct CardUV {
    float life;                     /* 0x00 */
    float rate;                     /* 0x04 */
    CardConfig *config;             /* 0x08 */
    int key;                        /* 0x0C */
    VEC3 frame[3];                  /* 0x10: position, right, up */
    Moby *moby;                     /* 0x34 */
    float u0;                       /* 0x38 */
    float v0;                       /* 0x3C */
    float u1;                       /* 0x40 */
    float v1;                       /* 0x44 */
} CardUV;

typedef struct Vertex {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} Vertex;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;          /* 0x00 */
    struct ParBlock *next;          /* 0x04 */
    void *data;                     /* 0x08 */
    unsigned short start;           /* 0x0C */
    unsigned short count;           /* 0x0E */
} ParBlock;

extern void VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *m, const VEC3 *in, int count);

static __inline__ int IsDisabled(const Moby *moby)
{
    return (moby->flags & 1) == 0;
}

static __inline__ int IsGone(const Moby *moby)
{
    return (moby->flags & 0x2E) || IsDisabled(moby);
}

static __inline__ float Channel(unsigned int color, int shift)
{
    return (color >> shift) & 0xFF;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

#define PACK_UV(u, v) ((unsigned int)(u) | ((unsigned int)(v) << 16))

/* Stores the life left of a card, moves it to the key of its present age and
 * works out its size and colour. */
#define EVALUATE_KEY(p, left, size, color) { \
    int index = (p)->key; \
    CardKey *key; \
    float t; \
    float r, g, b, a; \
    unsigned int base; \
    (p)->life = left; \
    key = &(p)->config->keys[index]; \
    t = 1.0f - left; \
    if (key->end < t) { \
        key++; \
        (p)->key = index + 1; \
    } \
    t -= key->start; \
    base = key->color; \
    size = key->size + key->sizeRate * t; \
    r = Channel(base, 0) + key->redRate * t; \
    g = Channel(base, 8) + key->greenRate * t; \
    b = Channel(base, 16) + key->blueRate * t; \
    a = Channel(base, 24) + key->alphaRate * t; \
    color = ((int)a << 24) | ((int)b << 16) | ((int)g << 8) | (int)r; \
}

#define PUT_VERTEX(v, coords, rgba, px, py, pz) do { \
    Vertex *vertex = v; \
    vertex->uv = coords; \
    vertex->color = rgba; \
    vertex->pos.x = px; \
    vertex->pos.y = py; \
    vertex->pos.z = pz; \
} while (0)

/* Writes the two triangles of a card, first and last corner doubled. */
#define PUT_CORNERS(out, color, uv00, uv01, uv10, uv11) do { \
    PUT_VERTEX(&(out)[0], uv00, color, x0, y0, z0); \
    PUT_VERTEX(&(out)[1], uv00, color, x0, y0, z0); \
    PUT_VERTEX(&(out)[2], uv01, color, x1, y1, z1); \
    PUT_VERTEX(&(out)[3], uv10, color, x2, y2, z2); \
    PUT_VERTEX(&(out)[4], uv11, color, x3, y3, z3); \
    PUT_VERTEX(&(out)[5], uv11, color, x3, y3, z3); \
} while (0)

static __inline__ void PutCard(Vertex *out, const VEC3 *pos, const VEC3 *right, const VEC3 *up, float size,
    unsigned int color, unsigned int uv00, unsigned int uv01, unsigned int uv10, unsigned int uv11)
{
    float rx = right->x * size;
    float ry = right->y * size;
    float rz = right->z * size;
    float ux = up->x * size;
    float uy = up->y * size;
    float uz = up->z * size;
    float ax = pos->x - rx;
    float ay = pos->y - ry;
    float az = pos->z - rz;
    float bx = pos->x + rx;
    float by = pos->y + ry;
    float bz = pos->z + rz;
    float x0 = ax - ux;
    float y0 = ay - uy;
    float z0 = az - uz;
    float x1 = ax + ux;
    float y1 = ay + uy;
    float z1 = az + uz;
    float x2 = bx - ux;
    float y2 = by - uy;
    float z2 = bz - uz;
    float x3 = bx + ux;
    float y3 = by + uy;
    float z3 = bz + uz;

    PUT_CORNERS(out, color, uv00, uv01, uv10, uv11);
}

int func_L23_0EEBF0(Moby *self, Moby *other)
{
    TargetState *state;
    Moby *owner;

    if ((self->flags & 0x2F) != 1)
        return 0;
    state = 0;
    if (self->type->form->flags & 0x8000)
        state = self->state;
    owner = state->owner;
    if (other != 0 && owner != 0 && owner == other)
        return 0;
    return 1;
}

int func_L23_0EEC50(Vertex *vertices, int capacity, ParBlock *group)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    ParBlock *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - out;
        Card *first;
        Card *last;
        Card *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = (Card *)block->data + block->start;
        last = first + block->count;
        p = first;
        do {
            float life = p->life - p->rate;

            if (life < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    last--;
                    *p = *last;
                }
            } else {
                float size;
                unsigned int color;
                Moby *moby;

                EVALUATE_KEY(p, life, size, color);
                moby = p->moby;
                if (moby != 0) {
                    unsigned char gone = IsGone(moby);

                    if (gone) {
                        p->moby = 0;
                    } else {
                        VEC3 world[3];

                        VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(world, &moby->matrix, p->frame, 3);
                        Add(&world[0], &world[0], &moby->matrix.pos);
                        PutCard(out, &world[0], &world[1], &world[2], size, color, 0, 0x80000000, 0x8000, 0x80008000);
                    }
                } else {
                    PutCard(out, &p->frame[0], &p->frame[1], &p->frame[2], size, color, 0, 0x80000000, 0x8000, 0x80008000);
                }
                out += 6;
                p++;
            }
        } while (p != last);
        block->count = last - first;
        block->start = first - (Card *)block->data;
    }
    return out - vertices;
}

int func_L23_0EF2E0(Vertex *vertices, int capacity, ParBlock *group)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    ParBlock *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - out;
        CardUV *first;
        CardUV *last;
        CardUV *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = (CardUV *)block->data + block->start;
        last = first + block->count;
        p = first;
        do {
            unsigned int uv00 = PACK_UV(p->u0, p->v0);
            unsigned int uv01 = PACK_UV(p->u0, p->v1);
            unsigned int uv10 = PACK_UV(p->u1, p->v0);
            unsigned int uv11 = PACK_UV(p->u1, p->v1);
            float life = p->life - p->rate;

            if (life < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    last--;
                    *p = *last;
                }
            } else {
                float size;
                unsigned int color;
                Moby *moby;

                EVALUATE_KEY(p, life, size, color);
                moby = p->moby;
                if (moby != 0) {
                    unsigned char gone = IsGone(moby);

                    if (gone) {
                        p->moby = 0;
                    } else {
                        VEC3 world[3];

                        VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(world, &moby->matrix, p->frame, 3);
                        Add(&world[0], &world[0], &moby->matrix.pos);
                        PutCard(out, &world[0], &world[1], &world[2], size, color, uv00, uv01, uv10, uv11);
                    }
                } else {
                    PutCard(out, &p->frame[0], &p->frame[1], &p->frame[2], size, color, uv00, uv01, uv10, uv11);
                }
                out += 6;
                p++;
            }
        } while (p != last);
        block->count = last - first;
        block->start = first - (CardUV *)block->data;
    }
    return out - vertices;
}
