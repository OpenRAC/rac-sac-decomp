/* Lvl07BoltMakerController_FixLinks__FP4Moby -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the level links of the bolt maker controller: ties, mobys and triggers.
 */

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;
} TriggerLink;

typedef struct TieLink {
    struct Tie *tie;
} TieLink;

typedef struct Params {
    TieLink ties_00[2];                     /* 0x00 */
    MobyLink mobys_08[2];                   /* 0x08 */
    MobyLink mobys_10[2];                   /* 0x10 */
    MobyLink moby_18;                       /* 0x18 */
    MobyLink moby_1C;                       /* 0x1C */
    MobyLink moby_20;                       /* 0x20 */
    MobyLink mobys_24[2];                   /* 0x24 */
    MobyLink moby_2C;                       /* 0x2C */
    MobyLink mobys_30[4];                   /* 0x30 */
    MobyLink mobys_40[2];                   /* 0x40 */
    TriggerLink trigger_48;                 /* 0x48 */
    MobyLink moby_4C;                       /* 0x4C */
    TriggerLink trigger_50;                 /* 0x50 */
    TriggerLink trigger_54;                 /* 0x54 */
    TriggerLink trigger_58;                 /* 0x58 */
} Params;

typedef struct Moby {
    char pad_00[0x54];
    struct Params *params;                  /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

void Lvl07BoltMakerController_FixLinks__FP4Moby(Moby *self)
{
    Params *params = self->params;

    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            MOBY_InitTieLink__FP7TieLink(&params->ties_00[i]);
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_08[i], 0);
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_10[i], 0);
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_18, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_1C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_20, 0);
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_24[i], 0);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 4; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_30[i], 0);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys_40[i], 0);
        }
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_48);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_50);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_4C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_2C, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_54);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_58);
}
