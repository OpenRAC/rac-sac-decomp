/* CutCamera_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a cut camera and, when it is tied to an enemy wave,
 * registers its activation with that wave.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;               /* +0x54 */
    void *state;                /* +0x58 */
} Moby;

typedef struct TriggerLink {
    int trigger;
} TriggerLink;

typedef struct CurveLink {
    void *curve;
} CurveLink;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct CutCameraParams {
    int unk_00;
    TriggerLink trigger;        /* +0x04 */
    CurveLink curve;            /* +0x08 */
    MobyLink target;            /* +0x0C */
    char pad_10[0x38];
    MobyLink wave;              /* +0x48 */
} CutCameraParams;

typedef struct CutCameraState {
    char pad_00[0x1C];
    unsigned char active;       /* +0x1C */
} CutCameraState;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void CutCamera_Activate__FP4Moby(Moby *moby);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));

int CutCamera_Init__FP4Moby(Moby *moby)
{
    CutCameraParams *params = moby->params;
    CutCameraState *state = moby->state;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    MOBY_InitCurveLink__FP9CurveLink(&params->curve);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0);
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, moby, CutCamera_Activate__FP4Moby);
    }
    state->active = 0;
    return 1;
}
