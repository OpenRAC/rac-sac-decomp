/* Arena4WaveHazards_Init__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links to the sudzers, the showers and the dryers of a wave.
 * The results of resolving them are not used.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct WaveHazardsParams {
    MobyLink sudzers[9];            /* 0x00 */
    MobyLink dryers[3];             /* 0x24 */
    MobyLink showers[3];            /* 0x30 */
} WaveHazardsParams;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int Arena4WaveHazards_Init__FP4Moby(Moby *self)
{
    WaveHazardsParams *params = self->params;
    int i;

    for (i = 0; i < 9; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->sudzers[i], 0);
    for (i = 0; i < 3; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->showers[i], 0);
    for (i = 0; i < 3; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->dryers[i], 0);
    return 1;
}
