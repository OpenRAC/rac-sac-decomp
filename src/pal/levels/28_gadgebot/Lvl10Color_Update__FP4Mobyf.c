/* Lvl10Color_Update__FP4Mobyf -- 292 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves on to the next colour when the player reaches the next trigger, and
 * blends the objects towards it in two seconds.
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

typedef struct ColorParams {
    const void *triggers[4];        /* 0x00 */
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

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const void *trigger);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

/* Ties have as many parts as they need, so the next one starts after them. */
static __inline__ Tie *NextTie(Tie *tie)
{
    return (Tie *)((char *)tie + sizeof(Tie)
                            + tie->numParts * sizeof(TiePart));
}

/* Gives every tie of the group one colour. */
static __inline__ void SetColor(unsigned int color)
{
    Tie *tie = D_L28_00205194.p->ties;
    unsigned int i;

    for (i = 0; i < D_L28_00205194.p->numTies; i++) {
        tie->color = color;
        tie = NextTie(tie);
    }
}

void Lvl10Color_Update__FP4Mobyf(Moby *self, float dt)
{
    ColorState *state = self->state;
    ColorParams *params = self->params;

    if (state->index != 4
        && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->triggers[state->index])) {
        self->timer = 0.0f;
        state->index++;
    }

    if (self->timer < 1.0f) {
        self->timer += 1.0f / 50.0f;
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        SetColor(MU_LerpColor__FUiUif(D_L28_0023C960[state->index - 1],
                                      D_L28_0023C960[state->index], self->timer));
    }
}
