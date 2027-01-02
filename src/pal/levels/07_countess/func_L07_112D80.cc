/* func_L07_112D80 -- 1900 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the "anime" background of the level on by one frame, a scrolling picture behind
 * flying lines and up to four characters.
 *
 * While the picture fades in or out, the transparencies of the picture and of the lines
 * follow the fade along a smooth step. The meshes of the level are switched off when the
 * picture is complete, and the effect stops when it is gone. The picture is one sprite as
 * large as the screen, scrolled by its texture coordinates. The 200 lines move down, to
 * the right, or down and to the left; a line that has left the screen starts again. The
 * lines and the characters are drawn later by two callbacks. The characters that are in
 * use get a special material, whose mode depends on whether the picture fades out.
 *
 * C++ source: the small functions take their limits and steps by constant reference. The
 * retail code shows it in the smooth step, whose low end is stored on the stack and read
 * back from there.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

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

extern "C" DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

static inline DrawObj *GetLast2D(DrawObjManager *mgr)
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
    char pad_0A[2];
    int scrollSpeed;                        /* 0x0C */
    u32 width;                              /* 0x10 */
    int height;                             /* 0x14 */
    float repeat;                           /* 0x18 */
    int lineLayer;                          /* 0x1C */
    APERGBA lineColorFrom;                  /* 0x20 */
    APERGBA lineColorTo;                    /* 0x24 */
    int minSpeed;                           /* 0x28 */
    int maxSpeed;                           /* 0x2C */
    float colorStep;                        /* 0x30 */
    float fadeInStep;                       /* 0x34 */
    float fadeOutStep;                      /* 0x38 */
    int mobyLayer;                          /* 0x3C */
} AnimeWooshConfig;

typedef struct AnimeWooshState {
    const AnimeWooshConfig *config;         /* 0x00 */
    int phase;                              /* 0x04 */
    int moveStyle;                          /* 0x08 */
    float fade;                             /* 0x0C */
    u32 alpha;                              /* 0x10 */
    u32 lineAlpha;                          /* 0x14 */
    int scroll;                             /* 0x18 */
} AnimeWooshState;

typedef struct WooshPoint {
    short x, y, z;                          /* 0x00 */
} WooshPoint;

typedef struct WooshLine {
    WooshPoint start;                       /* 0x00 */
    WooshPoint end;                         /* 0x06 */
} WooshLine;

typedef struct WooshLineMotion {
    int speed;                              /* 0x00 */
    u32 colorFrom;                          /* 0x04 */
    u32 colorTo;                            /* 0x08 */
    float colorTime;                        /* 0x0C */
} WooshLineMotion;

extern "C" {
extern AnimeWooshState D_L07_0039F230;
extern WooshLine D_L07_0039F250[200];
extern WooshLineMotion D_L07_0039FBB0[200];
extern Moby *D_L07_003A0830[4];
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);
extern void EngineConfig_EnableRenderShrubMeshes__Fb(int enable);
extern void EngineConfig_EnableRenderStaticMeshes__Fb(int enable);
extern void EngineConfig_EnableRenderTieMeshes__Fb(int enable);
extern void AnimeWoosh_Stop__Fb(int fade);
extern void func_L07_1134F0(WooshLine *line, WooshLineMotion *motion);
extern void func_L07_1137A8(int layer, void *arg);
extern void func_L07_113AC8(int layer, void *arg);
void func_L07_112D80(void);
}

/* Smooth step between two values. */
static inline u32 Ease(const u32 &from, const u32 &to, float t)
{
    float t2;
    float s;

    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return to;
    t2 = t * t;
    s = t2 * -2.0f * t + t2 * 3.0f;
    return (u32)((float)(to - from) * s) + from;
}

/* Brings the scroll position back between the low limit and the width of the picture,
 * by one width at most. */
static inline void WrapScroll(int &scroll, const int &low, const u32 &width)
{
    if (scroll < low)
        scroll = width + scroll;
    else if (scroll > (int)width)
        scroll = scroll - width;
}

static inline void MoveDown(WooshLine &line, const int &step)
{
    line.start.y += step;
    line.end.y += step;
}

static inline void MoveRight(WooshLine &line, const int &step)
{
    line.start.x += step;
    line.end.x += step;
}

static inline void MoveDownLeft(WooshLine &line, const u32 &step)
{
    line.start.x -= step;
    line.end.x -= step;
    line.start.y += step;
    line.end.y += step;
}

