/* Lvl01Intro_Init__FP4Moby -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the curves and mobys that the intro sequence uses and resets its
 * state. Outside the first initialisation the sequence starts in mode 6.
 * The results of the link calls are not used.
 */

#define NUM_GUARDS 3.0f

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CurveLink {
    void *curve;
} CurveLink;

typedef struct MobyLink {
    void *moby;
} MobyLink;

typedef struct IntroParams {
    CurveLink curves[4];            /* 0x00 */
    MobyLink leader;                /* 0x10 */
    MobyLink guards[3];             /* 0x14 */
    MobyLink hidden;                /* 0x20 */
} IntroParams;

typedef struct IntroState {
    char pad_00[0x6C];
    VEC3 unk_6C;
    int unk_78;
    int unk_7C;
    float turnSpeed;                /* 0x80 */
    float ambientScale;             /* 0x84 */
    unsigned char segment;          /* 0x88 */
    unsigned char ambientMode;      /* 0x89 */
} IntroState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x54 - 0x46];
    IntroParams *params;            /* 0x54 */
    IntroState *state;              /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern VEC3 g_zeroVec3;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ResetFollowCurve(IntroState *state)
{
    state->turnSpeed = 0.0f;
    state->segment = 0;
}

int Lvl01Intro_Init__FP4Moby(Moby *moby)
{
    IntroParams *params = moby->params;
    IntroState *state = moby->state;
    unsigned int i;

    if (!g_moby_firstInit) {
        moby->mode = 6;
    }
    MOBY_InitCurveLink__FP9CurveLink(&params->curves[0]);
    MOBY_InitCurveLink__FP9CurveLink(&params->curves[1]);
    MOBY_InitCurveLink__FP9CurveLink(&params->curves[2]);
    MOBY_InitCurveLink__FP9CurveLink(&params->curves[3]);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->hidden, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->leader, 0);
    for (i = 0; i < NUM_GUARDS; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->guards[i], 0);
    }
    CopyVec3(&state->unk_6C, &g_zeroVec3);
    state->ambientScale = 1.0f;
    state->unk_78 = 0;
    state->unk_7C = 0;
    ResetFollowCurve(state);
    state->ambientMode = 0;
    return 1;
}
