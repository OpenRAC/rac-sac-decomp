/* HighStakesGBController_FixLinks__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves every moby link in the controller parameters: the paired lists of eight,
 * the list of six and the single links behind it.
 */

typedef struct MobyLink {
    void *moby;                     /* 0x00 */
} MobyLink;

typedef struct ControllerParams {
    MobyLink link_00[8];            /* 0x00 */
    MobyLink link_20[8];            /* 0x20 */
    MobyLink link_40[6];            /* 0x40 */
    MobyLink link_58;               /* 0x58 */
    MobyLink link_5C;               /* 0x5C */
    MobyLink link_60;               /* 0x60 */
    MobyLink link_64;               /* 0x64 */
    MobyLink link_68;               /* 0x68 */
    MobyLink link_6C;               /* 0x6C */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void HighStakesGBController_FixLinks__FP4Moby(Moby *moby)
{
    ControllerParams *params = moby->params;
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00[i], 0);
        MOBY_InitMobyLink__FP8MobyLinkb(&params->link_20[i], 0);
    }
    for (j = 0; j < 6; j++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->link_40[j], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_58, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_5C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_60, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_64, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_68, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_6C, 0);
}
