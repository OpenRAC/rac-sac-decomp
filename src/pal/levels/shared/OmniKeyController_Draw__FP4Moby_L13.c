/* OmniKeyController_Draw__FP4Moby -- 1784 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the tile minigame of the OmniKey: background, warning light, the
 * prongs with the tiles they hold, the tile stacks and their particles, and the
 * result or tutorial message.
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

typedef struct OmniKeyTile {
    int kind;                               /* 0x00 */
    float x;                                /* 0x04 */
    char pad_08[0x10];
} OmniKeyTile;

typedef struct OmniKeyProng {
    OmniKeyTile tile;                       /* 0x00 */
    OmniKeyTile extraTile;                  /* 0x18 */
    int state;                              /* 0x30 */
    char pad_34[0x10];
    int height;                             /* 0x44 */
    unsigned char hasExtraTile;             /* 0x48 */
} OmniKeyProng;

typedef struct OmniKeyStack {
    int height;                             /* 0x00 */
    int count;                              /* 0x04 */
    OmniKeyTile tiles[9];                   /* 0x08 */
    int pad_E0;
} OmniKeyStack;

typedef struct OmniKeyData {
    int column;                             /* 0x000 */
    int pad_004;
    OmniKeyProng prongs[9];                 /* 0x008 */
    int pad_2B4;
    OmniKeyStack stacks[9];                 /* 0x2B8 */
    unsigned char warnLeft;                 /* 0xABC */
    unsigned char warnRight;                /* 0xABD */
    char pad_ABE[0x16];
    int warnTime;                           /* 0xAD4 */
    int spacing;                            /* 0xAD8 */
    char pad_ADC[0x19];
    unsigned char tutorial;                 /* 0xAF5 */
    char pad_AF6[2];
    float slide;                            /* 0xAF8 */
} OmniKeyData;

typedef struct OmniKeyParams {
    int nStacks;                            /* 0x00 */
    int nProngs;                            /* 0x04 */
} OmniKeyParams;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char state;                    /* 0x46 */
    char pad_47[0xD];
    OmniKeyParams *params;                  /* 0x54 */
    OmniKeyData *data;                      /* 0x58 */
} Moby;

extern int D_L13_003A1A00[];
extern unsigned int D_L13_003A1A40;
extern unsigned int D_L13_003A1A34;
extern const unsigned int D_L13_003A1A38;
extern void OmniKeyController_DrawBackground__FP4MobyUi(Moby *moby, unsigned int texture);
extern int OmniKeyController_IsGameOver__FP4Moby(Moby *moby);
extern void OmniKeyController_UpdateScreenShake__FP4Moby(Moby *moby);
extern void OmniKeyController_UpdateParticles__Fb(unsigned char paused);
extern float OmniKeyProng_GetPosX__FP4Mobyf(Moby *moby, float column);
extern void OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(Moby *moby, int x, int y, int w, int h, unsigned int color, unsigned int material, unsigned int texture, int flag);
extern void OmniKeyController_DrawTile__FP4MobyP11OmniKeyTile(Moby *moby, OmniKeyTile *tile);
extern const char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, const char *a, const char *b, const char *c);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const void *sound, const VEC3 *pos, float a, float b, int c, float d, float e, float f);

static __inline__ void SetVignette(int on)
{
    _14DrawObjManager$s_singletonInstance.instance->vignette = on;
}

static __inline__ int Approach(int value, int target, float rate)
{
    return value + (int)((float)(target - value) * rate);
}

static __inline__ int IsSet(unsigned char flag)
{
    return flag;
}

