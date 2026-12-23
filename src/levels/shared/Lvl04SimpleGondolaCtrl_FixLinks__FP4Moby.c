/* Lvl04SimpleGondolaCtrl_FixLinks__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links to the curves, the tie, the triggers and the moby that the
 * gondola controller uses.
 */

typedef struct CurveLink {
    int curve;                      /* 0x00 */
} CurveLink;

typedef struct TieLink {
    int tie;                        /* 0x00 */
} TieLink;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    int moby;                       /* 0x00 */
} MobyLink;

typedef struct GondolaCtrlParams {
    CurveLink curves[6];            /* 0x00 */
    TieLink tie;                    /* 0x18 */
    TriggerLink trigger;            /* 0x1C */
    char pad_20[0x14];
    TriggerLink secondTrigger;      /* 0x34 */
    char pad_38[8];
    MobyLink moby;                  /* 0x40 */
} GondolaCtrlParams;

typedef struct Moby {
    char pad_00[0x54];
    GondolaCtrlParams *params;      /* 0x54 */
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

unsigned int Lvl04SimpleGondolaCtrl_FixLinks__FP4Moby(Moby *self)
{
    GondolaCtrlParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 6; i++)
        MOBY_InitCurveLink__FP9CurveLink(&params->curves[i]);
    MOBY_InitTieLink__FP7TieLink(&params->tie);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->secondTrigger);
    return MOBY_InitMobyLink__FP8MobyLinkb(&params->moby, 0);
}
