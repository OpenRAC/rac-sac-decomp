/* OperaController_Init__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the opera controller up: resolves its links and curves, stores the
 * inverse length of each curve's first segment, turns off the collision of
 * every tie whose byte at 0x60 is set, and resets the music state. Fails when a link cannot
 * be resolved.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct Tie {
    char pad_00[0x60];
    unsigned char unk_60;           /* 0x60 */
    char pad_61;
    unsigned char extraCount;       /* 0x62 */
    char pad_63;
    char extra[1][8];               /* 0x64 */
} Tie;

typedef struct TieGroup {
    char pad_00[0x10];
    Tie *ties;                      /* 0x10 */
    unsigned int count;             /* 0x14 */
} TieGroup;

typedef struct UberBOG {
    char pad_00[0x24];
    TieGroup *tieGroups;            /* 0x24 */
    unsigned int tieGroupCount;     /* 0x28 */
} UberBOG;

typedef struct ControllerParams {
    MobyLink screen;                /* 0x00 */
    MobyLink camera;                /* 0x04 */
    CurveLink bounds[3];            /* 0x08 */
} ControllerParams;

typedef struct ControllerState {
    float inverseLength[3];         /* 0x00 */
    unsigned int musicStep;         /* 0x0C */
    float musicPause;               /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x70];
    unsigned char blendCamera;      /* 0x88 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    ControllerParams *params;       /* 0x54 */
    ControllerState *state;         /* 0x58 */
} Moby;

extern UberBOG *G_UberBOG;
extern unsigned char g_moby_firstInit;
extern struct SoundStreamInstance *D_L18_00214208;
extern struct SoundStreamInstance *D_L18_0021420C;
extern unsigned char D_L18_002B8CAC;
extern unsigned char D_L18_002B8CAD;

extern float sqrtf(float x);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern void BOLTACTOR_EnableBoltSpews__Fb(int enable);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ float DistanceXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

/* A tie is followed by its extra words, so the next one has no fixed distance. */
static __inline__ Tie *NextTie(Tie *tie)
{
    return (Tie *)((char *)tie + 0x64 + tie->extraCount * 8);
}

int OperaController_Init__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->camera, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->screen, 0))
        return 0;
    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            if (!MOBY_InitCurveLink__FP9CurveLink(&params->bounds[i]))
                return 0;
            state->inverseLength[i] = 1.0f / DistanceXZ(&params->bounds[i].curve->points[0],
                                                        &params->bounds[i].curve->points[1]);
        }
    }
    state->musicStep = 0;
    state->musicPause = 0.0f;
    state->unk_14 = 0;
    {
        unsigned int i;

        for (i = 0; i < G_UberBOG->tieGroupCount; i++) {
            TieGroup *group = &G_UberBOG->tieGroups[i];
            Tie *tie = group->ties;
            unsigned int j;

            for (j = 0; j < group->count; j++) {
                if (tie->unk_60)
                    TIE_DisableCollision__FP3Tie(tie);
                tie = NextTie(tie);
            }
        }
    }
    D_L18_00214208 = 0;
    D_L18_0021420C = 0;
    if (g_moby_firstInit) {
        state->blendCamera = 1;
        self->mode = 6;
    } else {
        state->blendCamera = 0;
    }
    BOLTACTOR_EnableBoltSpews__Fb(0);
    if (!GLOBAL_GetFlagBit__FUiUc(0x1C, 4))
        D_L18_002B8CAC = 1;
    if (!GLOBAL_GetFlagBit__FUiUc(0x1C, 5))
        D_L18_002B8CAD = 1;
    return 1;
}
