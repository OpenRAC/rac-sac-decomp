/* OmniKeyController_StartNewGame__FP4Moby -- 708 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a new round of the lock game: resets the clocks, the score and the player's state, spreads
 * the prongs over the board and fills every stack with a random number of random tiles. The first
 * round ever is remembered in the saved game, so that the help is only given once.
 */

typedef unsigned int u32;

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

typedef struct OmniKeyParams {
    int nStacks;                            /* 0x00 */
    int nProngs;                            /* 0x04 */
    float fastTime;                         /* 0x08 */
    int f0C;                                /* 0x0C */
    float slowTime;                         /* 0x10 */
    int f14;                                /* 0x14 */
    float fallSpeed;                        /* 0x18 */
} OmniKeyParams;

typedef struct OmniKeyTile {
    u32 kind;                               /* 0x00 */
    char pad_04[0x14];
} OmniKeyTile;

typedef struct OmniKeyProng {
    char pad_00[0x30];
    int f30;                                /* 0x30 */
    int f34;                                /* 0x34 */
    int index;                              /* 0x38 */
    int f3C;                                /* 0x3C */
    float height;                           /* 0x40 */
    int width;                              /* 0x44 */
    unsigned char f48;                      /* 0x48 */
} OmniKeyProng;

typedef struct OmniKeyStack {
    int height;                             /* 0x00 */
    int count;                              /* 0x04 */
    OmniKeyTile tiles[9];                   /* 0x08 */
    int pairMatches;                        /* 0xE0 */
} OmniKeyStack;

typedef struct OmniKeyData {
    int state;                              /* 0x000 */
    unsigned char f004;                     /* 0x004 */
    OmniKeyProng prongs[9];                 /* 0x008 */
    int fallSpeed;                          /* 0x2B4 */
    OmniKeyStack stacks[9];                 /* 0x2B8 */
    unsigned char fABC;                     /* 0xABC */
    unsigned char fABD;                     /* 0xABD */
    int fAC0;                               /* 0xAC0 */
    int fAC4;                               /* 0xAC4 */
    int fAC8[2];                            /* 0xAC8 */
    int fAD0;                               /* 0xAD0 */
    int fAD4;                               /* 0xAD4 */
    int spacing;                            /* 0xAD8 */
    float fastTime;                         /* 0xADC */
    float slowTime;                         /* 0xAE0 */
    float startSpeed;                       /* 0xAE4 */
    int fAE8;                               /* 0xAE8 */
    int fAEC;                               /* 0xAEC */
    int fAF0;                               /* 0xAF0 */
    unsigned char fAF4;                     /* 0xAF4 */
    unsigned char firstGame;                /* 0xAF5 */
    int fAF8;                               /* 0xAF8 */
    int fAFC;                               /* 0xAFC */
    int fB00;                               /* 0xB00 */
    int fB04;                               /* 0xB04 */
} OmniKeyData;

extern int rand(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(int index, unsigned char value, unsigned char mask);
extern u32 OmniKeyTile_GetRandomTexture__FUi(u32 below);
extern void OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(OmniKeyTile *tile, int landed, int b, int c, int d);
extern void OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(Moby *moby, OmniKeyTile *tile, int row, int column);

/* A random whole number below a limit. */
static __inline__ int RandomInt(int limit)
{
    return (float)rand() * 4.656613e-10f * (float)limit;
}

void OmniKeyController_StartNewGame__FP4Moby(Moby *self)
{
    OmniKeyData *data = self->state;
    const OmniKeyParams *params = self->params;
    int i;
    int n;

    data->state = 0;
    data->fallSpeed = params->fallSpeed;
    data->f004 = 0;
    data->fastTime = params->fastTime;
    data->slowTime = params->slowTime;
    data->startSpeed = params->fallSpeed;
    data->fAE8 = 0;
    data->fAEC = 0;
    data->fAF0 = 9999;
    data->fAF4 = 0;
    data->fAF8 = 0;
    data->fAFC = -1;
    data->firstGame = GLOBAL_GetFlag__FUiUc(197, 0xFF) == 0;
    GLOBAL_SetFlag__FUiUcUc(197, 1, 0xFF);
    data->fB00 = 0;
    data->fB04 = 0;
    data->fAC0 = 0;
    data->fABC = 0;
    data->fABD = 0;
    data->fAC4 = 0;
    data->fAD0 = 0;
    data->fAD4 = 0;
    self->timer = 0.0f;
    self->phase = 0;
    data->spacing = 288 / (params->nStacks - 1);
    for (i = 0; i < params->nProngs; i++) {
        OmniKeyProng *prong = &data->prongs[i];
        int next = i + 1;
        float height;

        prong->f30 = 4;
        prong->index = i;
        prong->f34 = 25;
        prong->f3C = 0;
        prong->width = 32;
        prong->f48 = 0;
        height = (float)((params->nProngs - next) * data->spacing + 65);
        prong->height = height / 4.0f;
    }
    for (n = 0; n < params->nStacks; n++) {
        int j;
        OmniKeyStack *stack = &data->stacks[n];

        stack->pairMatches = 0;
        stack->height = RandomInt(4);
        stack->count = RandomInt(4 - stack->height) + 2;
        for (j = 0; j < stack->count; j++) {
            OmniKeyTile *tile = &stack->tiles[j];

            if (j != 0)
                tile->kind = OmniKeyTile_GetRandomTexture__FUi(stack->tiles[j - 1].kind);
            else
                tile->kind = OmniKeyTile_GetRandomTexture__FUi(0);
            OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(tile, 1, 0, 0, 0);
            OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(self, tile, j, n);
        }
    }
}
