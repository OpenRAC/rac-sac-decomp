/* func_L01_124488 -- 1420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the bolts of a troupe: a spinning flare at the head of every live bolt, and a ribbon that
 * faces the camera from its tail to its head. The bolt fades out once its life is over.
 *
 * The retail function works out the six vertices of the ribbon in a local array but never hands
 * them to the renderer, so only the flare can be seen. It also asks for the render context and for
 * the size of the flare texture without using the answers. The sibling function func_L05_0E4A28
 * does the same work and does add its ribbon to the mesh.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct BoltConfig {
    char pad_00[4];
    float speed;                            /* 0x04 */
    char pad_08[0x2C];
    float tailStart;                        /* 0x34 */
    float tailRate;                         /* 0x38 */
    char pad_3C[0x4C];
    unsigned int flareColor;                /* 0x88 */
    float flareSize;                        /* 0x8C */
    char pad_90[0x0C];
    float stretch;                          /* 0x9C */
    float tailWidth;                        /* 0xA0 */
    float headWidth;                        /* 0xA4 */
    unsigned int color;                     /* 0xA8 */
    float fadeRate;                         /* 0xAC */
} BoltConfig;

typedef struct Bolt {
    float age;                              /* 0x00 */
    float life;                             /* 0x04 */
    char pad_08[8];
    VEC3 pos;                               /* 0x10 */
    VEC3 dir;                               /* 0x1C */
    char pad_28[0x0C];
} Bolt;

typedef struct BoltBlock {
    struct BoltBlock *next;                 /* 0x00 */
    char pad_04[8];
    Bolt *bolts;                            /* 0x0C */
    int count;                              /* 0x10 */
} BoltBlock;

typedef struct BoltTroupe {
    char pad_00[8];
    BoltBlock *blocks;                      /* 0x08 */
    char pad_0C[0x10];
    const BoltConfig *config;               /* 0x1C */
    char pad_20[0x1C];
    unsigned int material;                  /* 0x3C */
} BoltTroupe;

typedef struct RibbonVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x;                                /* 0x08 */
    float y;                                /* 0x0C */
    float z;                                /* 0x10 */
} RibbonVertex;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern MATRIX4 g_cam_worldMat;
extern int rand(void);
extern float fabsf(float x);
extern float sqrtf(float x);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern int TEXMGR_GetHeight__FUi(unsigned int tex);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float angle, int unused, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float RandomRange(float min, float max)
{
    return min + (max - min) * (rand() * 4.6566129e-10f);
}

