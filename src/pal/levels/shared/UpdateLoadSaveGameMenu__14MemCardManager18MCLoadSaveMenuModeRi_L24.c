/* UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi -- 5552 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of the load/save menu of the memory card manager: steps the
 * state machine that checks the card, reads, deletes, creates and loads the
 * save slots, then draws the four slots with planet, date, time and bolts.
 * Returns 1 when the menu is finished and stores the chosen slot, or -1.
 * The European release writes the day of a date before the month.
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
    DrawObj obj3D[0x300];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x300];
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

static __inline__ void SetHackLayer(DrawObjManager *mgr, unsigned char layer)
{
    mgr->hackLayer = layer;
    mgr->useHackLayer = 1;
}

static __inline__ void ClearHackLayer(DrawObjManager *mgr)
{
    mgr->useHackLayer = 0;
}

/* What the last check of a card found. */
typedef struct MemoryCard {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    int field_08;                           /* 0x08 */
    union {
        struct {
            unsigned int f0 : 1;
            unsigned int f1 : 1;
            unsigned int f2 : 1;
            unsigned int f3 : 1;
            unsigned int f4 : 1;
            unsigned int f5 : 1;
            unsigned int f6 : 1;
            unsigned int rest : 25;
        } bit;
        unsigned char state;                /* 0x0C, bit 0 is set while a card is there */
    } flags;                                /* 0x0C */
} MemoryCard;

typedef struct SaveDate {
    int second;                             /* 0x00 */
    int minute;                             /* 0x04 */
    int hour;                               /* 0x08 */
    int day;                                /* 0x0C */
    int month;                              /* 0x10 */
    int year;                               /* 0x14 */
    char pad_18[0xC];
    int used;                               /* 0x24 */
} SaveDate;

/* The first file of a save: which slots are taken and when they were written. */
typedef struct SaveHeader {
    unsigned int magic;                     /* 0x00 */
    SaveDate dates[4];                      /* 0x04 */
    unsigned int size;                      /* 0xA4 */
    unsigned int endMagic;                  /* 0xA8 */
} SaveHeader;

typedef struct SaveData {
    char pad_000[0xEC8];
    int bolts;                              /* 0xEC8 */
    unsigned int planet;                    /* 0xECC */
    char pad_ED0[0x1BAE0 - 0xED0];
} SaveData;

typedef struct SaveSlot {
    unsigned char used;                     /* 0x00 */
    SaveDate *date;                         /* 0x04 */
    SaveData *data;                         /* 0x08 */
    AglTexture *picture;                    /* 0x0C */
} SaveSlot;

typedef struct MemCardManager {
    MemoryCard card;                        /* 0x00 */
    char pad_10[0x14];
    SaveSlot slots[4];                      /* 0x24 */
    char pad_64[0x7C];
    unsigned char jobError;                 /* 0xE0 */
    char pad_E1[0x23B];
    unsigned char jobDone;                  /* 0x31C */
    char baseName[0x23];                    /* 0x31D */
    char pad_340[0x394];
    AglTexture *background;                 /* 0x6D4 */
    AglTexture *panel;                      /* 0x6D8 */
    int menuState;                          /* 0x6DC */
    int slot;                               /* 0x6E0 */
    SaveHeader *header;                     /* 0x6E4 */
    SaveData *saves;                        /* 0x6E8 */
    char pad_6EC[4];
    unsigned int saveSize;                  /* 0x6F0 */
    char pad_6F4[0x30];
    unsigned char b724;                     /* 0x724 */
    unsigned char slotLost;                 /* 0x725 */
} MemCardManager;

typedef struct MemCardManagerRef { MemCardManager *instance; } MemCardManagerRef;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

typedef struct StringRef { char *value; } StringRef;
extern StringRef _14MemCardManager$s_SAVE_MENU_TITLE;
extern StringRef _14MemCardManager$s_LOAD_MENU_TITLE;
extern StringRef _14MemCardManager$s_NEWGAME_MENU_TITLE;

typedef struct ApeTime {
    int pad_00;
    float frameTime;                        /* 0x04 */
} ApeTime;

