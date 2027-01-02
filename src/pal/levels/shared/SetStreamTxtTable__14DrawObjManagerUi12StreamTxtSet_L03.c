/* SetStreamTxtTable__14DrawObjManagerUi12StreamTxtSet -- 1084 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Selects the table of file names a stream slot loads its textures from, and
 * forgets the slot's current entry when the table is a different one.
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
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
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

typedef enum StreamTxtSet {
    STREAMTXT_NONE = 0,
    STREAMTXT_RATCHET_CHALLENGE = 1,
    STREAMTXT_GADGET_CHALLENGE = 2,
    STREAMTXT_VEHICLE_CHALLENGE = 3,
    STREAMTXT_SKILL_POINT = 4,
    STREAMTXT_CINEMATIC = 5,
    STREAMTXT_MOD_VENDER = 6,
    STREAMTXT_CHEAT = 7,
    STREAMTXT_MISSION_BANNER = 8,
    STREAMTXT_MISSION_THUMBNAIL = 9,
    STREAMTXT_PLANET = 10,
    STREAMTXT_GALAXY = 11,
    STREAMTXT_RATCHET_HELP_MOVE = 12,
    STREAMTXT_CLANK_HELP_MOVE = 13,
    STREAMTXT_QWARK_HELP_MOVE = 14,
    STREAMTXT_GADGETBOT_HELP_MOVE = 15,
    STREAMTXT_RATCHET_HELP_CONTROL = 16,
    STREAMTXT_CLANK_HELP_CONTROL = 17,
    STREAMTXT_CARBOAT_HELP_CONTROL = 18,
    STREAMTXT_QWARK_HELP_CONTROL = 19,
    STREAMTXT_GIANT_QWARK_HELP_CONTROL = 20,
    STREAMTXT_GIANT_QWARK_LVL2_HELP_CONTROL = 21,
    STREAMTXT_GADGETBOT_HELP_CONTROL = 22,
    STREAMTXT_SNOWBOARD_HELP_CONTROL = 23
} StreamTxtSet;

extern const char *_14DrawObjManager$s_ratchetChallengeTxtIndexArray[];
extern const char *_14DrawObjManager$s_gadgetChallengeTxtIndexArray[];
extern const char *_14DrawObjManager$s_vehicleChallengeTxtIndexArray[];
extern const char *_14DrawObjManager$s_skillPointTxtIndexArray[];
extern const char *_14DrawObjManager$s_cinematicTxtIndexArray[];
extern const char *_14DrawObjManager$s_modVenderTxtIndexArray[];
extern const char *_14DrawObjManager$s_cheatTxtIndexArray[];
extern const char *_14DrawObjManager$s_screenMissionBannerTxtIndexArray[];
extern const char *_14DrawObjManager$s_screenMissionThumbnailTxtIndexArray[];
extern const char *_14DrawObjManager$s_planetTxtIndexArray[];
extern const char *_14DrawObjManager$s_galaxyTxtIndexArray[];
extern const char *_14DrawObjManager$s_ratchetHelpMoveTxtIndexArray[];
extern const char *_14DrawObjManager$s_clankHelpMoveTxtIndexArray[];
extern const char *_14DrawObjManager$s_qwarkHelpMoveTxtIndexArray[];
extern const char *_14DrawObjManager$s_gadgetbotHelpMoveTxtIndexArray[];
extern const char *_14DrawObjManager$s_ratchetHelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_clankHelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_qwarkHelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_gaintQwarkHelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_giantQwarkLvl2HelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_gadgetbotHelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_carboatHelpControlTxtIndexArray[];
extern const char *_14DrawObjManager$s_snowboardHelpControlTxtIndexArray[];

void SetStreamTxtTable__14DrawObjManagerUi12StreamTxtSet(DrawObjManager *self, unsigned int slot, StreamTxtSet set)
{
    const char **previous = self->streamTable[slot].names;

    switch (set) {
    default:
        self->streamTable[slot].names = 0;
        self->streamTable[slot].count = 0;
        break;
    case STREAMTXT_RATCHET_CHALLENGE:
        self->streamTable[slot].names = _14DrawObjManager$s_ratchetChallengeTxtIndexArray;
        self->streamTable[slot].count = 26;
        break;
    case STREAMTXT_GADGET_CHALLENGE:
        self->streamTable[slot].names = _14DrawObjManager$s_gadgetChallengeTxtIndexArray;
        self->streamTable[slot].count = 8;
        break;
    case STREAMTXT_VEHICLE_CHALLENGE:
        self->streamTable[slot].names = _14DrawObjManager$s_vehicleChallengeTxtIndexArray;
        self->streamTable[slot].count = 9;
        break;
    case STREAMTXT_SKILL_POINT:
        self->streamTable[slot].names = _14DrawObjManager$s_skillPointTxtIndexArray;
        self->streamTable[slot].count = 67;
        break;
    case STREAMTXT_CINEMATIC:
        self->streamTable[slot].names = _14DrawObjManager$s_cinematicTxtIndexArray;
        self->streamTable[slot].count = 57;
        break;
    case STREAMTXT_MOD_VENDER:
        self->streamTable[slot].names = _14DrawObjManager$s_modVenderTxtIndexArray;
        self->streamTable[slot].count = 39;
        break;
    case STREAMTXT_CHEAT:
        self->streamTable[slot].names = _14DrawObjManager$s_cheatTxtIndexArray;
        self->streamTable[slot].count = 17;
        break;
    case STREAMTXT_MISSION_BANNER:
        self->streamTable[slot].names = _14DrawObjManager$s_screenMissionBannerTxtIndexArray;
        self->streamTable[slot].count = 12;
        break;
    case STREAMTXT_MISSION_THUMBNAIL:
        self->streamTable[slot].names = _14DrawObjManager$s_screenMissionThumbnailTxtIndexArray;
        self->streamTable[slot].count = 57;
        break;
    case STREAMTXT_PLANET:
        self->streamTable[slot].names = _14DrawObjManager$s_planetTxtIndexArray;
        self->streamTable[slot].count = 11;
        break;
    case STREAMTXT_GALAXY:
        self->streamTable[slot].names = _14DrawObjManager$s_galaxyTxtIndexArray;
        self->streamTable[slot].count = 1;
        break;
    case STREAMTXT_RATCHET_HELP_MOVE:
        self->streamTable[slot].names = _14DrawObjManager$s_ratchetHelpMoveTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_CLANK_HELP_MOVE:
        self->streamTable[slot].names = _14DrawObjManager$s_clankHelpMoveTxtIndexArray;
        self->streamTable[slot].count = 8;
        break;
    case STREAMTXT_QWARK_HELP_MOVE:
        self->streamTable[slot].names = _14DrawObjManager$s_qwarkHelpMoveTxtIndexArray;
        self->streamTable[slot].count = 3;
        break;
    case STREAMTXT_GADGETBOT_HELP_MOVE:
        self->streamTable[slot].names = _14DrawObjManager$s_gadgetbotHelpMoveTxtIndexArray;
        self->streamTable[slot].count = 4;
        break;
    case STREAMTXT_RATCHET_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_ratchetHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_CLANK_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_clankHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_QWARK_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_qwarkHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_GIANT_QWARK_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_gaintQwarkHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_GIANT_QWARK_LVL2_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_giantQwarkLvl2HelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_GADGETBOT_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_gadgetbotHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_CARBOAT_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_carboatHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    case STREAMTXT_SNOWBOARD_HELP_CONTROL:
        self->streamTable[slot].names = _14DrawObjManager$s_snowboardHelpControlTxtIndexArray;
        self->streamTable[slot].count = 13;
        break;
    }
    if (previous != self->streamTable[slot].names) {
        self->stream[slot].id = -1;
    }
}