void OmniKeyController_Draw__FP4Moby(Moby *moby)
{
    OmniKeyParams *params = moby->params;
    OmniKeyData *data = moby->data;
    float left;
    int x;
    int i;
    int n;

    SetVignette(1);
    OmniKeyController_DrawBackground__FP4MobyUi(moby, 171);
    SetVignette(0);
    if (OmniKeyController_IsGameOver__FP4Moby(moby)) {
        if (moby->state == 3) {
            HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(1981), GetStr__Fi(1823), 0);
        } else if (moby->state == 4) {
            HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(1982), GetStr__Fi(1823), 0);
        }
    } else {
        OmniKeyController_UpdateScreenShake__FP4Moby(moby);
        if (IsSet(data->warnLeft) || IsSet(data->warnRight)) {
            int phase;
            int lit;

            data->warnTime++;
            phase = data->warnTime % 6;
            lit = (float)phase < 3.0f;
            if (phase == 0) {
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(D_L13_003A1A00, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
            if (data->warnLeft) {
                OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, 10, 136, 50, 50, lit ? 0xFF0000FF : 0xFFFFFFFF, D_L13_003A1A40, 56, 1);
            } else {
                OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, 420, 136, 50, 50, lit ? 0xFF0000FF : 0xFFFFFFFF, D_L13_003A1A40, 55, 1);
            }
        } else {
            data->warnTime = 0;
        }
        left = OmniKeyProng_GetPosX__FP4Mobyf(moby, (float)(params->nProngs - 1) + data->slide);
        x = left + 65.0f - 32.0f;
        {
            unsigned int material = D_L13_003A1A40;

            OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, x, 3, 64, 64, 0xFFFFFFFF, material, 174, 1);
        }

        left = OmniKeyProng_GetPosX__FP4Mobyf(moby, data->slide + 0.0f) - 12.5f - 10.0f;
        OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, left, 20, (float)x - left + 10.0f + 1.0f, 30, 0xFFFFFFFF, D_L13_003A1A34, 172, 1);
        left -= 20.0f;
        OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, left, 19, 20, 32, 0xFFFFFFFF, D_L13_003A1A34, 173, 1);
        for (i = 0; i < params->nProngs; i++) {
            OmniKeyProng *prong = &data->prongs[i];
            int column = data->column + i;
            int target;
            int prongX;

            if (column >= 0 && column < params->nStacks) {
                target = 32.0f - (float)data->stacks[column].height * 8.0f;
                prong->height = Approach(prong->height, target, 10.0f * (1.0f / 25.0f));
            } else {
                target = 32;
                prong->height = Approach(prong->height, target, 10.0f * (1.0f / 25.0f));
            }
            prongX = OmniKeyProng_GetPosX__FP4Mobyf(moby, (float)i + data->slide) - 12.5f;
            OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, prongX, 50, 25, prong->height, 0xFFFFFFFF, D_L13_003A1A34, 175, 1);
            OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, prongX - 3, prong->height + 40, 31, 10, 0xFFFFFFFF, D_L13_003A1A34, 176, 1);
            if (prong->state == 1 || prong->state == 2 || prong->state == 3) {
                float offset = 0.0f;
                float slid = OmniKeyProng_GetPosX__FP4Mobyf(moby, (float)i + data->slide);
                float rest = OmniKeyProng_GetPosX__FP4Mobyf(moby, (float)i);

                if (!data->tutorial) {
                    offset = slid - rest;
                }
                prong->tile.x += offset;
                OmniKeyController_DrawTile__FP4MobyP11OmniKeyTile(moby, &prong->tile);
                if (prong->hasExtraTile) {
                    prong->extraTile.x += offset;
                    OmniKeyController_DrawTile__FP4MobyP11OmniKeyTile(moby, &prong->extraTile);
                }
            }
        }
        OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, 60, 108, 360, 154, 0xFFFFFFFF, D_L13_003A1A34, 177, 1);
        OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, 60, 104, 360, 4, 0xFF888888, D_L13_003A1A34, 178, 1);
        for (n = 0; n < params->nStacks; n++) {
            OmniKeyStack *stack = &data->stacks[n];
            int tile;
            int top = 136 - stack->height * 19;
            int stackX = data->spacing * n + 85;

            OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, stackX, 108, 22, top, 0xFFFFFFFF, D_L13_003A1A38, 179, 1);
            OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(moby, stackX, top + 108, 22, 3, 0xFFFFFFFF, D_L13_003A1A38, 180, 1);
            for (tile = 0; tile < stack->count; tile++) {
                OmniKeyController_DrawTile__FP4MobyP11OmniKeyTile(moby, &stack->tiles[tile]);
            }
        }
        OmniKeyController_UpdateParticles__Fb(data->tutorial);
    }
    if (data->tutorial) {
        HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(1983), GetStr__Fi(1985), GetStr__Fi(1986));
    }
}
