/* FLASH_RefreshConfig__FP19FLASH_EmitterConfig -- 1584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Computes the derived rates and color ramps of a flash emitter config. The
 * second function ages the flash particles of a group, removes the dead ones and
 * draws the ones that are on screen with the ramped color.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
struct AglTexture;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct BinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
} BinMap;

typedef struct Scissor {
    unsigned short x, y, w, h;
} Scissor;

typedef struct StreamTxt {
    int id;                                 /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
} StreamTxt;

typedef struct StreamTable {
    const char **names;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} StreamTable;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1800];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[0xD7];                         /* +0x58 */
    AglTexture *mapHidden;                  /* +0x60 */
    AglTexture *mapReveal;                  /* +0x64 */
    unsigned char levelLoaded;              /* +0x68 */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x83 */
    unsigned char useHackColor;             /* +0x87 */
    unsigned char useHackMaterial;          /* +0x88 */
    unsigned char hackLayer;                /* +0x89 */
    unsigned char useHackLayer;             /* +0x8A */
    unsigned char vignette;                 /* +0x8B */
    Scissor scissor[8];                     /* +0x8C */
    unsigned char scissorOn;                /* +0xCC */
    unsigned char nScissor;                 /* +0xCD */
    unsigned short nScissored;              /* +0xCE */
    StreamTxt stream[2];                    /* +0xD0 */
    StreamTable streamTable[2];             /* +0xE0 */
    int wF0;
    AglTexture *hackInst[4];        /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef ParBlock PAR_Group;
extern unsigned int PAR_GetSystemMaterial__Fi(int index);

extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, int index, float u0, float v0, float u1, float v1);

extern float fabsf(float x);

static __inline__ void BeginDrop(float rate)
{
    DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void EndDrop(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    VEC3 axisX;                             /* 0x40 */
    int pad_4C;
    VEC3 axisY;                             /* 0x50 */
    int pad_5C;
    char pad_60[0x10];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    int pad_C8;
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} RenderContext;

static __inline__ float MaxFloat(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

typedef struct FLASH_EmitterConfig {
    float duration;                     /* 0x00 */
    float sizeStart;                    /* 0x04 */
    float sizeEnd;                      /* 0x08 */
    unsigned int colorStart;                /* 0x0C */
    unsigned int colorEnd;                  /* 0x10 */
    int f14;                            /* 0x14 */
    float hold;                         /* 0x18 */
    float rate;                         /* 0x1C */
    float size;                         /* 0x20 */
    float sizeRange;                    /* 0x24 */
    float red;                          /* 0x28 */
    float redRange;                     /* 0x2C */
    float green;                        /* 0x30 */
    float greenRange;                       /* 0x34 */
    float blue;                         /* 0x38 */
    float blueRange;                    /* 0x3C */
    float alphaRange;                       /* 0x40 */
    float fadeScale;                    /* 0x44 */
} FLASH_EmitterConfig;

typedef struct FlashParticle {
    float life;                         /* 0x00 */
    VEC3 pos;                           /* 0x04 */
    const FLASH_EmitterConfig *config;      /* 0x10 */
} FlashParticle;

void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config),
    *FLASH_UpdateAndDraw(void *data, int unused, PAR_Group *group, const RenderContext *context);

void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config)
{
    float rate, red0, green0, blue0, alpha0, red1, green1, blue1;

    rate = 1.0f / config->duration;
    red0 = config->colorStart & 0xFF;
    green0 = (config->colorStart >> 8) & 0xFF;
    blue0 = (config->colorStart >> 16) & 0xFF;
    alpha0 = (config->colorStart >> 24) & 0xFF;
    red1 = config->colorEnd & 0xFF;
    green1 = (config->colorEnd >> 8) & 0xFF;
    blue1 = (config->colorEnd >> 16) & 0xFF;
    config->size = config->sizeEnd;
    config->sizeRange = config->sizeStart - config->sizeEnd;
    config->red = red1;
    config->redRange = red0 - red1;
    config->green = green1;
    config->greenRange = green0 - green1;
    config->blue = blue1;
    config->blueRange = blue0 - blue1;
    config->alphaRange = alpha0 - 0.0f;
    config->fadeScale = 1.0f / MaxFloat(1.0f - config->hold * rate, 0.01f);
    config->rate = rate;
}

static void *FLASH_UpdateAndDraw(void *data, int unused, PAR_Group *group, const RenderContext *context)
{
    ParBlock *block;
    FlashParticle *p;
    FlashParticle *last;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    const Camera *camera;

    BeginDrop(90.0f);
    camera = context->camera;
    limitX = camera->limitX;
    limitY = camera->limitY;
    scaleX = camera->scaleX;
    scaleY = camera->scaleY;
    m00 = camera->m[0][0];
    m01 = camera->m[0][1];
    m03 = camera->m[0][3];
    m10 = camera->m[1][0];
    m11 = camera->m[1][1];
    m13 = camera->m[1][3];
    m20 = camera->m[2][0];
    m21 = camera->m[2][1];
    m23 = camera->m[2][3];
    m30 = camera->m[3][0];
    m31 = camera->m[3][1];
    m33 = camera->m[3][3];
    for (block = group->next; block != group; block = block->next) {
        p = (FlashParticle *)block->data + block->start;
        last = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const FLASH_EmitterConfig *config = p->config;
                float size, x, y, z, screenX, screenY, w, inv, half, dx, dy, level;
                float red, green, blue, alpha;
                unsigned int color;

                p->life = life - config->rate;
                size = config->size + config->sizeRange * life;
                x = p->pos.x;
                y = p->pos.y;
                z = p->pos.z;
                do {
                    screenX = x * m00 + y * m10 + z * m20 + m30;
                    screenY = x * m01 + y * m11 + z * m21 + m31;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    dx = screenX * inv;
                    dy = screenY * inv;
                    half = size * inv;
                    dx = fabsf(dx);
                    dy = fabsf(dy);
                    dx -= scaleX * half;
                    dy -= scaleY * half;
                    if (limitX < dx || limitY < dy) {
                        goto next;
                    }
                } while (0);
                level = MinFloat(config->fadeScale * life, 1.0f);
                red = config->red + config->redRange * level;
                green = config->green + config->greenRange * level;
                blue = config->blue + config->blueRange * level;
                alpha = config->alphaRange * level;
                color = (int)alpha << 24;
                color |= (int)blue << 16;
                color |= (int)green << 8;
                color |= (int)red;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &p->pos,
                    PAR_GetSystemMaterial__Fi(group->material), size, size, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
            next:
                p++;
            }
        } while (p != last);
        block->count = last - ((FlashParticle *)block->data + block->start);
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