void func_L07_112D80(void)
{
    const AnimeWooshConfig *config = D_L07_0039F230.config;
    int moveStyle;
    ScreenVert *vert;
    ScreenVert *corner;
    u32 color;
    u32 uv;
    u32 i;
    WooshLineMotion *motion;

    if (config) {
        moveStyle = D_L07_0039F230.moveStyle;
        vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, config->material, 0);
        color = config->color;
        if (D_L07_0039F230.phase == 0) {
            D_L07_0039F230.fade += config->fadeInStep;
            if (D_L07_0039F230.fade > 1.0f)
                D_L07_0039F230.fade = 1.0f;
            D_L07_0039F230.alpha = Ease(0, 255, D_L07_0039F230.fade);
            D_L07_0039F230.lineAlpha = Ease(0, (*(const u32 *)&config->lineColorFrom >> 24) & 0xFF, D_L07_0039F230.fade);
            color = (color & 0xFFFFFF) | (D_L07_0039F230.alpha << 24);
            if (D_L07_0039F230.fade >= 1.0f) {
                D_L07_0039F230.phase = 1;
                EngineConfig_EnableRenderShrubMeshes__Fb(0);
                EngineConfig_EnableRenderStaticMeshes__Fb(0);
                EngineConfig_EnableRenderTieMeshes__Fb(0);
            }
        } else if (D_L07_0039F230.phase == 2) {
            D_L07_0039F230.fade -= config->fadeOutStep;
            if (D_L07_0039F230.fade < 0.0f)
                D_L07_0039F230.fade = 0.0f;
            D_L07_0039F230.alpha = Ease(0, 255, D_L07_0039F230.fade);
            D_L07_0039F230.lineAlpha = Ease(0, (*(const u32 *)&config->lineColorFrom >> 24) & 0xFF, D_L07_0039F230.fade);
            color = (color & 0xFFFFFF) | (D_L07_0039F230.alpha << 24);
            if (D_L07_0039F230.fade <= 0.0f) {
                AnimeWoosh_Stop__Fb(0);
                return;
            }
        }
        if (vert) {
            D_L07_0039F230.scroll -= config->scrollSpeed;
            WrapScroll(D_L07_0039F230.scroll, 0, config->width);
            uv = (u32)((float)D_L07_0039F230.scroll + (float)config->width * config->repeat) | config->height << 16;
            do {
                vert->uv = D_L07_0039F230.scroll;
                vert->x = 0;
                vert->y = 0;
                vert->z = config->depth;
                vert->color = color;
                do {
                    corner = vert + 1;
                    corner->uv = uv;
                    corner->color = color;
                    corner->x = 480;
                    corner->y = 272;
                    corner->z = config->depth;
                } while (0);
            } while (0);
            GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->layer = 0x1C;
            GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
        }
        motion = D_L07_0039FBB0;
        for (i = 0; i < 200; i++, motion++) {
            WooshLine *line = &D_L07_0039F250[i];

            if (moveStyle == 0) {
                MoveDown(*line, motion->speed);
                if (line->start.y > 272)
                    func_L07_1134F0(line, motion);
            } else if (moveStyle == 1) {
                MoveRight(*line, motion->speed);
                if (line->start.x > 480)
                    func_L07_1134F0(line, motion);
            } else if (moveStyle == 2) {
                MoveDownLeft(*line, (u32)((float)motion->speed * 0.5f));
                if (line->end.x < 0 || line->end.y > 272)
                    func_L07_1134F0(line, motion);
            }
        }
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(config->lineLayer, func_L07_1137A8, 0);
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(config->mobyLayer, func_L07_113AC8, 0);
        for (i = 0; i < 4; i++) {
            Moby *moby = D_L07_003A0830[i];

            if (moby && (moby->flags & 1)) {
                moby->flags |= 0x20;
                moby->flags |= 0x40000;
                _14DrawObjManager$s_singletonInstance.instance->hackInst[i] = (AglTexture *)moby->object;
                {
                    int mode = 3;

                    if (D_L07_0039F230.phase == 2)
                        mode = 1;
                    _14DrawObjManager$s_singletonInstance.instance->hackMode = mode;
                }
            } else {
                _14DrawObjManager$s_singletonInstance.instance->hackInst[i] = 0;
            }
        }
    }
}
