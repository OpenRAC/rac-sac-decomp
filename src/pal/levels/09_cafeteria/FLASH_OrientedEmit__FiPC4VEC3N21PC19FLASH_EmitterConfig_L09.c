/* FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig -- 1328 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one oriented flash at a position, pushed along its normal and turned
 * at random around it. The second function ages the simple flashes that stick to
 * the view weapon and writes one screen sprite for each visible one.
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
extern float fabsf(float x);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

typedef struct OrientedFlash {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 axisX;                             /* 0x10 */
    VEC3 axisY;                             /* 0x1C */
    VEC3 offset;                            /* 0x28 */
    const FLASH_EmitterConfig *config;      /* 0x34 */
} OrientedFlash;

typedef struct ScreenFlash {
    float life;                             /* 0x00 */
    const FLASH_EmitterConfig *config;      /* 0x04 */
    int f8;                                 /* 0x08 */
    int fC;                                 /* 0x0C */
} ScreenFlash;

typedef struct SpriteCorner {
    unsigned int material;                  /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, pad;                     /* 0x08 */
} SpriteCorner;

typedef struct SpriteContext {
    const Camera *camera;                   /* 0x00 */
    unsigned int material;                  /* 0x04 */
} SpriteContext;

extern OrientedFlash *PAR_Emit__FPiii(int *count, int index, int wanted);
extern void MU_RandRotateBasis__FP4VEC3T0PC4VEC3(VEC3 *outX, VEC3 *outY, const VEC3 *normal);
extern float g_cam_worldMat[4][4];

void FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(int index, const VEC3 *pos, const VEC3 *axis,
    const VEC3 *normal, const FLASH_EmitterConfig *config);
static void *FLASH_WriteSprites(SpriteCorner *out, int limit, PAR_Group *group, const SpriteContext *context);

void FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(int index, const VEC3 *pos, const VEC3 *axis,
    const VEC3 *normal, const FLASH_EmitterConfig *config)
{
    int count;
    OrientedFlash *p = PAR_Emit__FPiii(&count, index, 1);

    if (count != 0) {
        float distance = -config->duration;
        float x = distance * normal->x;
        float y = distance * normal->y;
        float z = distance * normal->z;
        float posX = pos->x - x;
        float posY = pos->y - y;
        float posZ = pos->z - z;

        p->life = 1.0f;
        SetVec3(&p->pos, posX, posY, posZ);
        MU_RandRotateBasis__FP4VEC3T0PC4VEC3(&p->axisX, &p->axisY, axis);
        SetVec3(&p->offset, x, y, z);
        p->config = config;
    }
}

static void *FLASH_WriteSprites(SpriteCorner *out, int limit, PAR_Group *group, const SpriteContext *context)
{
    ParBlock *block;
    SpriteCorner *corner = out;
    SpriteCorner *end = out + limit;
    unsigned int material;
    float centerX, centerY, limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    const Camera *camera;
    VEC3 pos;
    const VEC3 *right, *forward, *eye;

    _14DrawObjManager$s_singletonInstance.instance->vignette = 1;
    right = (const VEC3 *)g_cam_worldMat[0];
    forward = (const VEC3 *)g_cam_worldMat[2];
    eye = (const VEC3 *)g_cam_worldMat[3];
    pos.x = eye->x + forward->x * 0.2f;
    pos.y = eye->y + forward->y * 0.2f;
    pos.z = eye->z + forward->z * 0.2f;
    pos.x += right->x * -0.6f;
    pos.y += right->y * -0.6f;
    pos.z += right->z * -0.6f;
    camera = context->camera;
    material = context->material;
    centerX = camera->centerX;
    centerY = camera->centerY;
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
        ScreenFlash *p;
        ScreenFlash *last;
        int room = end - corner;

        if (room < block->count * 2) {
            block->count = room / 2;
            if (block->count == 0) {
                continue;
            }
        }
        p = (ScreenFlash *)block->data + block->start;
        last = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const FLASH_EmitterConfig *config = p->config;
                float viewX, viewY, viewZ, x, y, w, inv;
                float size, half, halfX, halfY, offsetX, offsetY, screenX, screenY, dx, dy;
                float level, red, green, blue, alpha;
                int left, top, right, bottom;
                unsigned int color;

                p->life = life - config->rate;
                size = config->size + config->sizeRange * life;
                viewX = pos.x;
                viewY = pos.y;
                viewZ = pos.z;
                do {
                    x = viewX * m00 + viewY * m10 + viewZ * m20 + m30;
                    y = viewX * m01 + viewY * m11 + viewZ * m21 + m31;
                    w = viewX * m03 + viewY * m13 + viewZ * m23 + m33;
                    if (w < 0.0f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    offsetX = x * inv;
                    offsetY = y * inv;
                    half = size * inv;
                    halfX = scaleX * half;
                    halfY = scaleY * half;
                    dx = fabsf(offsetX) - halfX;
                    dy = fabsf(offsetY) - halfY;
                    screenX = centerX + offsetX;
                    screenY = centerY + offsetY;
                    left = screenX - halfX;
                    top = screenY - halfY;
                    right = screenX + halfX;
                    bottom = screenY + halfY;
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
                /* Two opposite corners; only the second one names the material. */
                do {
                    SpriteCorner *first = corner;
                    SpriteCorner *second = corner + 1;

                    do {
                        first->material = 0;
                    } while (0);
                    first->x = left;
                    first->y = top;
                    first->z = -1;
                    first->color = color;
                    do {
                        second->material = material;
                    } while (0);
                    do {
                        second->color = color;
                        second->x = right;
                        second->y = bottom;
                        second->z = -1;
                    } while (0);
                } while (0);
                corner += 2;
            next:
                p++;
            }
        } while (p != last);
        block->count = last - ((ScreenFlash *)block->data + block->start);
    }
    _14DrawObjManager$s_singletonInstance.instance->vignette = 0;
    return (void *)(corner - out);
}
