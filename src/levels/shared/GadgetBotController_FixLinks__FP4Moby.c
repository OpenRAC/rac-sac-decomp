/* GadgetBotController_FixLinks__FP4Moby -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the gadget bot controller, finds which of its areas is the current
 * one, and gives every moby, tie and shrub that belongs to another area of the
 * controller a collision mask that shuts the current area out.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct ApeObj {
    char pad_000[0x118];
    unsigned int areaMask;      /* 0x118 */
} ApeObj;

struct Moby {
    char pad_00[0x4C];
    ApeObj *object;             /* 0x4C */
    char pad_50[0x4];
    void *params;               /* 0x54 */
    char pad_58[0x23];
    unsigned char area;         /* 0x7B */
    char pad_7C[0x4];
};

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int count;                  /* 0x3C */
    char pad_40[0x10];
} MobyType;

typedef struct Tie {
    char pad_00[0x48];
    ApeObj *object;             /* 0x48 */
    char pad_4C[0x14];
    unsigned char area;         /* 0x60 */
    char pad_61;
    unsigned char extraCount;   /* 0x62 */
    char pad_63;
} Tie;

typedef struct TieType {
    char pad_00[0x10];
    Tie *ties;                  /* 0x10 */
    unsigned int count;         /* 0x14 */
} TieType;

typedef struct Shrub {
    char pad_00[0x44];
    ApeObj *object;             /* 0x44 */
    char pad_48[0x9];
    unsigned char extraCount;   /* 0x51 */
    unsigned char area;         /* 0x52 */
    char pad_53;
} Shrub;

typedef struct ShrubType {
    char pad_00[0x10];
    Shrub *shrubs;              /* 0x10 */
    unsigned int count;         /* 0x14 */
} ShrubType;

typedef struct UberBOG {
    char pad_00[0x14];
    ShrubType *shrubTypes;      /* 0x14 */
    unsigned int shrubTypeCount; /* 0x18 */
    char pad_1C[0x8];
    TieType *tieTypes;          /* 0x24 */
    unsigned int tieTypeCount;  /* 0x28 */
    char pad_2C[0x8];
    MobyType *mobyTypes;        /* 0x34 */
    unsigned int mobyTypeCount; /* 0x38 */
} UberBOG;

typedef struct UberBOGHolder {
    UberBOG *bog;
} UberBOGHolder;

typedef struct ControllerParams {
    MobyLink link;              /* 0x00 */
    char pad_04[0x4];
    signed char areas[5];       /* 0x08 */
} ControllerParams;

extern UberBOGHolder G_UberBOG;
extern Moby *D_L04_00289C94;
extern int D_L04_00289C9C;
extern int D_L04_00289CA0;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern void TIE_EnableCollision__FP3Tie(Tie *tie);

static __inline__ int IsControlledArea(const unsigned char *area, int first, int last)
{
    return *area != 0 && *area >= first && *area <= last;
}

void GadgetBotController_FixLinks__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link, 0);
    D_L04_00289C94 = self;
    if (D_L04_00289C9C != 0) {
        int first = params->areas[0];
        int last = -1;
        int current;
        unsigned int mask;
        unsigned int i;
        unsigned int mobyIndex;
        unsigned int tieIndex;
        unsigned int shrubIndex;

        for (i = 0; i < 5; i++) {
            if (params->areas[i] > last)
                last = params->areas[i];
            if (params->areas[i] == D_L04_00289C9C)
                D_L04_00289CA0 = i;
        }

        current = D_L04_00289C9C;
        mask = 1 << current;

        for (mobyIndex = 0; mobyIndex < G_UberBOG.bog->mobyTypeCount; mobyIndex++) {
            MobyType *type = &G_UberBOG.bog->mobyTypes[mobyIndex];
            Moby *moby = type->mobys;
            Moby *end = moby + type->count;

            for (; moby != end; moby++) {
                ApeObj *object = moby->object;

                if (object != 0) {
                    if (IsControlledArea(&moby->area, first, last) && moby->area != current)
                        object->areaMask = mask;
                    else
                        object->areaMask = ~mask;
                }
            }
        }

        for (tieIndex = 0; tieIndex < G_UberBOG.bog->tieTypeCount; tieIndex++) {
            TieType *type = &G_UberBOG.bog->tieTypes[tieIndex];
            Tie *tie = type->ties;
            unsigned int j;

            for (j = 0; j < type->count; j++) {
                if (IsControlledArea(&tie->area, first, last) && tie->area != current) {
                    TIE_DisableCollision__FP3Tie(tie);
                    if (tie->object != 0)
                        tie->object->areaMask = mask;
                } else {
                    TIE_EnableCollision__FP3Tie(tie);
                    if (tie->object != 0)
                        tie->object->areaMask = ~mask;
                }
                tie = (Tie *)((char *)tie + (tie->extraCount * 8 + sizeof(Tie)));
            }
        }

        for (shrubIndex = 0; shrubIndex < G_UberBOG.bog->shrubTypeCount; shrubIndex++) {
            ShrubType *type = &G_UberBOG.bog->shrubTypes[shrubIndex];
            Shrub *shrub = type->shrubs;
            unsigned int j;

            for (j = 0; j < type->count; j++) {
                ApeObj *object = shrub->object;

                if (object != 0) {
                    if (IsControlledArea(&shrub->area, first, last) && shrub->area != current)
                        object->areaMask = mask;
                    else
                        object->areaMask = ~mask;
                }
                shrub = (Shrub *)((char *)shrub + (shrub->extraCount * 8 + sizeof(Shrub)));
            }
        }
    } else {
        D_L04_00289CA0 = -1;
    }
}
