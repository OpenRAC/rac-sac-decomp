/* OperaLaserQwark_DrawLaserBursts__FPC18DRAW_RenderContextPv -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the bursts at both ends of the opera laser and tints the whole screen
 * by the strength of the shot.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RENDEREFFECT_Color__FUi_L01.c.
 */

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

static __inline__ DrawObj *GetLast2D(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

typedef struct ScreenVert {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, w;                       /* 0x08 */
} ScreenVert;

extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LaserQwarkState {
    char pad_000[0x138];
    VEC3 burstPosA;                         /* 0x138 */
    VEC3 burstPosB;                         /* 0x144 */
} LaserQwarkState;

typedef struct Moby {
    char pad_00[0x58];
    LaserQwarkState *state;                 /* 0x58 */
    char pad_5C[0x14];
    float glow;                             /* 0x70 */
} Moby;

struct DRAW_RenderContext;
typedef struct SecurityLaserEndBurstConfig SecurityLaserEndBurstConfig;

extern int g_ParticleTextureHandles[];
extern const SecurityLaserEndBurstConfig D_L18_0024CCF0;
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi(const struct DRAW_RenderContext *context, const VEC3 *pos, const SecurityLaserEndBurstConfig *config, unsigned int material);

void OperaLaserQwark_DrawLaserBursts__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg)
{
    Moby *self = arg;
    LaserQwarkState *state = self->state;
    unsigned int burstMaterial;
    unsigned int material;
    ScreenVert *vert;

    burstMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, g_ParticleTextureHandles[259], 0, 1, 1, 1, 0, 2, 10, 0);
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi(context, &state->burstPosA, &D_L18_0024CCF0, burstMaterial);
    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi(context, &state->burstPosB, &D_L18_0024CCF0, burstMaterial);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, g_ParticleTextureHandles[318], 0, 0, 1, 1, 0, 4, 10, 2);
    vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, material, 0);
    if (vert != 0) {
        int width;
        int height;
        int uv;
        unsigned int color;

        DRAW_GetTextureSize__FPiT0i(&width, &height, material >> 20);
        uv = width | height << 16;
        color = MU_LerpColor__FUiUif(0, 0x33999900, self->glow);
        do {
            vert[0].uv = 0;
            vert[0].x = 0;
            vert[0].y = 0;
            vert[0].z = -1;
            vert[0].color = color;
        } while (0);
        do {
            ScreenVert *corner = vert + 1;

            corner->uv = uv;
            corner->color = color;
            corner->x = 480;
            corner->y = 272;
            corner->z = -1;
        } while (0);
        GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
    }
}
