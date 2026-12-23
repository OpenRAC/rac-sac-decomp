/* DanceCupidEvent_Init__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the object links of the cupid event and hides the two statues that
 * are only shown later.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct CupidEventParams {
    MobyLink controller;  /* 0x00 */
    MobyLink cupid;       /* 0x04 */
    MobyLink guests[5];   /* 0x08 */
    MobyLink unk_1C;      /* 0x1C */
    MobyLink unk_20;      /* 0x20 */
    MobyLink unk_24;      /* 0x24 */
    MobyLink statueA;     /* 0x28 */
    MobyLink statueB;     /* 0x2C */
} CupidEventParams;

typedef struct CupidEventState {
    int step;             /* 0x00 */
} CupidEventState;

struct Moby {
    char pad_00[0x4C];
    void *object;              /* 0x4C */
    char pad_50[4];
    CupidEventParams *params;  /* 0x54 */
    CupidEventState *state;    /* 0x58 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

static __inline__ void HideMoby(Moby *moby)
{
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
    }
}

int DanceCupidEvent_Init__FP4Moby(Moby *self)
{
    CupidEventParams *params = self->params;
    CupidEventState *state = self->state;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->controller, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->cupid, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->statueA, 0);
    HideMoby(params->statueA.moby);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->statueB, 0);
    HideMoby(params->statueB.moby);
    state->step = 0;
    for (i = 0; i < 5; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->guests[i], 0);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_1C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_20, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_24, 0);
    return 1;
}
