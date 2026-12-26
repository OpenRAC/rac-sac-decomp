/* BOLTACTOR_ActorAnimate__FP12ACTOR_Troupe -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures the distance of every bolt to the camera, and draws the glow of each bolt that is
 * within 30 units: a row of cards that starts on the bolt and goes along its third axis. From
 * 20 units on the cards become smaller.
 *
 * As in the retail code, the size of the texture and the render context are asked for but not
 * used, and the position of the camera is copied through two vectors on the stack.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct RenderTarget {
    char pad_000[0x170];
    VEC3 cameraPos;                         /* 0x170 */
} RenderTarget;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    RenderTarget *target;                   /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;                   /* 0x00 */
} McpGlobalsRef;

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct DRAW_Card DRAW_Card;

typedef struct Vertex {
    int words[4];
} Vertex;

typedef struct BoltActor {
    char pad_00[0x16];
    unsigned short kind;                    /* 0x16 */
    VEC3 axis[3];                           /* 0x18 */
    VEC3 pos;                               /* 0x3C */
    float distance;                         /* 0x48 */
    char pad_4C[0x50];
} BoltActor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    BoltActor *actors;                      /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
} ACTOR_Troupe;

typedef struct BoltKind {
    char pad_00[0x14];
    unsigned int cards;                     /* 0x14 */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float sizeStep;                         /* 0x20 */
    float offset;                           /* 0x24 */
    float offsetStep;                       /* 0x28 */
} BoltKind;

typedef struct Material {
    unsigned int value;                     /* 0x00 */
} Material;

extern "C" {
extern McpGlobalsRef g_pMcpGlobals;
extern int g_ParticleTextureHandles[];
extern const BoltKind D_L01_002AAAA8[];
extern Material D_L01_003AAD50;

extern float sqrtf(float x);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern void DRAW_AlignVertexBuffer__F15DRAW_VertFormat(int format);
extern Vertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);
extern DRAW_Card *DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

#define VEC3_COPY(d, s) { \
    VEC3 *_d = (d); \
    const VEC3 *_s = (s); \
    _d->x = _s->x; \
    _d->y = _s->y; \
    _d->z = _s->z; \
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(float x, float y, float z)
{
    return Sqrt(x * x + y * y + z * z);
}

void BOLTACTOR_ActorAnimate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    VEC3 viewPos;
    int width, height;
    unsigned int plain;
    unsigned int material;
    Vertex *start;
    Vertex *end;
    float cameraX, cameraY, cameraZ;
    ACTOR_Block *block;
    int count;

    DRAW_GetTextureSize__FPiT0i(&width, &height, g_ParticleTextureHandles[187]);
    plain = D_L01_003AAD50.value;
    DRAW_AlignVertexBuffer__F15DRAW_VertFormat(plain >> 14 & 15);
    start = DRAW_GetVertexBuffer__Fv();
    end = start + (DRAW_GetVertexBufferSpace__Fv() >> 4);
    DRAW_GetRenderContext__Fb(0);
    {
        VEC3 pos;

        VEC3_COPY(&pos, &g_pMcpGlobals.instance->target->cameraPos)
        viewPos = pos;
        cameraX = viewPos.x;
        cameraY = viewPos.y;
        cameraZ = viewPos.z;
    }
    material = DRAW_SetMaterialTexHandle__FUii(plain, g_ParticleTextureHandles[187]);
    for (block = troupe->blocks; block != 0; block = block->next) {
        BoltActor *actor = block->actors;
        BoltActor *last = actor + block->count;

        do {
            const BoltKind *kind = &D_L01_002AAAA8[actor->kind];
            float x = actor->pos.x;
            float y = actor->pos.y;
            float z = actor->pos.z;
            float distance = Length(cameraX - x, cameraY - y, cameraZ - z);

            actor->distance = distance;
            if (!(distance > 30.0f)) {
                unsigned int cards = kind->cards;
                float size, sizeStep, offset, offsetStep;
                unsigned int color;
                float stepX, stepY, stepZ;

                if (end - start < cards * 2) {
                    break;
                }
                sizeStep = kind->sizeStep;
                size = kind->size;
                if (distance > 20.0f) {
                    float scale = 1.0f - (distance - 20.0f) * 0.1f;

                    sizeStep *= scale;
                    size *= scale;
                }
                offsetStep = kind->offsetStep;
                color = kind->color;
                offset = kind->offset;
                stepX = actor->axis[2].x;
                stepY = actor->axis[2].y;
                stepZ = actor->axis[2].z;
                for (;;) {
                    VEC3 pos;

                    pos.x = x + stepX * offset;
                    pos.y = y + stepY * offset;
                    pos.z = z + stepZ * offset;
                    DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, material, size, size, color, 0,
                        0.0f, 1.0f, 0.0f, 1.0f);
                    if (--cards == 0) {
                        break;
                    }
                    size += sizeStep;
                    offset += offsetStep;
                }
            }
        } while (++actor != last);
    }
    count = start - DRAW_GetVertexBuffer__Fv();
    if (count != 0) {
        DRAW_PushMesh__FiUii(count, DRAW_SetMaterialTexHandle__FUii(D_L01_003AAD50.value, g_ParticleTextureHandles[187]), 0);
    }
}

} /* extern "C" */
