/* AnimeWoosh_DrawBG__Fv -- 916 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the background of the woosh effect: one quad over the whole screen whose picture scrolls
 * sideways. The second function draws the mobies that stay visible in front of that background, each
 * with its own colors and with the lights around it.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y; } AVec2;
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
    DrawVert vert[0x1400];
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

typedef struct ScreenVert {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, w;                       /* 0x08 */
} ScreenVert;

/* How a woosh looks. */
typedef struct AnimeWooshConfig {
    u32 material;                           /* 0x00 */
    u32 color;                              /* 0x04 */
    unsigned short depth;                   /* 0x08 */
    char pad_0A[6];
    u32 width;                              /* 0x10 */
    int height;                             /* 0x14 */
    float repeat;                           /* 0x18 */
} AnimeWooshConfig;

typedef struct AnimeWooshState {
    const AnimeWooshConfig *config;         /* 0x00 */
    int mode;                               /* 0x04 */
    int moveStyle;                          /* 0x08 */
    float strength;                         /* 0x0C */
    float f10;                              /* 0x10 */
    float f14;                              /* 0x14 */
    int scroll;                             /* 0x18 */
} AnimeWooshState;

typedef struct AnimPose {
    char pad_00[0x14];
    unsigned char b14;                      /* 0x14 */
} AnimPose;

typedef struct UberBOG {
    u32 ambientColor;                       /* 0x00 */
} UberBOG;

typedef struct DrawMoby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[2];
    unsigned char b47;                      /* 0x47 */
    AnimPose *pose;                         /* 0x48 */
    char pad_4C[4];
    u32 *bones;                             /* 0x50 */
    char pad_54[0x10];
    u32 flags;                              /* 0x64 */
    u32 ambient;                            /* 0x68 */
    u32 color;                              /* 0x6C */
    char pad_70[4];
    unsigned short drawFlags;               /* 0x74 */
    char pad_76[2];
    unsigned char blendA;                   /* 0x78 */
    unsigned char blendB;                   /* 0x79 */
} DrawMoby;

extern AnimeWooshState D_L07_0039F230;
extern DrawMoby *D_L07_003A0830[4];
extern u32 D_L07_0025C558;
extern UberBOG *G_UberBOG;
extern u32 g_CurrentAmbientColor;
extern u32 g_CurrentDynamicColor;
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern void LIGHT_SetAmbient__FUi(u32 color);
extern void LIGHT_SubmitAllButDirectionalLightsNearPoint__FPC4VEC3UiUi(const VEC3 *point, u32 count, u32 ambient);
extern void LIGHT_SubmitAllLightsNearPoint__FPC4VEC3UiUi(const VEC3 *point, u32 count, u32 ambient);
extern int LIGHT_AllocAllLightsNearPoint__FPC4VEC3UiUi(const VEC3 *point, u32 count, u32 ambient);

extern void SKIN_DrawMesh__FP10ApeGeomDefPUiUiUibiff(void *geom, u32 *bones, u32 a, u32 visibility, int b, int c,
    float blendA, float blendB);

extern void GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(MATRIX4 *matrix, void *geom, u32 a,
    u32 visibility, int b, int c);

extern unsigned char EngineConfig_RenderTieMeshes__Fv(void);
extern void EngineConfig_EnableRenderTieMeshes__Fb(int enable);

void AnimeWoosh_DrawBG__Fv(void)
{
    const AnimeWooshConfig *config = D_L07_0039F230.config;
    ScreenVert *vert;
    ScreenVert *corner;
    u32 color;
    u32 uv;

    if (config) {
        color = config->color;
        vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, config->material, 0);
        if (vert) {
            uv = (u32)((float)D_L07_0039F230.scroll + (float)config->width * config->repeat) | config->height << 16;
            do {
                vert->uv = D_L07_0039F230.scroll;
                vert->x = 0;
                vert->y = 0;
                vert->z = config->depth;
                vert->color = color;
            } while (0);
            do {
                do {
                    corner = vert + 1;
                    corner->uv = uv;
                    corner->color = color;
                    corner->x = 480;
                    corner->y = 272;
                    corner->z = config->depth;
                } while (0);
            } while (0);
            GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
        }
    }
}

/* KEEP */
static void F_drawMobies(void)
{
    u32 i;
    u32 drawn = 0;

    LIGHT_SetAmbient__FUi(G_UberBOG->ambientColor);
    for (i = 0; i < 4; i++) {
        DrawMoby *moby = D_L07_003A0830[i];

        if (moby && (moby->flags & 1)) {
            if (moby->pose) {
                if (moby->flags & 0x40)
                    g_CurrentAmbientColor = moby->ambient;
                else
                    g_CurrentAmbientColor = 0xFFFFFFFF;
                if (moby->type->id == 0x9B5CFBD6)
                    g_CurrentDynamicColor = 0xFF009900;
                else
                    g_CurrentDynamicColor = moby->color;
                if (moby->flags & 0x400000)
                    LIGHT_SubmitAllButDirectionalLightsNearPoint__FPC4VEC3UiUi(POS(moby), 2, G_UberBOG->ambientColor);
                else
                    LIGHT_SubmitAllLightsNearPoint__FPC4VEC3UiUi(POS(moby), 2, G_UberBOG->ambientColor);
                SKIN_DrawMesh__FP10ApeGeomDefPUiUiUibiff((void *)moby->type->forms[moby->form].hasBounds, moby->bones,
                    moby->pose->b14, moby->drawFlags, 1, moby->b47, moby->blendA * (1.0f / 256.0f),
                    moby->blendB * (1.0f / 256.0f));
            } else {
                unsigned char hidden = EngineConfig_RenderTieMeshes__Fv() ^ 1;

                if (hidden)
                    EngineConfig_EnableRenderTieMeshes__Fb(1);
                LIGHT_AllocAllLightsNearPoint__FPC4VEC3UiUi(POS(moby), 2, 0xFFFFFFFF);
                GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(&moby->matrix,
                    (void *)moby->type->forms[moby->form].hasBounds, 0, (unsigned short)~moby->drawFlags, 1, 0);
                if (hidden)
                    EngineConfig_EnableRenderTieMeshes__Fb(0);
            }
            drawn++;
            if (drawn >= D_L07_0025C558)
                break;
        }
    }
}
