/* func_L07_1418A0 -- 876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Particle callback of a double spiral: turns the phase and the height of every particle by one
 * step, finds its place about the centre of the group, projects it to the screen and writes a
 * sprite of two corners for each one that is in front of the camera and not completely off
 * screen. The corners are converted to integers before the test against the screen limits.
 * Blocks that do not fit in the vertex buffer are cut. Returns the number of vertices.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SpiralParticle {
    float sinPhase;                         /* 0x00 */
    float cosPhase;                         /* 0x04 */
    float cosHeight;                        /* 0x08 */
    float sinHeight;                        /* 0x0C */
} SpiralParticle;

typedef struct SpiralConfig {
    float height;                           /* 0x00 */
    float width;                            /* 0x04 */
    float unk_08;
    float radius;                           /* 0x0C */
    float unk_10;
    float amplitude;                        /* 0x14 */
} SpiralConfig;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    SpiralParticle *data;                   /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    int unk_10;
    const VEC3 *center;                     /* 0x14 */
    unsigned int color;                     /* 0x18 */
    float sinTurn;                          /* 0x1C */
    float cosTurn;                          /* 0x20 */
    float sinWave;                          /* 0x24 */
    float cosWave;                          /* 0x28 */
    const SpiralConfig *config;             /* 0x2C */
} PAR_Group;

typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    unsigned short unk_0E;
} SpriteVertex;

typedef struct DRAW_RenderContext {
    float projection[4][4];                 /* 0x00 */
    char pad_40[0x80];
    float centerX, centerY;                 /* 0xC0 */
    float unk_C8;
    float limitX, limitY;                   /* 0xCC */
    float scaleX, scaleY;                   /* 0xD4 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
    unsigned short textureWidth;            /* 0x04 */
    unsigned short textureHeight;           /* 0x06 */
} PAR_UpdateAndTesselateContext;

extern float fabsf(float x);

/* The corner of a sprite with a texture coordinate of its own. */
#define SET_SPRITE_CORNER(corner, tuv, rgba, px, py, pz) \
    do { \
        SpriteVertex *vertex = (corner); \
        vertex->uv = (tuv); \
        vertex->color = (rgba); \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
    } while (0)

/* Projects a point and writes the two corners of its sprite, or jumps to `skip` when the sprite
 * is behind the camera or completely off screen. */
#define DRAW_SPRITE(ptr, px, py, pz, width, height, tuv, rgba, skip) \
    do { \
        float viewX = (px) * m00 + (py) * m10 + (pz) * m20 + m30; \
        float viewY = (px) * m01 + (py) * m11 + (pz) * m21 + m31; \
        float w = (px) * m03 + (py) * m13 + (pz) * m23 + m33; \
        float inv, screenX, screenY, halfWidth, halfHeight, middleX, middleY; \
        float left, right, top, bottom, extentX, extentY; \
        int x0, y0, x1, y1; \
        \
        if (w < 0.1f) \
            goto skip; \
        inv = 1.0f / w; \
        screenX = viewX * inv; \
        screenY = viewY * inv; \
        halfWidth = scaleX * ((width) * inv); \
        halfHeight = scaleY * ((height) * inv); \
        middleX = centerX + screenX; \
        middleY = centerY + screenY; \
        left = middleX - halfWidth; \
        right = middleX + halfWidth; \
        top = middleY - halfHeight; \
        bottom = middleY + halfHeight; \
        extentX = fabsf(screenX) - halfWidth; \
        extentY = fabsf(screenY) - halfHeight; \
        x0 = (int)left; \
        y0 = (int)top; \
        x1 = (int)right; \
        y1 = (int)bottom; \
        if (limitX < extentX) \
            goto skip; \
        if (limitY < extentY) \
            goto skip; \
        (ptr)[0].x = x0; \
        (ptr)[0].y = y0; \
        (ptr)[0].uv = 0; \
        (ptr)[0].z = -1; \
        (ptr)[0].color = (rgba); \
        SET_SPRITE_CORNER(&(ptr)[1], tuv, rgba, x1, y1, -1); \
    } while (0)

int func_L07_1418A0(void *buffer, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *vertices = buffer;
    SpriteVertex *out = vertices;
    SpriteVertex *last = vertices + maxVertices;
    const DRAW_RenderContext *render = context->render;
    const SpiralConfig *config = group->config;
    unsigned int uv = context->textureWidth | (context->textureHeight << 16);
    const VEC3 *center = group->center;
    float radius = config->radius;
    float sinTurn = group->sinTurn;
    float cosTurn = group->cosTurn;
    float sinWave = group->sinWave;
    float cosWave = group->cosWave;
    unsigned int color = group->color;
    float centerX = render->centerX;
    float centerY = render->centerY;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->projection[0][0];
    float m01 = render->projection[0][1];
    float m03 = render->projection[0][3];
    float m10 = render->projection[1][0];
    float m11 = render->projection[1][1];
    float m13 = render->projection[1][3];
    float m20 = render->projection[2][0];
    float m21 = render->projection[2][1];
    float m23 = render->projection[2][3];
    float m30 = render->projection[3][0];
    float m31 = render->projection[3][1];
    float m33 = render->projection[3][3];
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        SpiralParticle *particle;
        SpiralParticle *end;
        int available = last - out;

        if (available < node->count * 2) {
            node->count = available / 2;
            if (node->count == 0)
                continue;
        }
        particle = node->data + node->first;
        end = particle + node->count;
        do {
            float x = center->x + particle->cosPhase * radius;
            float y = center->y + particle->sinHeight * config->amplitude;
            float z = center->z + particle->sinPhase * radius;
            float cosPhase = particle->cosPhase * cosTurn - particle->sinPhase * sinTurn;
            float sinPhase = particle->sinPhase * cosTurn + particle->cosPhase * sinTurn;
            float sinHeight = particle->sinHeight * cosWave - particle->cosHeight * sinWave;
            float cosHeight = particle->cosHeight * cosWave + particle->sinHeight * sinWave;

            particle->cosPhase = cosPhase;
            particle->sinPhase = sinPhase;
            particle->sinHeight = sinHeight;
            particle->cosHeight = cosHeight;
            DRAW_SPRITE(out, x, y, z, config->width, config->height, uv, color, next);
            out += 2;
        next:
            particle++;
        } while (particle != end);
        node->count = end - (node->data + node->first);
    }
    return out - vertices;
}
