/* Lvl07GearEventCtrl_FixLinks__FP4Moby -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves all moby and trigger links in the parameters of the gear event.
 */

typedef struct MobyLink {
    void *moby;
} MobyLink;

typedef struct TriggerLink {
    void *trigger;
} TriggerLink;

typedef struct GearEventParams {
    MobyLink midge;             /* 0x00 */
    MobyLink midges[2];         /* 0x04 */
    TriggerLink trigger_0C;     /* 0x0C */
    MobyLink moby_10;           /* 0x10 */
    MobyLink moby_14;           /* 0x14 */
    MobyLink light;             /* 0x18 */
    MobyLink moby_1C;           /* 0x1C */
    MobyLink gears[3];          /* 0x20 */
    MobyLink moby_2C;           /* 0x2C */
    TriggerLink trigger_30;     /* 0x30 */
    TriggerLink trigger_34;     /* 0x34 */
    TriggerLink trigger_38;     /* 0x38 */
    TriggerLink trigger_3C;     /* 0x3C */
    MobyLink mobys_40[3];       /* 0x40 */
    MobyLink mobys_4C[3];       /* 0x4C */
} GearEventParams;

typedef struct Moby {
    char pad_00[0x54];
    GearEventParams *params;    /* 0x54 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

void Lvl07GearEventCtrl_FixLinks__FP4Moby(Moby *self)
{
    GearEventParams *params = self->params;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->midge, 0);
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->midges[i], 0);
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_14, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->light, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_10, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_2C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_1C, 0);
    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->gears[i], 0);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_40[i], 0);
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_4C[i], 0);
        }
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_0C);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_38);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_3C);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_30);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_34);
}
