/* func_L01_157DA0 -- 1116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the cards of the spark sprites that lie flat and writes the two triangles of each one in
 * the horizontal plane. A particle whose life is over is taken out of its block. Returns the number
 * of vertices written.
 *
 * As in the retail code, the height parts of the two directions of a card are zero and are scaled
 * and added all the same, and the other two parts of the second direction are stored and never
 * read back.
 */

struct Vec3 {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float m[3];
    };
};

struct FlatParticle {
    Vec3 pos;                               /* 0x00 */
    Vec3 vel;                               /* 0x0C */
    float size;                             /* 0x18 */
    float life;                             /* 0x1C */
    float lifeStep;                         /* 0x20 */
    float cosine;                           /* 0x24 */
    float sine;                             /* 0x28 */
    float spinSine;                         /* 0x2C */
    float spinCosine;                       /* 0x30 */
    float growth;                           /* 0x34 */
    float drag;                             /* 0x38 */
    unsigned int color;                     /* 0x3C */
};

struct PAR_Block {
    PAR_Block *prev;                        /* 0x00 */
    PAR_Block *next;                        /* 0x04 */
    FlatParticle *parts;                    /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
};

struct Vertex {
    unsigned int uv;                        /* 0x00: two halves, 0x8000 is 1 */
    unsigned int color;                     /* 0x04 */
    Vec3 pos;                               /* 0x08 */
};

static inline float GetAlpha(unsigned int color)
{
    return (float)(color >> 24);
}

static inline unsigned int PackUV(unsigned int u, unsigned int v)
{
    return u | (v << 16);
}

#define PUT_VERTEX(vertex, UV, COLOR, X, Y, Z) \
    do { \
        Vertex *out_ = (vertex); \
        out_->uv = (UV); \
        out_->color = (COLOR); \
        out_->pos.x = (X); \
        out_->pos.y = (Y); \
        out_->pos.z = (Z); \
    } while (0)

/* Writes the two triangles of a card; the first and the last corner are repeated. */
#define PUT_CARD(vertices, color, x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3) \
    do { \
        PUT_VERTEX(&(vertices)[0], PackUV(0, 0), color, x0, y0, z0); \
        PUT_VERTEX(&(vertices)[1], PackUV(0, 0), color, x0, y0, z0); \
        PUT_VERTEX(&(vertices)[2], PackUV(0, 0x8000), color, x1, y1, z1); \
        PUT_VERTEX(&(vertices)[3], PackUV(0x8000, 0), color, x2, y2, z2); \
        PUT_VERTEX(&(vertices)[4], PackUV(0x8000, 0x8000), color, x3, y3, z3); \
        PUT_VERTEX(&(vertices)[5], PackUV(0x8000, 0x8000), color, x3, y3, z3); \
    } while (0)

extern "C" int func_L01_157DA0(Vertex *vertices, int maxVertices, PAR_Block *group)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + maxVertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        FlatParticle *begin;
        FlatParticle *end;
        FlatParticle *particle;

        if (limit - out < block->count * 6) {
            block->count = (limit - out) / 6;
            if (block->count == 0) {
                continue;
            }
        }
        begin = block->parts + block->first;
        end = begin + block->count;
        particle = begin;
        do {
            particle->life -= particle->lifeStep;
            if (particle->life <= 0.0f) {
                if (particle == begin) {
                    begin++;
                    particle++;
                    continue;
                }
                end--;
                *particle = *end;
                continue;
            }

            float alpha = GetAlpha(particle->color) * particle->life;
            unsigned int color = (particle->color & 0xFFFFFF) | ((int)alpha << 24);

            float oldCosine = particle->cosine;
            float oldSine = particle->sine;
            float spinSine = particle->spinSine;
            float spinCosine = particle->spinCosine;
            float cosine = spinCosine * oldCosine - spinSine * oldSine;
            float sine = spinCosine * oldSine + spinSine * oldCosine;
            particle->cosine = cosine;
            particle->sine = sine;

            const Vec3 *velocity = &particle->vel;
            particle->pos.x += velocity->x;
            particle->pos.y += velocity->y;
            particle->pos.z += velocity->z;
            float x = particle->pos.x;
            float y = particle->pos.y;
            float z = particle->pos.z;

            particle->size += particle->growth;
            float size = particle->size;
            particle->vel.x *= particle->drag;
            particle->vel.z *= particle->drag;

            Vec3 across = { cosine, 0.0f, sine };
            Vec3 along = { -sine, 0.0f, cosine };
            float acrossX = across.x * size, acrossY = across.y * size, acrossZ = across.z * size;
            float alongX = along.x * size, alongY = along.y * size, alongZ = along.z * size;

            float x0 = x - acrossX - alongX, y0 = y - acrossY - alongY, z0 = z - acrossZ - alongZ;
            float x1 = x - acrossX + alongX, y1 = y - acrossY + alongY, z1 = z - acrossZ + alongZ;
            float x2 = x + acrossX - alongX, y2 = y + acrossY - alongY, z2 = z + acrossZ - alongZ;
            float x3 = x + acrossX + alongX, y3 = y + acrossY + alongY, z3 = z + acrossZ + alongZ;
            PUT_CARD(out, color, x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3);
            out += 6;
            particle++;
        } while (particle != end);
        block->count = end - begin;
        block->first = begin - block->parts;
    }
    return out - vertices;
}
