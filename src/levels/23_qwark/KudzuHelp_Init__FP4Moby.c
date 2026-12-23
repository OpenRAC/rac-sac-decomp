/* KudzuHelp_Init__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the triggers and mobys that the help messages of the Kudzu fight use and clears
 * the progress of the help. Fails when one of them is missing.
 */

typedef struct TriggerLink {
    int trigger;                            /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;                      /* 0x00 */
} MobyLink;

typedef struct KudzuHelpParams {
    TriggerLink unk_00;                     /* 0x00 */
    TriggerLink unk_04;                     /* 0x04 */
    TriggerLink unk_08;                     /* 0x08 */
    TriggerLink unk_0C;                     /* 0x0C */
    MobyLink unk_10;                        /* 0x10 */
    MobyLink unk_14;                        /* 0x14 */
    TriggerLink unk_18;                     /* 0x18 */
    MobyLink unk_1C;                        /* 0x1C */
    TriggerLink unk_20[4];                  /* 0x20 */
    TriggerLink unk_30;                     /* 0x30 */
    TriggerLink unk_34;                     /* 0x34 */
    TriggerLink unk_38;                     /* 0x38 */
} KudzuHelpParams;

typedef struct KudzuHelpState {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    unsigned char unk_08;                   /* 0x08 */
    unsigned char unk_09;                   /* 0x09 */
} KudzuHelpState;

typedef struct Moby {
    char pad_00[0x54];
    KudzuHelpParams *params;                /* 0x54 */
    KudzuHelpState *state;                  /* 0x58 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int KudzuHelp_Init__FP4Moby(Moby *self)
{
    KudzuHelpParams *params = self->params;
    KudzuHelpState *state = self->state;
    int i;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_00)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_04)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_08)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_0C)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_10, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_14, 0)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_18)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_1C, 0)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_30)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_34)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_38)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_20[i])) {
            return 0;
        }
    }
    state->unk_00 = 0;
    state->unk_08 = 0;
    state->unk_04 = 0;
    state->unk_09 = 0;
    return 1;
}
