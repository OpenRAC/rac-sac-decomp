/* SimpleSpark_Spawn__FPC4VEC4T0PC18SimpleSpark_Paramsb -- 2196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a simple spark with a random size and life taken from the ranges of
 * its parameters; the second function moves, bounces and draws the sparks of
 * another system every frame and frees the dead ones.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

/* The size of a texture, in texels. */
typedef struct TexelSize {
    unsigned short width;                   /* 0x00 */
    unsigned short height;                  /* 0x02 */
} TexelSize;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    TexelSize size;                         /* 0x04 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern float atan2f(float y, float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float angle, int unused, float u0, float v0, float u1, float v1);
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct SimpleSpark_Params {
    char pad_00[0x10];
    unsigned int startColor;                /* 0x10 */
    unsigned int endColor;                  /* 0x14 */
    float minSize;                          /* 0x18 */
    float maxSize;                          /* 0x1C */
    float startScale;                       /* 0x20 */
    float endScale;                         /* 0x24 */
    float drag;                             /* 0x28 */
    float minLife;                          /* 0x2C */
    float maxLife;                          /* 0x30 */
    float spin;                             /* 0x34 */
    unsigned char fade;                     /* 0x38 */
    unsigned char flag;                     /* 0x39 */
    unsigned char kind;                     /* 0x3A */
} SimpleSpark_Params;

extern void SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(int kind, const VEC4 *pos, const VEC4 *velocity,
    float size, float startScale, float endScale, unsigned int startColor, unsigned int endColor, float drag, float life,
    int fade, float spin, int flag, int force);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void SimpleSpark_Spawn__FPC4VEC4T0PC18SimpleSpark_Paramsb(const VEC4 *pos, const VEC4 *velocity, const SimpleSpark_Params *params, int force)
{
    int kind = params->kind;
    float size = RandomFloat(params->minSize, params->maxSize);
    float life = RandomFloat(params->minLife, params->maxLife);

    SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(kind, pos, velocity, size, params->startScale, params->endScale,
        params->startColor, params->endColor, params->drag, life, params->fade, params->spin, params->flag, force);
}

extern unsigned int *PAR_GetSystemMaterialFormat__Fi(int index);

typedef struct BounceFormat {
    unsigned int f0 : 10;
    unsigned int blend : 4;
    unsigned int f14 : 18;
} BounceFormat;

typedef struct BounceParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float height;                           /* 0x24 */
    float gravity;                          /* 0x28 */
    float width;                            /* 0x2C */
    float floorY;                           /* 0x30 */
} BounceParticle;

/* The angle brought back between minus pi and pi. */
static __inline__ float WrapAngle(float angle)
{
    float offset, turns;

    if (angle >= 0.0f)
        offset = 3.1415927f;
    else
        offset = -3.1415927f;
    angle += offset;
    turns = angle / 6.2831855f;
    turns = (int)turns * 6.2831855f;
    angle -= turns;
    return angle - offset;
}

/* Packs color channels held in integers. */
static __inline__ unsigned int PackChannels(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    unsigned int color = alpha << 24;

    color |= blue << 16;
    color |= green << 8;
    color |= red;
    return color;
}

/* Moves the bouncing sparks for a frame, and draws a card along the speed of each one. */
static int func_L05_0F4178(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    unsigned int size = context->size.width | (context->size.height << 16);
    float v00, v01, v02, v10, v11, v12;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    v00 = render->view[0][0];
    v01 = render->view[0][1];
    v02 = render->view[0][2];
    v10 = render->view[1][0];
    v11 = render->view[1][1];
    v12 = render->view[1][2];
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    ((BounceFormat *)PAR_GetSystemMaterialFormat__Fi(group->system))->blend = 3;
    for (node = group->next; node != group; node = node->next) {
        BounceParticle *first = (BounceParticle *)node->data + node->first;
        BounceParticle *end = first + node->count;
        BounceParticle *p = first;

        do {
            float life = p->life;
            float vx, vy, vz, px, py, pz, floorY, speed, length, scale, dotX, dotY, cosA, sinA, width, height;
            float x, y, w, inv, halfW, halfH, cosX, sinX, sinY, cosY, extentX, extentY;

            if (life < 0.0f) {
                if (p == first) {
                    first++;
                } else {
                    *p = *--end;
                    continue;
                }
            } else {
                vx = p->velocity.x;
                vy = p->velocity.y - p->gravity;
                vz = p->velocity.z;
                px = p->pos.x + vx;
                py = p->pos.y + vy;
                pz = p->pos.z + vz;
                floorY = p->floorY;
                p->life = life - p->decay;
                if (py < floorY) {
                    vx *= 0.9f;
                    vy *= -0.75f;
                    vz *= 0.9f;
                    py = 2.0f * floorY - py;
                    p->velocity.x = vx;
                    p->velocity.z = vz;
                }
                p->velocity.y = vy;
                p->pos.x = px;
                p->pos.y = py;
                p->pos.z = pz;
                height = p->height;
                width = p->width;
                speed = vx * vx + vy * vy + vz * vz;
                if (speed < 0.001f * 0.001f) {
                    cosA = 1.0f;
                    sinA = 0.0f;
                } else {
                    length = sqrtf(speed);
                    dotX = vx * v00 + vy * v01 + vz * v02;
                    dotY = vx * v10 + vy * v11 + vz * v12;
                    scale = -1.0f / length;
                    cosA = scale * dotX;
                    sinA = scale * dotY;
                }
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    x = px * m00 + py * m10 + pz * m20 + m30;
                    y = px * m01 + py * m11 + pz * m21 + m31;
                    w = px * m03 + py * m13 + pz * m23 + m33;
                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    halfW = width * inv;
                    halfH = height * inv;
                    cosX = cosA * (scaleX * halfW);
                    sinX = sinA * (scaleX * halfH);
                    sinY = sinA * (scaleY * halfW);
                    cosY = cosA * (scaleY * halfH);
                    extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                    extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                    if (limitX < extentX) goto next;
                    if (limitY < extentY) goto next;
                } while (0);
                {
                    VEC3 pos;
                    unsigned int color = p->color;
                    unsigned int red = (unsigned int)((float)(color & 0xFF) * life);
                    unsigned int green = (unsigned int)((float)((color >> 8) & 0xFF) * life);
                    unsigned int blue = (unsigned int)((float)((color >> 16) & 0xFF) * life);
                    float angle;

                    color = PackChannels(red, green, blue, color >> 24);
                    pos.x = px;
                    pos.y = py;
                    pos.z = pz;
                    angle = atan2f(sinA, cosA);
                    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                        width, height, color, WrapAngle(angle), 0,
                        0.0f / (float)context->size.width, (float)(size & 0xFFFF) / (float)context->size.width,
                        0.0f / (float)context->size.height, (float)((size >> 16) & 0xFFFF) / (float)context->size.height);
                }
            }
        next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (BounceParticle *)node->data;
    }
    return 0;
}
