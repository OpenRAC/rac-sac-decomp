/* WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi -- 1972 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the texture and computes the derived rates of a wisp emitter config.
 * The second function ages the wisps of a particle group, removes the dead ones
 * and gives the others a new direction and texture frame. The third one writes a
 * textured strip facing the camera for each wisp and draws a card at its end.
 * The first and last vertices of a strip are written twice, and each texture
 * coordinate is converted twice, as in the original code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WalloperWisp_EmitterConfig {
    float duration;                     /* 0x00 */
    unsigned int colorStart;            /* 0x04 */
    unsigned int colorEnd;              /* 0x08 */
    float width;                        /* 0x0C */
    float hold;                         /* 0x10 */
    float frameCount;                   /* 0x14 */
    float cardSize;                     /* 0x18 */
    unsigned int cardColor;             /* 0x1C */
    unsigned int cardTexture;           /* 0x20 */
    unsigned char randomDirection;      /* 0x24 */
    float rate;                         /* 0x28 */
    float fadeScale;                    /* 0x2C */
    float frameWidth;                   /* 0x30 */
} WalloperWisp_EmitterConfig;

typedef struct WalloperWisp {
    float life;                         /* 0x00 */
    VEC3 direction;                     /* 0x04 */
    float uStart;                       /* 0x10 */
    float uEnd;                         /* 0x14 */
    const float *length;                /* 0x18 */
    const VEC3 *origin;                 /* 0x1C */
    const WalloperWisp_EmitterConfig *config; /* 0x20 */
} WalloperWisp;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Group {
    struct PAR_Group *prev;             /* 0x00 */
    struct PAR_Group *next;             /* 0x04 */
    WalloperWisp *data;                 /* 0x08 */
    unsigned short start;               /* 0x0C */
    unsigned short count;               /* 0x0E */
} PAR_Group;

typedef struct Camera {
    char pad_00[0x70];
    VEC3 eye;                           /* 0x70 */
} Camera;

typedef struct PAR_UpdateAndTesselateContext {
    const Camera *camera;               /* 0x00 */
} PAR_UpdateAndTesselateContext;

typedef struct WispVertex {
    unsigned int uv;                    /* 0x00 */
    unsigned int color;                 /* 0x04 */
    VEC3 pos;                           /* 0x08 */
} WispVertex;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int fptoui(float x);
extern void DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(
    const VEC3 *pos, const VEC3 *normal, unsigned int texture, float width, float height, unsigned int color);

static __inline__ float MaxFloat(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float Root(float x)
{
    return sqrtf(x);
}

#define PUT_VERTEX(out, texCoord, tint, px, py, pz) \
    do { \
        WispVertex *v = (out); \
 \
        v->uv = (texCoord); \
        v->color = (tint); \
        v->pos.x = (px); \
        v->pos.y = (py); \
        v->pos.z = (pz); \
    } while (0)

void WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi(
    WalloperWisp_EmitterConfig *config, unsigned int texture)
{
    config->cardTexture = texture;
    config->rate = 1.0f / config->duration;
    config->frameWidth = 1.0f / config->frameCount;
    config->fadeScale = 1.0f / MaxFloat(1.0f - config->hold * config->rate, 0.01f);
}

void func_L03_00182E90(PAR_Group *group)
{
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        WalloperWisp *wisp = block->data + block->start;
        WalloperWisp *last = wisp + block->count;

        do {
            float life = wisp->life;
            float length = *wisp->length * 0.95f;

            if (life < 0.0f || length < 0.1f) {
                *wisp = *--last;
            } else {
                const WalloperWisp_EmitterConfig *config = wisp->config;

                wisp->life = life - config->rate;
                if (config->randomDirection)
                    RandomDirection(&wisp->direction);
                wisp->uStart = config->frameWidth * (float)RandomBelow((int)config->frameCount);
                wisp->uEnd = wisp->uStart + config->frameWidth;
                wisp++;
            }
        } while (wisp != last);
        block->count = last - (block->data + block->start);
    }
}

int func_L03_00183178(
    WispVertex *vertices, int capacity, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    WispVertex *vertex = vertices;
    WispVertex *limit = vertices + capacity;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        WalloperWisp *wisp;
        WalloperWisp *last;

        if (limit - vertex < block->count * 6) {
            block->count = (limit - vertex) / 6;
            if (block->count == 0)
                continue;
        }
        wisp = block->data + block->start;
        last = wisp + block->count;
        do {
            const WalloperWisp_EmitterConfig *config = wisp->config;
            const VEC3 *origin = wisp->origin;
            const Camera *camera = context->camera;
            VEC3 tip;
            float x = origin->x, y = origin->y, z = origin->z;
            float viewX = x - camera->eye.x, viewY = y - camera->eye.y, viewZ = z - camera->eye.z;
            float dirX = wisp->direction.x, dirY = wisp->direction.y, dirZ = wisp->direction.z;
            float length = *wisp->length * 0.95f;
            float endX = x + dirX * length, endY = y + dirY * length, endZ = z + dirZ * length;
            float sideX = viewY * dirZ - viewZ * dirY;
            float sideY = viewZ * dirX - viewX * dirZ;
            float sideZ = viewX * dirY - viewY * dirX;
            float width = config->width;
            float squared = sideX * sideX + sideY * sideY + sideZ * sideZ;
            float offsetX, offsetY, offsetZ;
            float leftX, leftY, leftZ, rightX, rightY, rightZ;
            float endLeftX, endLeftY, endLeftZ, endRightX, endRightY, endRightZ;
            float uStart, uEnd;
            unsigned int uv0, uv1, uv2, uv3, colorStart, colorEnd;

            if (squared > 1.00000011e-06f)
                width = width / Root(squared);
            offsetX = sideX * width;
            offsetY = sideY * width;
            offsetZ = sideZ * width;
            rightX = x + offsetX;
            rightY = y + offsetY;
            rightZ = z + offsetZ;
            leftX = x - offsetX;
            leftY = y - offsetY;
            leftZ = z - offsetZ;
            endRightX = endX + offsetX;
            endRightY = endY + offsetY;
            endRightZ = endZ + offsetZ;
            endLeftX = endX - offsetX;
            endLeftY = endY - offsetY;
            endLeftZ = endZ - offsetZ;
            colorStart = config->colorStart;
            colorEnd = config->colorEnd;
            uStart = wisp->uStart * 32768.0f;
            uEnd = wisp->uEnd * 32768.0f;
            uv0 = fptoui(uStart) << 16;
            uv1 = fptoui(uEnd) << 16;
            uv2 = (fptoui(uStart) << 16) | 0x8000;
            uv3 = (fptoui(uEnd) << 16) | 0x8000;
            PUT_VERTEX(&vertex[0], uv0, colorStart, rightX, rightY, rightZ);
            PUT_VERTEX(&vertex[1], uv0, colorStart, rightX, rightY, rightZ);
            PUT_VERTEX(&vertex[2], uv1, colorStart, leftX, leftY, leftZ);
            PUT_VERTEX(&vertex[3], uv2, colorEnd, endRightX, endRightY, endRightZ);
            PUT_VERTEX(&vertex[4], uv3, colorEnd, endLeftX, endLeftY, endLeftZ);
            PUT_VERTEX(&vertex[5], uv3, colorEnd, endLeftX, endLeftY, endLeftZ);
            Set(&tip, endX, endY, endZ);
            DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(&tip, &wisp->direction, config->cardTexture,
                config->cardSize, config->cardSize, config->cardColor);
            vertex += 6;
            wisp++;
        } while (wisp != last);
        block->count = last - (block->data + block->start);
    }
    return vertex - vertices;
}
