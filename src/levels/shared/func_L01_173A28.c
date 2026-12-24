/* func_L01_173A28 -- 1200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores a pair of values, the second one read through a pointer. The second function
 * ages the streaks of a particle group and writes each one as a quad that turns around
 * its own direction to face the camera. The first and last corners of each quad are
 * written twice, as in the original, to join separate quads in one strip.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct FloatPair {
    float first;                            /* 0x00 */
    float second;                           /* 0x04 */
} FloatPair;

/* The view of the frame. */
typedef struct DRAW_RenderContext {
    char pad_00[0x70];
    VEC3 eye;                               /* 0x70 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct ParticleVertex {
    unsigned int uv;                        /* 0x00: u in the low half, v in the high half */
    unsigned int color;                     /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} ParticleVertex;

/* A color channel at the end of the fade, and what the fade adds to it. */
typedef struct ChannelFade {
    float base;                             /* 0x00 */
    float range;                            /* 0x04 */
} ChannelFade;

typedef struct StreakConfig {
    char pad_00[8];
    float widthStart;                       /* 0x08 */
    float widthEnd;                         /* 0x0C */
    float lengthStart;                      /* 0x10 */
    float lengthEnd;                        /* 0x14 */
    char pad_18[0x1C];
    ChannelFade red;                        /* 0x34 */
    ChannelFade green;                      /* 0x3C */
    ChannelFade blue;                       /* 0x44 */
    float alpha;                            /* 0x4C */
} StreakConfig;

typedef struct StreakParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 direction;                         /* 0x14 */
    float fadeRate;                         /* 0x20 */
    const StreakConfig *config;             /* 0x24 */
} StreakParticle;

extern float sqrtf(float x);
extern float fabsf(float x);

/* The end value of a range that starts at the given one when the amount is 1. */
static __inline__ float Blend(float start, float end, float amount)
{
    return (start - end) * amount + end;
}

/* The smaller of two values, without a branch. */
static __inline__ float Smaller(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

/* Texture coordinates in 1.15 fixed point. */
#define PACK_UV(u, v) ((unsigned int)((u) * 32768.0f) | ((unsigned int)((v) * 32768.0f) << 16))

static __inline__ unsigned int PackColor(float red, float green, float blue, float alpha)
{
    return ((int)alpha << 24) | ((int)blue << 16) | ((int)green << 8) | (int)red;
}

#define PUT_VERTEX(slot, texel, rgba, vx, vy, vz) \
    do { \
        ParticleVertex *out = (slot); \
        out->uv = (texel); \
        out->color = (rgba); \
        out->pos.x = (vx); \
        out->pos.y = (vy); \
        out->pos.z = (vz); \
    } while (0)

void func_L01_173A28(FloatPair *out, const float *second, float first)
{
    out->first = first;
    out->second = *second;
}

int func_L01_173A38(ParticleVertex *vertices, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    ParticleVertex *vertex = vertices;
    ParticleVertex *vertexEnd = vertices + maxVertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        StreakParticle *p, *end;

        if (vertexEnd - vertex < block->count * 6) {
            block->count = (vertexEnd - vertex) / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (StreakParticle *)block->data + block->first;
        end = p + block->count;
        do {
            float life = p->life;

            p->life = life - p->decay;
            if (life < 0.0f) {
                end--;
                *p = *end;
            } else {
                const StreakConfig *config = p->config;
                const DRAW_RenderContext *render = context->render;
                float x = p->pos.x, y = p->pos.y, z = p->pos.z;
                float dirX = p->direction.x, dirY = p->direction.y, dirZ = p->direction.z;
                float toX = x - render->eye.x;
                float toY = y - render->eye.y;
                float toZ = z - render->eye.z;
                float sideY = toZ * dirX - toX * dirZ;
                float sideX = toY * dirZ - toZ * dirY;
                float sideZ = toX * dirY - toY * dirX;
                float length = Blend(config->lengthStart, config->lengthEnd, life);
                float width = Blend(config->widthStart, config->widthEnd, life);
                float lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
                float nearX0, nearY0, nearZ0, nearX1, nearY1, nearZ1;
                float tipX0, tipY0, tipZ0, tipX1, tipY1, tipZ1;
                float tipX, tipY, tipZ;
                float offsetX, offsetY, offsetZ;
                float fade;
                unsigned int color;

                dirX *= length;
                dirY *= length;
                dirZ *= length;
                tipX = x + dirX;
                tipY = y + dirY;
                tipZ = z + dirZ;
                if (lengthSquared > 0.001f * 0.001f) {
                    float sideLength = sqrtf(lengthSquared);

                    width /= sideLength;
                }
                offsetX = sideX * width;
                offsetY = sideY * width;
                offsetZ = sideZ * width;
                fade = Smaller(p->fadeRate * life, 1.0f);
                color = PackColor(config->red.base + config->red.range * fade,
                    config->green.base + config->green.range * fade,
                    config->blue.base + config->blue.range * fade,
                    config->alpha * fade);
                nearX0 = x + offsetX;
                nearY0 = y + offsetY;
                nearZ0 = z + offsetZ;
                nearX1 = x - offsetX;
                nearY1 = y - offsetY;
                nearZ1 = z - offsetZ;
                tipX0 = tipX + offsetX;
                tipY0 = tipY + offsetY;
                tipZ0 = tipZ + offsetZ;
                tipX1 = tipX - offsetX;
                tipY1 = tipY - offsetY;
                tipZ1 = tipZ - offsetZ;
                PUT_VERTEX(&vertex[0], PACK_UV(0.0f, 0.0f), color, nearX0, nearY0, nearZ0);
                PUT_VERTEX(&vertex[1], PACK_UV(0.0f, 0.0f), color, nearX0, nearY0, nearZ0);
                PUT_VERTEX(&vertex[2], PACK_UV(0.0f, 1.0f), color, nearX1, nearY1, nearZ1);
                PUT_VERTEX(&vertex[3], PACK_UV(1.0f, 0.0f), color, tipX0, tipY0, tipZ0);
                PUT_VERTEX(&vertex[4], PACK_UV(1.0f, 1.0f), color, tipX1, tipY1, tipZ1);
                PUT_VERTEX(&vertex[5], PACK_UV(1.0f, 1.0f), color, tipX1, tipY1, tipZ1);
                vertex += 6;
                p++;
            }
        } while (p != end);
        block->count = end - ((StreakParticle *)block->data + block->first);
    }
    return vertex - vertices;
}
