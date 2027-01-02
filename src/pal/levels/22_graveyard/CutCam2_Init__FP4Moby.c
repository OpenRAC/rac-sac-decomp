/* CutCam2_Init__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resolves the links of a cut camera, hooks it to its enemy wave and converts
 * its per-second speeds to per-frame ones. Always returns 1.
 */

typedef struct Moby Moby;
typedef struct TriggerLink { int trigger; } TriggerLink;
typedef struct CurveLink { void *curve; } CurveLink;
typedef struct MobyLink { Moby *moby; } MobyLink;

typedef struct CutCam2Params {
    char pad_00[0x04];
    TriggerLink trigger;        /* 0x04 */
    CurveLink path;             /* 0x08 */
    MobyLink target;            /* 0x0C */
    char pad_10[0x04];
    MobyLink wave;              /* 0x14 */
    char pad_18[0x04];
    float damping;              /* 0x1C */
    float stiffness;            /* 0x20 */
    float unk_24;               /* 0x24 */
    float speed;                /* 0x28 */
} CutCam2Params;

typedef struct CutCam2State {
    char pad_00[0x20];
    unsigned char needsInstall; /* 0x20 */
    char pad_21[0x03];
    float damping;              /* 0x24 */
    float stiffness;            /* 0x28 */
    float unk_2C;               /* 0x2C */
    float speed;                /* 0x30 */
} CutCam2State;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x0E];
    CutCam2Params *params;      /* 0x54 */
    CutCam2State *state;        /* 0x58 */
};

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*activate)(Moby *));
extern void CutCam2_Activate__FP4Moby(Moby *camera);

int CutCam2_Init__FP4Moby(Moby *moby)
{
    CutCam2Params *params = moby->params;
    CutCam2State *state = moby->state;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    MOBY_InitCurveLink__FP9CurveLink(&params->path);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0);
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, moby, CutCam2_Activate__FP4Moby);
    }
    state->needsInstall = 0;
    state->stiffness = params->stiffness;
    state->damping = params->damping;
    state->unk_2C = params->unk_24 * (1.0f / 25.0f);
    state->speed = params->speed * (1.0f / 25.0f);
    moby->mode = 0;
    return 1;
}
