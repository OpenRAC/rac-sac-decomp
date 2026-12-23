/* SnowboardHelpController_Init__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the section and trigger links of the snowboard help controller and
 * forgets the two help texts it shows.
 */

typedef struct MobyLink { void *moby; } MobyLink;
typedef struct TriggerLink { void *trigger; } TriggerLink;

typedef struct SnowboardHelpParams {
    MobyLink section1;              /* 0x00 */
    TriggerLink trigger1;           /* 0x04 */
    MobyLink section2;              /* 0x08 */
    MobyLink bigAirSection;         /* 0x0C */
    TriggerLink bigAirTrigger;      /* 0x10 */
    TriggerLink trigger2;           /* 0x14 */
    TriggerLink trigger3;           /* 0x18 */
} SnowboardHelpParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x54 - 0x46];
    SnowboardHelpParams *params;    /* 0x54 */
} Moby;

typedef struct MobyRef {
    Moby *moby;
} MobyRef;

extern MobyRef D_L08_001F0590;
extern unsigned char g_moby_firstInit;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

int SnowboardHelpController_Init__FP4Moby(Moby *self)
{
    SnowboardHelpParams *params;

    D_L08_001F0590.moby = self;
    params = self->params;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->section1, 0))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger1))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->section2, 0))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger2))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger3))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->bigAirSection, 0))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->bigAirTrigger))
        return 0;

    self->mode = g_moby_firstInit;
    HUDHELP_ForgetHelpWasShown__Fi(-0x191);
    HUDHELP_ForgetHelpWasShown__Fi(-0xF7);
    return 1;
}