typedef struct ApeInputDevice {
    char pad_00[0xC];
    unsigned int down;                      /* 0x0C */
    unsigned int pressed;                   /* 0x10 */
} ApeInputDevice;

extern int D_L24_0020C914;
extern unsigned char D_L24_0020C918;
extern unsigned char D_L24_0020C919;
extern unsigned char D_L24_0020C91A;
extern float D_L24_0020C91C;
extern unsigned char D_L24_0020C920;
extern float D_L24_0020C924;
extern unsigned int D_L24_0020C928;
extern unsigned int D_L24_0020C92C;
extern unsigned int D_L24_0020C930;
extern short D_L24_0020C934;
extern short D_L24_0020C936;
extern short D_L24_0020C938;
extern short D_L24_0020C93A;
extern short D_L24_0020C93C;
extern short D_L24_0020C93E;
extern short D_L24_0020C940;
extern short D_L24_0020C942;
extern float D_L24_0020C944;
extern float D_L24_0020C948;
extern char D_L24_0020C94C;
extern short D_L24_0020C94E;
extern short D_L24_0020C950;
extern short D_L24_0020C952;
extern short D_L24_0020C954;
extern short D_L24_0020C956;
extern float D_L24_0020C958;
extern float D_L24_0020C95C;
extern short D_L24_0020C960;
extern short D_L24_0020C962;
extern short D_L24_0020C964;
extern short D_L24_0020C966;
extern short D_L24_0020C968;
extern short D_L24_0020C96A;
extern short D_L24_0020C96C;
extern short D_L24_0020C96E;
extern short D_L24_0020C970;
extern short D_L24_0020C972;
extern unsigned short D_L24_0020C974;
extern short D_L24_0020C976;
extern short D_L24_002CA834;
extern int D_L24_002CA838;
extern short D_L24_002CA83C;
extern int D_L24_002CA840;
extern short D_L24_002CA844;
extern int D_L24_002CA848;
extern short D_L24_002CA84C;
extern int D_L24_002CA850;
extern short D_L24_002CA854;
extern int D_L24_002CA858;
extern short D_L24_002CA85C;
extern int D_L24_002CA860;
extern const char *D_L24_002CA864;
extern int D_L24_002CA868;
extern const char *D_L24_002CA86C;
extern int D_L24_002CA870;
extern const char D_L24_0024E8C8[];
extern const char D_L24_0024E8D8[];
extern const char D_L24_0024E8E8[];
extern const char D_L24_0024E8F8[];
extern const char D_L24_0024E900[];
extern const char D_L24_0024E908[];

extern void BeginMemCardGameMode__14MemCardManager(MemCardManager *self);
extern void AllocateSaveDataBuffer__14MemCardManager(MemCardManager *self);
extern void ReleaseSaveDataBuffer__14MemCardManager(MemCardManager *self);
extern void ResetSaveSlot__14MemCardManager(MemCardManager *self);
extern void LoadSaveTxt__14MemCardManager(MemCardManager *self);
extern void SetLogicsError__14MemCardManagerPCc(MemCardManager *self, const char *msg);
extern void SetJobError__14MemCardManagerPCc(MemCardManager *self, const char *msg);
extern int CreateIconSysFile__14MemCardManagerPCcb(MemCardManager *self, const char *name, unsigned char flag);
extern int JobStartReadSaveFile__14MemCardManagerPPvT1RUi(MemCardManager *self, SaveHeader **header, SaveData **saves, unsigned int *size);
extern int JobStartMemCardCheckInfo__14MemCardManagerbN31(MemCardManager *self, unsigned char a, unsigned char b, unsigned char c, unsigned char d);
extern int JobStartDelSaveFolderFile__14MemCardManageri(MemCardManager *self, int arg);
extern int JobStartMemCardNewGameCheck__14MemCardManager(MemCardManager *self);
extern int JobStartCreateSaveSlotWait__14MemCardManageriPPvT2(MemCardManager *self, int slot, SaveHeader **header, SaveData **saves);
extern int JobStartLoadSaveSlot__14MemCardManageriPPvT2(MemCardManager *self, int slot, SaveHeader **header, SaveData **saves);
extern MemoryCard *__10MemoryCard(MemoryCard *self);
extern ApeInputDevice *CONTROLLER_GetApeInputDevice__Fv(void);
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, const char *a, const char *b, const char *c);
extern void HUDDIAG_Terminate__Fb(unsigned char flag);
extern int HUDDIAG_GetLastInput__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern ApeTime *Inst__3Ape(void);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int a, unsigned int b, float t);
extern void UTIL_DrawFlatShadedRect__FiiUiUiUiUc(int x, int y, unsigned int w, unsigned int h, unsigned int color, unsigned char layer);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float sx, float sy);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, const char *text, float sx, float sy);
extern void HUD_DrawRectangleOutline__FsssssUi(short x0, short y0, short x1, short y1, short width, unsigned int color);
extern void HUD_DrawRectangleSimple__FssUsUsUi(short x, short y, unsigned short w, unsigned short h, unsigned int color);
extern int HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(AglTexture *texture, short x, short y, unsigned short w, unsigned short h, unsigned int color);
extern const char *GAMELOCDBASE_GetPlanetName__FUi(unsigned int planet);
extern const char *Make__9ApeStringPCce(const char *format, ...);

