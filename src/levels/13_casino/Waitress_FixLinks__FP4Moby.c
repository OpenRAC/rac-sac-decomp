/* Waitress_FixLinks__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the level links of a waitress: her navigation, controller, partners,
 * curves and triggers.
 */

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;
} TriggerLink;

typedef struct CurveLink {
    struct Curve *curve;
} CurveLink;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct Params {
    Navigate navigate;                      /* 0x00 */
    MobyLink controller;                    /* 0x34 */
    CurveLink curve_38;                     /* 0x38 */
    MobyLink mobys_3C[2];                   /* 0x3C */
    CurveLink curves_44[6];                 /* 0x44 */
    TriggerLink triggers_5C[6];             /* 0x5C */
    TriggerLink triggers_74[2];             /* 0x74 */
    TriggerLink trigger_7C;                 /* 0x7C */
} Params;

typedef struct Moby {
    char pad_00[0x54];
    struct Params *params;                  /* 0x54 */
} Moby;

extern void Navigate_FixLinks__FP8Navigate(Navigate *navigate);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(MobyLink *links, unsigned int count);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

void Waitress_FixLinks__FP4Moby(Moby *self)
{
    Params *params = self->params;

    Navigate_FixLinks__FP8Navigate(&params->navigate);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->controller, 0);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_3C, 2);
    MOBY_InitCurveLink__FP9CurveLink(&params->curve_38);
    {
        int i;

        for (i = 0; i < 6; i++) {
            MOBY_InitCurveLink__FP9CurveLink(&params->curves_44[i]);
            MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers_5C[i]);
        }
    }
    {
        int i;

        for (i = 0; i < 2; i++) {
            MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers_74[i]);
        }
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_7C);
}
