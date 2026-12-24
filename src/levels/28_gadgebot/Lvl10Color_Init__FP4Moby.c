/* Lvl10Color_Init__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the four triggers of the colour changer, restarts it for a new
 * challenge and gives the objects the current colour.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct TiePart {
    char pad_00[8];
} TiePart;

/* A static scenery object, followed by its parts. */
typedef struct Tie {
    char pad_00[0x5C];
    unsigned int color;             /* 0x5C */
    char pad_60[2];
    unsigned char numParts;         /* 0x62 */
    char pad_63;
    TiePart parts[0];               /* 0x64 */
} Tie;

typedef struct TieType {
    char pad_00[0x10];
    Tie *ties;                      /* 0x10 */
    unsigned int numTies;           /* 0x14 */
} TieType;

typedef struct TieTypePointer {
    TieType *p;                     /* 0x00 */
} TieTypePointer;

typedef struct ColorState {
    int index;                      /* 0x00 */
    int challenge;                  /* 0x04 */
} ColorState;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct ColorParams {
    TriggerLink triggers[4];        /* 0x00 */
} ColorParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    ColorParams *params;            /* 0x54 */
    ColorState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern unsigned int D_L28_0023C960[];
extern TieTypePointer D_L28_00205194;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int GadgetBotController_GetActiveChallengeId__Fv(void);

/* Ties have as many parts as they need, so the next one starts after them. */
static __inline__ Tie *NextTie(Tie *tie)
{
    return (Tie *)((char *)tie + sizeof(Tie)
                            + tie->numParts * sizeof(TiePart));
}

/* Gives every tie of the type one of the colours. */
static __inline__ void SetColor(const int *index)
{
    Tie *tie = D_L28_00205194.p->ties;
    unsigned int i;

    for (i = 0; i < D_L28_00205194.p->numTies; i++) {
        tie->color = D_L28_0023C960[*index];
        tie = NextTie(tie);
    }
}

int Lvl10Color_Init__FP4Moby(Moby *self)
{
    ColorState *state = self->state;
    ColorParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[i]))
            return 0;
    }

    if (state->challenge != GadgetBotController_GetActiveChallengeId__Fv()) {
        state->challenge = GadgetBotController_GetActiveChallengeId__Fv();
        state->index = 0;
    }

    SetColor(&state->index);
    self->timer = 1.0f;
    state->index = 0;
    return 1;
}