static __inline__ unsigned char HasFlag3(MemoryCard *card)
{
    return card->flags.bit.f3;
}

static __inline__ unsigned char HasFlag4(MemoryCard *card)
{
    return card->flags.bit.f4;
}

static __inline__ unsigned char HasFlag5(MemoryCard *card)
{
    return card->flags.bit.f5;
}

static __inline__ unsigned char HasFlag6(MemoryCard *card)
{
    return card->flags.bit.f6;
}

static __inline__ int HasBadSave(MemoryCard *card)
{
    return HasFlag3(card) || HasFlag4(card) || HasFlag5(card);
}

static __inline__ void ResetCard(MemCardManager *self)
{
    MemoryCard card;

    __10MemoryCard(&card);
    self->card = card;
}

static __inline__ void SetSlot(MemCardManager *self, int slot)
{
    if (slot < -1 || slot > 3) {
        self->slot = -1;
    } else {
        if (slot != -1) {
            self->slotLost = 0;
        }
        self->slot = slot;
    }
}

static __inline__ void LoseSlot(MemCardManager *self)
{
    if (self->slot != -1) {
        self->slotLost = 1;
    }
    self->slot = -1;
}

static __inline__ const char *DateText(SaveDate *date)
{
    return Make__9ApeStringPCce(D_L24_0024E8C8, date->day, date->month + 1, date->year - 100);
}

static __inline__ const char *TimeText(SaveDate *date)
{
    return Make__9ApeStringPCce(D_L24_0024E8D8, date->hour, date->minute);
}

int UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi(MemCardManager *self, int mode, int *chosen)
{
    unsigned int color;
    const char *title;
    short x;
    short y;
    int i;

    BeginMemCardGameMode__14MemCardManager(self);
    switch (self->menuState) {
    case 0:
        self->menuState = 1;
        break;
    case 1:
        if (self->jobDone) {
            AllocateSaveDataBuffer__14MemCardManager(self);
            if (!JobStartReadSaveFile__14MemCardManagerPPvT1RUi(self, &self->header, &self->saves, &self->saveSize)) {
                SetLogicsError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
                self->menuState = 4;
            } else {
                self->menuState = 2;
            }
            break;
        }
        /* still busy: show the reading message meanwhile */
    case 2: {
        SaveHeader *header;

        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB80), 0, 0);
        header = self->header;
        if (self->jobError) {
            unsigned char bad;

            HUDDIAG_Terminate__Fb(0);
            bad = HasBadSave(&self->card);
            if (bad) {
                self->menuState = 16;
            } else {
                self->menuState = 7;
            }
        } else if (self->jobDone) {
            unsigned char bad;

            self->menuState = 3;
            bad = HasBadSave(&self->card);
            if (bad || header->magic != 0x4AF3DD83 || header->endMagic != 0xF3046C35 || header->size != self->saveSize) {
                D_L24_0020C920 = 0;
                HUDDIAG_Terminate__Fb(0);
                self->menuState = 16;
            } else {
                self->slots[0].used = header->dates[0].used != 0;
                self->slots[1].used = header->dates[1].used != 0;
                self->slots[2].used = header->dates[2].used != 0;
                self->slots[3].used = header->dates[3].used != 0;
                self->slots[0].date = self->slots[0].used ? &header->dates[0] : 0;
                self->slots[1].date = self->slots[1].used ? &header->dates[1] : 0;
                self->slots[2].date = self->slots[2].used ? &header->dates[2] : 0;
                self->slots[3].date = self->slots[3].used ? &header->dates[3] : 0;
                self->slots[0].data = self->slots[0].used ? &self->saves[0] : 0;
                self->slots[1].data = self->slots[1].used ? &self->saves[1] : 0;
                self->slots[2].data = self->slots[2].used ? &self->saves[2] : 0;
                self->slots[3].data = self->slots[3].used ? &self->saves[3] : 0;
                LoadSaveTxt__14MemCardManager(self);
                D_L24_0020C919 = 1;
                D_L24_0020C920 = 0;
                HUDDIAG_Terminate__Fb(0);
                self->menuState = 3;
            }
        }
        break;
    }
    case 4:
        if (self->jobDone) {
            JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            self->menuState = 5;
        }
        break;
    case 5:
        if (self->jobDone) {
            self->menuState = 6;
        }
        break;
    case 6:
        self->menuState = 0;
        if (!D_L24_0020C918) {
            *chosen = -1;
        } else {
            *chosen = D_L24_0020C914;
        }
        ReleaseSaveDataBuffer__14MemCardManager(self);
        ResetSaveSlot__14MemCardManager(self);
        D_L24_0020C914 = 0;
        D_L24_0020C918 = 0;
        D_L24_0020C919 = 0;
        D_L24_0020C91A = 0;
        D_L24_0020C91C = 0.0f;
        return 1;
    case 7:
        ResetCard(self);
        if (JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0)) {
            self->menuState = 8;
        } else {
            self->menuState = 9;
        }
        break;
    case 8:
        if (self->jobDone) {
            if (self->card.flags.state & 1) {
                self->menuState = 9;
            } else {
                D_L24_0020C918 = 0;
                self->menuState = 4;
            }
        }
        break;
    case 9: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB82), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1 || input == 2) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 4;
        }
        break;
    }
    case 16:
        JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
        self->menuState = 17;
        break;
    case 17:
        if (self->jobDone) {
            if (self->card.flags.state & 1) {
                self->slot = -1;
                self->menuState = 18;
            } else {
                D_L24_0020C918 = 0;
                self->menuState = 4;
            }
        }
        break;
    case 18: {
        int input;

        HUDDIAG_Show__FUiPcN21(5, GetStr__Fi(0xB8B), GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 19;
        } else if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 4;
        } else if (self->jobDone) {
            if (!(self->card.flags.state & 1)) {
                D_L24_0020C918 = 0;
                self->menuState = 4;
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            }
        }
        break;
    }
    case 19:
        if (self->jobDone) {
            self->menuState = 20;
            _14MemCardManager$s_singletonInstance.instance->jobError = 0;
            if (!JobStartDelSaveFolderFile__14MemCardManageri(self, 0)) {
                self->menuState = 22;
            }
        }
        break;
    case 20:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB88), 0, 0);
        if (self->jobError || !(self->card.flags.state & 1)) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 22;
        } else if (self->jobDone) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 21;
        }
        break;
    case 21:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB6C), 0, 0);
        D_L24_0020C924 += Inst__3Ape()->frameTime;
        if (D_L24_0020C924 > 0.2f) {
            D_L24_0020C924 = 0.0f;
            if (CreateIconSysFile__14MemCardManagerPCcb(self, self->baseName, 0)) {
                HUDDIAG_Terminate__Fb(0);
                self->card.flags.bit.f2 = 1;
                self->card.flags.bit.f5 = 0;
                self->card.flags.bit.f4 = 0;
                self->card.flags.bit.f3 = 0;
                self->menuState = 1;
                self->card.field_04 = 1;
                if (!JobStartMemCardNewGameCheck__14MemCardManager(self)) {
                    self->menuState = 7;
                }
            } else {
                HUDDIAG_Terminate__Fb(0);
                self->menuState = 23;
            }
        }
        break;
    case 22:
        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB8A), GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 4;
        }
        break;
    case 23:
        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB6D), GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 4;
        }
        break;
    case 3: {
        unsigned int down = CONTROLLER_GetApeInputDevice__Fv()->down;
        unsigned int pressed = CONTROLLER_GetApeInputDevice__Fv()->pressed;

        if ((down & 1) && (pressed & 1)) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L24_0020C914--;
        }
        if ((down & 2) && (pressed & 2)) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L24_0020C914++;
        }
        if (D_L24_0020C914 >= 4) {
            D_L24_0020C914 = 0;
        } else if (D_L24_0020C914 < 0) {
            D_L24_0020C914 = 3;
        }
        if ((down & 0x80) && (pressed & 0x80)) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            *chosen = D_L24_0020C914;
            if (mode == 0 || mode == 2 || mode == 3) {
                self->menuState = 10;
            } else if (mode == 1) {
                self->menuState = 14;
            }
        } else if ((down & 0x10) && (pressed & 0x10)) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            self->menuState = 4;
        } else if (self->jobDone) {
            if ((self->card.flags.state & 1) && !HasFlag6(&self->card)) {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0);
            } else {
                D_L24_0020C918 = 0;
                self->menuState = 4;
            }
        }
        break;
    }
    case 10:
        if (D_L24_0020C914 < 0) {
            self->menuState = 3;
        } else if (self->slots[D_L24_0020C914].used) {
            self->menuState = 11;
        } else {
            self->menuState = 12;
        }
        break;
    case 11: {
        int input;

        HUDDIAG_Show__FUiPcN21(5, GetStr__Fi(0xB73), GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 3;
        } else if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            self->menuState = 12;
        } else if (self->jobDone) {
            if (!(self->card.flags.state & 1)) {
                D_L24_0020C918 = 0;
                self->menuState = 4;
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            }
        }
        break;
    }
    case 12:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB72), 0, 0);
        D_L24_0020C91C += Inst__3Ape()->frameTime;
        if (D_L24_0020C91C > 0.2f && self->jobDone) {
            if (self->header == 0 || self->saves == 0) {
                SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
                HUDDIAG_Terminate__Fb(0);
                self->menuState = 13;
                D_L24_0020C91A = 0;
                D_L24_0020C91C = 0.0f;
            } else if (JobStartCreateSaveSlotWait__14MemCardManageriPPvT2(self, D_L24_0020C914, &self->header, &self->saves)) {
                HUDDIAG_Terminate__Fb(0);
                D_L24_0020C91A = 0;
                D_L24_0020C91C = 0.0f;
                if (mode == 3 || mode == 0 || mode == 2) {
                    SetSlot(self, D_L24_0020C914);
                }
                self->menuState = 4;
                D_L24_0020C918 = 1;
            } else {
                D_L24_0020C91A++;
                if (D_L24_0020C91A >= 2) {
                    SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
                    HUDDIAG_Terminate__Fb(0);
                    self->menuState = 13;
                    D_L24_0020C91A = 0;
                }
                D_L24_0020C91C = 0.0f;
            }
        }
        break;
    case 13:
        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB6D), GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            HUDDIAG_Terminate__Fb(0);
            _14MemCardManager$s_singletonInstance.instance->jobError = 0;
            ResetCard(self);
            LoseSlot(self);
            D_L24_0020C918 = 0;
            self->menuState = 4;
        }
        break;
    case 14:
        if (D_L24_0020C914 < 0) {
            self->menuState = 3;
            break;
        }
        if (!self->slots[D_L24_0020C914].used) {
            self->menuState = 3;
            break;
        }
        if (JobStartLoadSaveSlot__14MemCardManageriPPvT2(self, D_L24_0020C914, &self->header, &self->saves)) {
            SetSlot(self, D_L24_0020C914);
            self->menuState = 4;
            D_L24_0020C918 = 1;
        }
        break;
    }

    if (!D_L24_002CA838) {
        D_L24_002CA838 = 1;
        D_L24_002CA834 = D_L24_0020C93C >> 1;
    }
    if (!D_L24_002CA840) {
        D_L24_002CA840 = 1;
        D_L24_002CA83C = D_L24_0020C93E >> 1;
    }
    if (!D_L24_002CA848) {
        D_L24_002CA848 = 1;
        D_L24_002CA844 = D_L24_0020C93E;
    }
    if (!D_L24_002CA850) {
        D_L24_002CA850 = 1;
        D_L24_002CA84C = D_L24_0020C940 >> 1;
    }
    if (!D_L24_002CA858) {
        D_L24_002CA858 = 1;
        D_L24_002CA854 = D_L24_002CA844 >> 1;
    }
    y = D_L24_0020C936;
    if (!D_L24_002CA860) {
        D_L24_002CA860 = 1;
        D_L24_002CA85C = D_L24_0020C954;
    }
    if (!_14MemCardManager$s_SAVE_MENU_TITLE.value) {
        _14MemCardManager$s_SAVE_MENU_TITLE.value = GetStr__Fi(0x6DD);
        _14MemCardManager$s_LOAD_MENU_TITLE.value = GetStr__Fi(0x6DE);
        _14MemCardManager$s_NEWGAME_MENU_TITLE.value = GetStr__Fi(0x767);
    }
    if (!D_L24_002CA868) {
        D_L24_002CA864 = GetStr__Fi(0xB91);
        D_L24_002CA868 = 1;
    }
    if (!D_L24_002CA870) {
        D_L24_002CA86C = GetStr__Fi(0xB91);
        D_L24_002CA870 = 1;
    }

    if (D_L24_0020C94C) {
        D_L24_0020C944 += Inst__3Ape()->frameTime;
    } else {
        D_L24_0020C944 -= Inst__3Ape()->frameTime;
    }
    if (D_L24_0020C948 < D_L24_0020C944) {
        D_L24_0020C944 = D_L24_0020C948;
        D_L24_0020C94C = 0;
    } else if (D_L24_0020C944 < 0.0f) {
        D_L24_0020C944 = 0.0f;
        D_L24_0020C94C = 1;
    }
    color = COLOR_Lerp__FUiUif(D_L24_0020C928, D_L24_0020C92C, D_L24_0020C944 / D_L24_0020C948);

    title = 0;
    switch (mode) {
    case 0:
        title = _14MemCardManager$s_NEWGAME_MENU_TITLE.value;
        break;
    case 1:
        title = _14MemCardManager$s_LOAD_MENU_TITLE.value;
        break;
    case 2:
        title = _14MemCardManager$s_SAVE_MENU_TITLE.value;
        break;
    case 3:
        title = _14MemCardManager$s_SAVE_MENU_TITLE.value;
        break;
    }

    UTIL_DrawFlatShadedRect__FiiUiUiUiUc(0, 0, 0x200, 0x1C0, 0xC0000000, 0x1D);
    HUD_FontPrintCenter__FssPCc(D_L24_0020C94E, D_L24_0020C950, title);
    HUD_FontPrintCenter__FssPCc(D_L24_0020C952, D_L24_0020C954, GetStr__Fi(0x707));
    HUD_FontPrintCenter__FssPCc(D_L24_0020C956, D_L24_002CA85C, GetStr__Fi(0x71D));

    SetHackLayer(_14DrawObjManager$s_singletonInstance.instance, 0x1D);

    for (i = 0; i < 4; i++) {
        SaveData *data;
        SaveDate *date;

        x = D_L24_0020C934;
        data = 0;
        date = 0;
        if (self->slots[i].used && D_L24_0020C919) {
            data = self->slots[i].data;
            date = self->slots[i].date;
        }

        HUD_DrawRectangleOutline__FsssssUi(x, y, x + D_L24_0020C93C, y + D_L24_0020C93E,
                                           D_L24_0020C942, D_L24_0020C930);
        if (self->slots[i].used && D_L24_0020C919) {
            if (HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(self->slots[i].picture,
                                                             x + D_L24_002CA834, y + D_L24_002CA83C,
                                                             D_L24_0020C93C, D_L24_0020C93E,
                                                             0xFFFFFFFF)) {
                GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->material = _14DrawObjManager$s_singletonInstance.instance->m0C;
            }
        } else {
            HUD_DrawRectangleSimple__FssUsUsUi(x + D_L24_002CA834, y + D_L24_002CA83C,
                                              D_L24_0020C93C, D_L24_0020C93E,
                                              D_L24_0020C914 == i ? color : D_L24_0020C928);
            HUD_FontPrintCenter__FssPCc(x + D_L24_002CA834, y + D_L24_002CA83C + D_L24_0020C976,
                                        D_L24_002CA864);
        }

        x = D_L24_0020C93A + (x + D_L24_0020C93C);
        HUD_DrawRectangleOutline__FsssssUi(x, y, x + D_L24_0020C940, y + D_L24_002CA844,
                                           D_L24_0020C942, D_L24_0020C930);
        HUD_DrawRectangleSimple__FssUsUsUi(x + D_L24_002CA84C, y + D_L24_002CA854,
                                          D_L24_0020C940, D_L24_002CA844,
                                          D_L24_0020C914 == i ? color : D_L24_0020C928);

        if (self->slots[i].used && D_L24_0020C919) {
            HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C970, y + D_L24_0020C972,
                                                GAMELOCDBASE_GetPlanetName__FUi(data->planet),
                                                D_L24_0020C95C, D_L24_0020C95C);
            if (date) {
                HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C960, y + D_L24_0020C962,
                                                    DateText(date),
                                                    D_L24_0020C958, D_L24_0020C958);
                HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C964, y + D_L24_0020C966,
                                                    TimeText(date),
                                                    D_L24_0020C958, D_L24_0020C958);
            } else {
                HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C960, y + D_L24_0020C962, D_L24_0024E8E8,
                                                    D_L24_0020C958, D_L24_0020C958);
                HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C964, y + D_L24_0020C966, D_L24_0024E8F8,
                                                    D_L24_0020C958, D_L24_0020C958);
            }
            HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(self->background, x + D_L24_0020C96C, y + D_L24_0020C96E,
                                                         D_L24_0020C974, D_L24_0020C974, 0xFFFFFFFF);
            HUD_FontPrintRightScaled__FssPCcff(x + D_L24_0020C968, y + D_L24_0020C96A,
                                               Make__9ApeStringPCce(D_L24_0024E900, data->bolts),
                                               D_L24_0020C958, D_L24_0020C958);
        } else {
            HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C970, y + D_L24_0020C972, D_L24_002CA86C,
                                                D_L24_0020C95C, D_L24_0020C95C);
            HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C960, y + D_L24_0020C962, D_L24_0024E8E8,
                                                D_L24_0020C958, D_L24_0020C958);
            HUD_FontPrintCenterScaled__FssPCcff(x + D_L24_0020C964, y + D_L24_0020C966, D_L24_0024E8F8,
                                                D_L24_0020C958, D_L24_0020C958);
            HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(self->background, x + D_L24_0020C96C, y + D_L24_0020C96E,
                                                         D_L24_0020C974, D_L24_0020C974, 0xFFFFFFFF);
            HUD_FontPrintRightScaled__FssPCcff(x + D_L24_0020C968, y + D_L24_0020C96A, D_L24_0024E908,
                                               D_L24_0020C958, D_L24_0020C958);
        }
        y = y + (D_L24_0020C93E + D_L24_0020C938);
    }

    ClearHackLayer(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