static __inline__ float InvSqrt(float a)
{
    return 1.0f / sqrtf(a);
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ float Positive(float a)
{
    return (a + fabsf(a)) * 0.5f;
}

#define PUT_VERTEX(v, st, rgba, px, py, pz) \
    do { \
        RibbonVertex *vertex = (v); \
        vertex->uv = (st); \
        vertex->color = (rgba); \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
    } while (0)

/* The value as a texture coordinate with fifteen bits after the point. */
#define TO_TEXTURE(out, value) \
    do { \
        (out) = (value) * 32768.0f; \
    } while (0)

#define UV(u, v) (((u) << 16) | (v))

/* Writes the two ends of the ribbon; the first and the last vertex are doubled to join the strips. */
#define PUT_RIBBON() \
    do { \
        color = config->color; \
        u1 = UV((int)uEnd, 0); \
        u1Edge = UV((int)uEnd, 0x8000); \
        end = vertices; \
        PUT_VERTEX(end + 0, UV(0x8000, 0), color, a0x, a0y, a0z); \
        PUT_VERTEX(end + 1, UV(0x8000, 0), color, a0x, a0y, a0z); \
        PUT_VERTEX(end + 2, UV(0x8000, 0x8000), color, a1x, a1y, a1z); \
        PUT_VERTEX(end + 3, u1, color, b0x, b0y, b0z); \
        PUT_VERTEX(end + 4, u1Edge, color, b1x, b1y, b1z); \
        PUT_VERTEX(end + 5, u1Edge, color, b1x, b1y, b1z); \
    } while (0)

void func_L01_124488(BoltTroupe *self)
{
    const BoltConfig *config = self->config;
    const MATRIX4 *camera;
    float speed;
    unsigned int tex;
    BoltBlock *block;
    float ax, ay, az, bx, by, bz;
    float eyeAX, eyeAY, eyeAZ, eyeBX, eyeBY, eyeBZ;
    float sideAX, sideAY, sideAZ, sideBX, sideBY, sideBZ, lenA, lenB, scaleA, scaleB;
    float offAX, offAY, offAZ, offBX, offBY, offBZ;

    speed = config->speed;
    DRAW_GetRenderContext__Fb(0);
    camera = &g_cam_worldMat;
    tex = self->material >> 20;
    TEXMGR_GetWidth__FUi(tex);
    TEXMGR_GetHeight__FUi(tex);

    for (block = self->blocks; block != 0; block = block->next) {
        Bolt *bolt = block->bolts;
        Bolt *last = bolt + block->count;

        for (; bolt != last; bolt++) {
            float age = bolt->age;
            float life = bolt->life;
            float tailTime = config->tailStart + config->tailRate * age;
            float posX = bolt->pos.x;
            float posY = bolt->pos.y;
            float posZ = bolt->pos.z;
            float dirX = bolt->dir.x;
            float dirY = bolt->dir.y;
            float dirZ = bolt->dir.z;
            float time, fade, dist, headX, headY, headZ;
            RibbonVertex vertices[6];

            if (age < life) {
                time = age;
                fade = 1.0f;
            } else {
                time = life;
                fade = Positive(1.0f - (age - time) * config->fadeRate);
            }
            dist = time * speed;
            headX = posX + dirX * dist;
            headY = posY + dirY * dist;
            headZ = posZ + dirZ * dist;
            {
                VEC3 pos;
                float size = config->flareSize * fade;

                SetVec3(&pos, headX, headY, headZ);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, self->material, size * 2.0f, size * 2.0f, config->flareColor, RandomRange(-3.1415927f, 3.1415927f), 0, 0.0f, 1.0f, 0.0f, 1.0f);
            }
            {
                float back = Positive(age - tailTime) * speed;
                float reach = time * speed;
                float grow = (reach - back) * config->stretch;
                float front = MinFloat(reach + grow, bolt->life * speed);
                float camX = camera->pos.x;
                float camY = camera->pos.y;
                float camZ = camera->pos.z;
                float tailWidth = config->tailWidth;
                float headWidth = config->headWidth;
                float a0x, a0y, a0z, a1x, a1y, a1z, b0x, b0y, b0z, b1x, b1y, b1z;
                RibbonVertex *end;
                float uEnd;
                unsigned int color, u1, u1Edge;

                back += grow;
                ax = posX + dirX * back;
                ay = posY + dirY * back;
                az = posZ + dirZ * back;
                bx = posX + dirX * front;
                by = posY + dirY * front;
                bz = posZ + dirZ * front;
                do {
                    eyeAX = ax - camX;
                    eyeAY = ay - camY;
                    eyeAZ = az - camZ;
                    sideAX = eyeAY * dirZ - eyeAZ * dirY;
                    sideAY = eyeAZ * dirX - eyeAX * dirZ;
                    sideAZ = eyeAX * dirY - eyeAY * dirX;
                    lenA = sideAX * sideAX + sideAY * sideAY + sideAZ * sideAZ;
                    if (lenA < 9.5367432e-07f) goto next;
                    eyeBX = bx - camX;
                    eyeBY = by - camY;
                    eyeBZ = bz - camZ;
                    sideBX = eyeBY * dirZ - eyeBZ * dirY;
                    sideBY = eyeBZ * dirX - eyeBX * dirZ;
                    sideBZ = eyeBX * dirY - eyeBY * dirX;
                    lenB = sideBX * sideBX + sideBY * sideBY + sideBZ * sideBZ;
                    if (lenB < 9.5367432e-07f) goto next;
                    scaleA = tailWidth * InvSqrt(lenA);
                    offAX = sideAX * scaleA;
                    offAY = sideAY * scaleA;
                    offAZ = sideAZ * scaleA;
                    scaleB = headWidth * InvSqrt(lenB);
                    offBX = sideBX * scaleB;
                    offBY = sideBY * scaleB;
                    offBZ = sideBZ * scaleB;
                    a0x = ax - offAX;
                    a0y = ay - offAY;
                    a0z = az - offAZ;
                    a1x = ax + offAX;
                    a1y = ay + offAY;
                    a1z = az + offAZ;
                    b0x = bx - offBX;
                    b0y = by - offBY;
                    b0z = bz - offBZ;
                    b1x = bx + offBX;
                    b1y = by + offBY;
                    b1z = bz + offBZ;
                } while (0);
                TO_TEXTURE(uEnd, 1.0f - fade);
                PUT_RIBBON();
            }
        next: ;
        }
    }
}
