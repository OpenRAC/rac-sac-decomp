/* JackFightController_Init__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby and trigger links of the controller; fails when one is missing.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct JackFightParams {
    TriggerLink trigger_00;         /* 0x00 */
    MobyLink moby_04;               /* 0x04 */
    MobyLink moby_08;               /* 0x08 */
    TriggerLink trigger_0C;         /* 0x0C */
    MobyLink moby_10;               /* 0x10 */
    char pad_14[4];
    MobyLink moby_18;               /* 0x18 */
} JackFightParams;

typedef struct Moby {
    char pad_00[0x54];
    JackFightParams *params;        /* 0x54 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

int JackFightController_Init__FP4Moby(Moby *self)
{
    JackFightParams *params = self->params;

    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_04, 0)
        && MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_00)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_08, 0)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_10, 0)
        && MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_0C))
        return MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_18, 0) != 0;
    return 0;
}
