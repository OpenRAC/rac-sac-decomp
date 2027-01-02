/* TimedButtonController_Draw__FP4Mobyf -- 1240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the beat track of the rhythm game: the coloured row bands, the beat
 * lines, the recent player inputs, then the notes and held notes around the
 * current beat, and queues the score text.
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

typedef struct Section {
    char pad_00[0x14];
    int firstBeat;                          /* 0x14 */
} Section;

typedef struct TimedButtonData {
    Section *section;                       /* 0x00 */
} TimedButtonData;

typedef struct Moby {
    char pad_00[0x58];
    TimedButtonData *data;                  /* 0x58 */
} Moby;

typedef struct PlayerInput {
    int button;                             /* 0x00 */
    float beat;                             /* 0x04 */
    int state;                              /* 0x08 */
} PlayerInput;

typedef struct BandVert {
    unsigned int color;                     /* 0x00 */
    short x, y, z;                          /* 0x04 */
} BandVert;

extern BandVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);
extern void TimedButtonController_DrawBeatLines__Fff(float beat, float first);
extern void TimedButtonController_DrawBeatCue__Fff(float beat, float scale);
extern void TimedButtonController_DrawIcon__F11InputButtonffUiUi(int button, float beat, float now, unsigned int color, unsigned int material);
extern void TimedButtonController_DrawHold__F11InputButtonfffUib(int button, float start, float end, float now, unsigned int color, int drawIcon);
extern void TimedButtonController_DrawPointsText__FPv(void *data);
typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender[];
extern unsigned int D_L07_0039D1B8;
extern unsigned int D_L07_0029AC20[];
extern int D_L07_0039F180;
extern int D_L07_0039F184;
extern unsigned char D_L07_0039F090[240];
extern float D_L07_0039ECD0[240];
extern unsigned int D_L07_0039D1AC;
extern int D_L07_0039F1A0;
extern unsigned char *D_L07_0039F19C;
extern unsigned char D_L07_0039EBE0[];
extern unsigned int D_L07_0029ACC0[];
extern unsigned int D_L07_0039D1A8;
extern int D_L07_0039EBCC;
extern int D_L07_0039EBC8;
extern int D_L07_0039EBC4;

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

void TimedButtonController_Draw__FP4Mobyf(Moby *moby, float time)
{
    TimedButtonData *data;

    _14DrawObjManager$s_singletonInstance.instance->vignette = 1;
    data = moby->data;
    if (!TimedButtonController_InputSequenceFinished__FP4Moby(moby)) {
        float beat = time - (float)data->section->firstBeat;
        float oldest = beat - 1.0f;
        BandVert *vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(6, D_L07_0039D1B8, 0);
        float first;
        float last;
        float holdStart;
        int held;
        int start;
        int end;
        int i;

        if (vert != 0) {
            int bottom = 267;
            int top = 245;
            int row;

            for (row = 0; row < 3; row++) {
                int bottomY = bottom - row * 22;
                int topY = top - row * 22;

                do {
                    vert->x = 0;
                    vert->y = topY;
                    vert->z = -1;
                } while (0);
                do {
                    vert->color = D_L07_0029AC20[row];
                } while (0);
                vert++;
                do {
                    do {
                        vert->color = D_L07_0029AC20[row];
                    } while (0);
                    do {
                        vert->x = 480;
                        vert->y = bottomY;
                        vert->z = -1;
                    } while (0);
                } while (0);
                vert++;
            }
        }
        TimedButtonController_DrawBeatLines__Fff(beat, oldest);
        {
            int input;

            for (input = D_L07_0039F180; input != D_L07_0039F184; input = (input + 1) % 240) {
                if (D_L07_0039ECD0[input] < oldest) {
                    D_L07_0039F180 = (D_L07_0039F180 + 1) % 240;
                } else {
                    PlayerInput pressed;

                    pressed.button = D_L07_0039F090[input];
                    if (pressed.button != 0) {
                        TimedButtonController_DrawIcon__F11InputButtonffUiUi(D_L07_0039F090[input], D_L07_0039ECD0[input], oldest, 0x60FFFFFF, D_L07_0039D1AC);
                    }
                }
            }
        }
        first = beat - 1.0f;
        last = beat + 6.0f;
        {
            int value = first * 2.0f + 1.0f;
            int zero = 0;

            start = *Clamp(&value, &zero, &D_L07_0039F1A0);
        }
        {
            int value = (beat + 6.0f) * 2.0f + 1.0f;
            int zero = 0;

            end = *Clamp(&value, &zero, &D_L07_0039F1A0);
        }
        held = 0;
        holdStart = 0.0f;
        for (i = start; i < end; i++) {
            float noteBeat = i * 0.5f;
            int button = D_L07_0039F19C[i] & 0xF;
            int kind = D_L07_0039F19C[i] >> 4;

            if (button != 0) {
                if (held != 0) {
                    if (kind == 4) {
                        unsigned int color = D_L07_0029ACC0[0];

                        if (D_L07_0039EBCC != 0) {
                            if (((float)D_L07_0039EBC4 + (float)(D_L07_0039EBCC - D_L07_0039EBC8)) / (float)D_L07_0039EBCC < 0.8f) {
                                color = D_L07_0029ACC0[3];
                            } else {
                                color = D_L07_0029ACC0[D_L07_0039EBE0[i]];
                            }
                        }
                        TimedButtonController_DrawHold__F11InputButtonfffUib(button, holdStart, noteBeat, first, color, 1);
                        held = 0;
                    }
                } else if (kind == 3 || kind == 4) {
                    held = button;
                    holdStart = first;
                    if (kind == 4) {
                        TimedButtonController_DrawHold__F11InputButtonfffUib(held, first, noteBeat, first, D_L07_0029ACC0[D_L07_0039EBE0[i]], 1);
                        held = 0;
                    }
                } else {
                    TimedButtonController_DrawIcon__F11InputButtonffUiUi(button, noteBeat, first, D_L07_0029ACC0[D_L07_0039EBE0[i]], D_L07_0039D1A8);
                    if (kind == 2) {
                        held = button;
                        holdStart = noteBeat;
                    }
                }
            }
        }
        if (held != 0) {
            TimedButtonController_DrawHold__F11InputButtonfffUib(held, holdStart, last, first, D_L07_0029ACC0[0], 0);
        }
        TimedButtonController_DrawBeatCue__Fff(beat, 68.0f);
        _14DrawObjManager$s_singletonInstance.instance->vignette = 0;
        CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(HUD_CallbackQuePostRender, TimedButtonController_DrawPointsText__FPv, moby);
    }
}
