/* CasinoController_FixLinks__FP4Moby -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the links in the casino controller's parameters, stored as ids in the
 * level, into pointers. The results of the link calls are not used.
 */

typedef struct CurveLink {
    unsigned int id;                /* 0x00 */
} CurveLink;

typedef struct MobyLink {
    unsigned int id;                /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    unsigned int id;                /* 0x00 */
} TriggerLink;

typedef struct Navigate {
    char pad_00[0x34];
    MobyLink controller;            /* 0x34 */
} Navigate;

typedef struct CasinoControllerParams {
    Navigate navigate;              /* 0x00 */
    CurveLink curves[4];            /* 0x38 */
    MobyLink link_48;               /* 0x48 */
    TriggerLink triggers[5];        /* 0x4C */
    TriggerLink trigger_60;         /* 0x60 */
    MobyLink link_64;               /* 0x64 */
    MobyLink link_68;               /* 0x68 */
    MobyLink link_6C;               /* 0x6C */
    MobyLink link_70;               /* 0x70 */
    TriggerLink trigger_74;         /* 0x74 */
    MobyLink link_78;               /* 0x78 */
    MobyLink link_7C;               /* 0x7C */
    MobyLink link_80;               /* 0x80 */
    MobyLink link_84;               /* 0x84 */
    MobyLink link_88;               /* 0x88 */
    MobyLink link_8C;               /* 0x8C */
    MobyLink link_90;               /* 0x90 */
    MobyLink link_94;               /* 0x94 */
    MobyLink link_98;               /* 0x98 */
    TriggerLink trigger_9C;         /* 0x9C */
    MobyLink link_A0;               /* 0xA0 */
} CasinoControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    CasinoControllerParams *params; /* 0x54 */
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int GU_SetupTriggerLinkArray__FP11TriggerLinkUi(TriggerLink *links, unsigned int count);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void Navigate_FixLinks__FP8Navigate(Navigate *navigate);

void CasinoController_FixLinks__FP4Moby(Moby *self)
{
    CasinoControllerParams *params = self->params;
    int i;

    for (i = 0; i < 4; i++)
        MOBY_InitCurveLink__FP9CurveLink(&params->curves[i]);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_48, 0);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi(params->triggers, 5);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_60);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_6C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_64, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_68, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_70, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_74);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_78, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->navigate.controller, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_7C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_80, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_84, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_88, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_8C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_90, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_94, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_98, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_9C);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_A0, 0);
    Navigate_FixLinks__FP8Navigate(&params->navigate);
}
