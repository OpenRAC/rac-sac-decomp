/* GCSPAR_RingUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the rings of a giant battle for one frame and draws each one as a flat card of two
 * triangles that grows, brightens and fades with its life. The dead ones are removed from
 * their block. Returns the number of vertices written. The forward vector is read
 * twice, before and after the life is stored, as the retail code does.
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

struct PAR_UpdateAndTesselateContext;

typedef struct RingVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} RingVertex;

typedef struct RingConfig {
    char pad_00[8];
    float width;                            /* 0x08 */
    float length;                           /* 0x0C */
    float offset;                           /* 0x10 */
    float scale;                            /* 0x14 */
    char pad_18[8];
    float brightness;                       /* 0x20 */
    unsigned int color;                     /* 0x24 */
    char pad_28[0xC];
    float lifeStep;                         /* 0x34 */
    float growth;                           /* 0x38 */
    float fadeRate;                         /* 0x3C */
    float brightnessSlope;                  /* 0x40 */
} RingConfig;

typedef struct Ring {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 side;                              /* 0x10 */
    VEC3 forward;                           /* 0x1C */
    unsigned int uv;                        /* 0x28 */
    const RingConfig *config;               /* 0x2C */
} Ring;

extern float fabsf(float x);

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static __inline__ void PutVertex(RingVertex *v, unsigned int st, unsigned int rgba, float x, float y, float z)
{
    v->st = st;
    v->rgba = rgba;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
}

#define PUT_VERTEX(v, st, rgba, x, y, z) \
    do { \
        PutVertex(v, st, rgba, x, y, z); \
    } while (0)

/* Two triangles as a strip, with the first and last corner doubled to join it to its neighbours. */
#define PUT_CARD(v, rgba, a, b, c, d) \
    do { \
        PUT_VERTEX(&(v)[0], uv##a, rgba, x##a, y##a, z##a); \
        PUT_VERTEX(&(v)[1], uv##a, rgba, x##a, y##a, z##a); \
        PUT_VERTEX(&(v)[2], uv##b, rgba, x##b, y##b, z##b); \
        PUT_VERTEX(&(v)[3], uv##c, rgba, x##c, y##c, z##c); \
        PUT_VERTEX(&(v)[4], uv##d, rgba, x##d, y##d, z##d); \
        PUT_VERTEX(&(v)[5], uv##d, rgba, x##d, y##d, z##d); \
    } while (0)

int GCSPAR_RingUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int maxVertices, PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context)
{
    RingVertex *vertices = (RingVertex *)data;
    RingVertex *v = vertices;
    RingVertex *end = vertices + maxVertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        Ring *p;
        Ring *last;

        /* Each ring needs room for six vertices. */
        if (end - v < block->count * 6) {
            block->count = (end - v) / 6;
            if (block->count == 0) continue;
        }
        p = (Ring *)block->data + block->first;
        last = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const RingConfig *config = p->config;
                float age = 1.0f - life;
                const VEC3 *forward = &p->forward;
                float forwardX = forward->x;
                float forwardY = forward->y;
                float forwardZ = forward->z;
                float fade, scale, width, length, offset, brightness, red, green, blue, alpha;
                float x, y, z, sideX, sideY, sideZ, alongX, alongY, alongZ;
                float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
                unsigned int tint, color, uv, uv0, uv1, uv2, uv3;

                p->life = life - config->lifeStep;
                fade = MinFloat(1.0f, config->fadeRate * life);
                scale = config->scale + config->growth * age;
                width = config->width * scale;
                length = config->length * scale;
                offset = config->offset * scale;
                x = p->pos.x + forwardX * offset;
                y = p->pos.y + forwardY * offset;
                z = p->pos.z + forwardZ * offset;
                brightness = config->brightness - config->brightnessSlope * fade;
                tint = config->color;
                blue = (float)(tint & 0xFF) * brightness;
                green = (float)((tint >> 8) & 0xFF) * brightness;
                red = (float)((tint >> 16) & 0xFF) * brightness;
                alpha = (float)((tint >> 24) & 0xFF) * fade;
                color = ((int)alpha << 24) | ((int)red << 16) | ((int)green << 8) | (int)blue;
                sideX = p->side.x * width;
                sideY = p->side.y * width;
                sideZ = p->side.z * width;
                alongX = p->forward.x * length;
                alongY = p->forward.y * length;
                alongZ = p->forward.z * length;
                uv = p->uv;
                uv0 = uv & 0xC0008000;
                uv1 = (uv << 2) & 0xC0008000;
                uv2 = (uv << 4) & 0xC0008000;
                uv3 = (uv << 6) & 0xC0008000;
                x0 = x - sideX - alongX;
                y0 = y - sideY - alongY;
                z0 = z - sideZ - alongZ;
                x1 = x - sideX + alongX;
                y1 = y - sideY + alongY;
                z1 = z - sideZ + alongZ;
                x2 = x + sideX - alongX;
                y2 = y + sideY - alongY;
                z2 = z + sideZ - alongZ;
                x3 = x + sideX + alongX;
                y3 = y + sideY + alongY;
                z3 = z + sideZ + alongZ;
                PUT_CARD(v, color, 0, 1, 2, 3);
                v += 6;
                p++;
            }
        } while (p != last);
        block->count = last - ((Ring *)block->data + block->first);
    }
    return v - vertices;
}
