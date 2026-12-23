/* Level06LabController_FixLinks__FP4Moby -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves every trigger, moby and tie link stored in the lab controller's
 * parameters.
 */

typedef struct TriggerLink {
    int trigger;
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct TieLink {
    int tie;
} TieLink;

typedef struct LabControllerParams {
    TriggerLink trigger_00;     /* 0x00 */
    MobyLink moby_04;           /* 0x04 */
    MobyLink mobys_08[2];       /* 0x08 */
    TriggerLink triggers_10[2]; /* 0x10 */
    MobyLink mobys_18[4];       /* 0x18 */
    TriggerLink triggers_28[2]; /* 0x28 */
    MobyLink mobys_30[2];       /* 0x30 */
    MobyLink mobys_38[2];       /* 0x38 */
    MobyLink mobys_40[7];       /* 0x40 */
    TriggerLink triggers_5C[2]; /* 0x5C */
    TieLink tie_64;             /* 0x64 */
    TieLink tie_68;             /* 0x68 */
    MobyLink moby_6C;           /* 0x6C */
    TriggerLink trigger_70;     /* 0x70 */
    MobyLink moby_74;           /* 0x74 */
    MobyLink moby_78;           /* 0x78 */
    MobyLink moby_7C;           /* 0x7C */
    MobyLink moby_80;           /* 0x80 */
    MobyLink moby_84;           /* 0x84 */
    MobyLink moby_88;           /* 0x88 */
    MobyLink moby_8C;           /* 0x8C */
    MobyLink moby_90;           /* 0x90 */
    MobyLink mobys_94[3];       /* 0x94 */
    MobyLink moby_A0;           /* 0xA0 */
    MobyLink moby_A4;           /* 0xA4 */
    MobyLink moby_A8;           /* 0xA8 */
    char pad_AC[4];             /* 0xAC */
    MobyLink moby_B0;           /* 0xB0 */
    MobyLink mobys_B4[2];       /* 0xB4 */
    MobyLink moby_BC;           /* 0xBC */
} LabControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    LabControllerParams *params; /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(MobyLink *links, unsigned int count);
extern void GU_SetupTriggerLinkArray__FP11TriggerLinkUi(TriggerLink *links, unsigned int count);

void Level06LabController_FixLinks__FP4Moby(Moby *self)
{
    LabControllerParams *params = self->params;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_00);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_70);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_74, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_84, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_88, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_8C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_90, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_78, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_A0, 0);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_08, 2);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi(params->triggers_10, 2);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_18, 4);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi(params->triggers_28, 2);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_30, 2);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_38, 2);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_40, 7);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi(params->triggers_5C, 2);
    MOBY_InitTieLink__FP7TieLink(&params->tie_64);
    MOBY_InitTieLink__FP7TieLink(&params->tie_68);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_6C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_7C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_80, 0);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_94, 3);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_A8, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_A4, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_B0, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_BC, 0);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(params->mobys_B4, 2);
}
