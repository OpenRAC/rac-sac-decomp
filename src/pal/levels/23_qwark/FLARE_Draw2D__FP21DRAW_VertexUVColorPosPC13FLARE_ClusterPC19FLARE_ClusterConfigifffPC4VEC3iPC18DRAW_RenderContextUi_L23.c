/* FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi -- 2748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the cards of a flare cluster as rotated 2D cards. Each card is moved a little
 * more along the view direction than the previous one, and the hidden ones are skipped.
 * The second function moves, fades and draws the particles of the system declared next in the module.
 * Adapted from rac-sac-decomp src/levels/29_base/GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff_L29.c.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

typedef struct { unsigned char c[4]; } APERGBA;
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
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1000];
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
    int fontTex[2];                         /* +0x58 */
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

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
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

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    unsigned int pos[2];                    /* 0x08 */
} DRAW_VertexUVColorPos;

/* The state of one card of a flare. */
typedef struct FLARE_Card {
    float cosA, sinA;                       /* 0x00 */
    float size;                             /* 0x08 */
    float unk_0C;                           /* 0x0C */
} FLARE_Card;

typedef struct FLARE_Cluster {
    float size;                             /* 0x00 */
    char pad_04[0xC];
    FLARE_Card cards[1];                    /* 0x10 */
} FLARE_Cluster;

typedef struct FLARE_CardConfig {
    char pad_00[0x18];
    float size;                             /* 0x18 */
    unsigned int uv0;                       /* 0x1C */
    char pad_20[8];
    unsigned int uv1;                       /* 0x28 */
    unsigned int color;                     /* 0x2C */
    char pad_30[0x10];
} FLARE_CardConfig;

typedef struct FLARE_ClusterConfig {
    float size;                             /* 0x00 */
    float spacing;                          /* 0x04 */
    char pad_08[0x10];
    FLARE_CardConfig cards[1];              /* 0x18 */
} FLARE_ClusterConfig;

extern MATRIX4 g_cam_worldMat;
extern float fabsf(float x);
extern unsigned int TEXMGR_GetWidth__FUi(unsigned int texture);
extern unsigned int TEXMGR_GetHeight__FUi(unsigned int texture);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* The view values that the card loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]

/* Projects a rotated card on the screen; jumps to the label when the card is behind the camera or off the screen.
   The extents are the cosine and the sine of the card times its proportions. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosX, sinX, sinY, cosY, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY, sinH, cosH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - fabsf(cosX * halfW) - fabsf(sinX * halfW); \
        sinH = sinY * halfH; \
        cosH = cosY * halfH; \
        nearY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

/* The fields of a material number. */
typedef struct DRAW_MaterialBits {
    unsigned int unk_00 : 20;
    unsigned int texture : 12;
} DRAW_MaterialBits;

DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int cards, float size, float stretchX, float stretchY, const VEC3 *pos, int depth, const DRAW_RenderContext *render, unsigned int material)
{
    const DRAW_MaterialBits *bits = (const DRAW_MaterialBits *)&material;
    const MATRIX4 *camera = &g_cam_worldMat;
    float clusterSize = size * (config->size + cluster->size);
    float spacing = -clusterSize * config->spacing;
    float stepX = spacing * camera->m[2][0];
    float stepY = spacing * camera->m[2][1];
    float stepZ = spacing * camera->m[2][2];
    const FLARE_Card *card = cluster->cards;
    const FLARE_Card *end = card + cards;
    const FLARE_CardConfig *cardConfig = config->cards;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    float posX, posY, posZ;

    LOAD_VIEW(render);
    posX = pos->x;
    posY = pos->y;
    posZ = pos->z;
    do {
        float cosA = card->cosA;
        float sinA = card->sinA;
        float half = clusterSize * (cardConfig->size + card->size);
        float cosX = cosA * stretchX;
        float sinY = sinA * stretchY;
        float sinX = sinA * stretchX;
        float cosY = cosA * stretchY;

        SKIP_HIDDEN_CARD(posX, posY, posZ, cosX, sinX, sinY, cosY, half, next);
        {
            VEC3 center;
            unsigned int uv0 = cardConfig->uv0;
            unsigned int uv1 = cardConfig->uv1;
            unsigned int color = cardConfig->color;

            center.x = posX;
            center.y = posY;
            center.z = posZ;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &center, material, half, half, color, cosA, sinA, 0,
                (float)(uv0 & 0xFFFF) / (float)TEXMGR_GetWidth__FUi(bits->texture),
                (float)(uv1 & 0xFFFF) / (float)TEXMGR_GetWidth__FUi(bits->texture),
                (float)((uv0 >> 16) & 0xFFFF) / (float)TEXMGR_GetHeight__FUi(bits->texture),
                (float)((uv1 >> 16) & 0xFFFF) / (float)TEXMGR_GetHeight__FUi(bits->texture));
        }
    next:
        posX += stepX;
        posY += stepY;
        posZ += stepZ;
        card++;
        cardConfig++;
    } while (card != end);
    return vertices;
}

/* Lets the manager drop some of the draw objects while a system is drawn. */
static __inline__ void StartDropping(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void StopDropping(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

static __inline__ unsigned int WithAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

typedef struct EmberConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
} EmberConfig;

typedef struct EmberParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const EmberConfig *config;              /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
    unsigned int color;                     /* 0x34 */
} EmberParticle;

static int func_L23_0F4018(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    unsigned int width;
    unsigned int height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    StartDropping(_14DrawObjManager$s_singletonInstance.instance, 80.0f);
    render = context->render;
    width = context->width;
    height = context->height;
    LOAD_VIEW(render);
    for (node = group->next; node != group; node = node->next) {
        EmberParticle *p = (EmberParticle *)node->data + node->first;
        EmberParticle *end = p + node->count;

        do {
            const EmberConfig *config = p->config;
            float life = p->life - p->decay;
            float cosA, sinA, c, s, cs, ss, size;
            float posX, posY, posZ;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            posX = p->pos.x + p->velocity.x;
            posY = p->pos.y + p->velocity.y;
            posZ = p->pos.z + p->velocity.z;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            size = life * config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(posX, posY, posZ, cosA, sinA, sinA, cosA, size, next);
            {
                unsigned int color = WithAlpha(p->color, (int)((float)((p->color >> 24) & 0xFFu) * life));

                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &p->pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, color, p->cosA, p->sinA, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - ((EmberParticle *)node->data + node->first);
    }
    StopDropping(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
