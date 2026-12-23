/* Arena1CellblockCtrl_FixLinks__FP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the cellblock control: six screwlevators and the scenery pieces
 * of its three floors.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct Tie {
    char pad_00[0x34];
    float height;                   /* 0x34 */
} Tie;

typedef struct TieLink {
    Tie *tie;                       /* 0x00 */
} TieLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CellblockFloor {
    TieLink cells[6];               /* 0x00 */
    TieLink stairs[3];              /* 0x18 */
} CellblockFloor;

typedef struct CellblockCtrlParams {
    MobyLink screwlevators[6];      /* 0x00 */
    CellblockFloor floors[3];       /* 0x18 */
} CellblockCtrlParams;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);

void Arena1CellblockCtrl_FixLinks__FP4Moby(Moby *self)
{
    CellblockCtrlParams *params = self->params;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 6; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->screwlevators[i], 0);
    for (j = 0; j < 6; j++) {
        MOBY_InitTieLink__FP7TieLink(&params->floors[0].cells[j]);
        MOBY_InitTieLink__FP7TieLink(&params->floors[1].cells[j]);
        MOBY_InitTieLink__FP7TieLink(&params->floors[2].cells[j]);
    }
    for (j = 0; j < 3; j++) {
        MOBY_InitTieLink__FP7TieLink(&params->floors[0].stairs[j]);
        MOBY_InitTieLink__FP7TieLink(&params->floors[1].stairs[j]);
        MOBY_InitTieLink__FP7TieLink(&params->floors[2].stairs[j]);
    }
}
