/* Arena4Drain_FixLinks__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links to the drain's four cover pieces and to its moby.
 */

typedef struct TieLink {
    void *tie;                  /* 0x00 */
} TieLink;

typedef struct MobyLink {
    void *moby;                 /* 0x00 */
} MobyLink;

typedef struct DrainParams {
    TieLink covers[4];          /* 0x00 */
    MobyLink unk_10;            /* 0x10 */
} DrainParams;

typedef struct Moby {
    char pad_00[0x54];
    DrainParams *params;        /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void Arena4Drain_FixLinks__FP4Moby(Moby *self)
{
    DrainParams *params = self->params;
    int i;

    for (i = 0; i < 4; i++)
        MOBY_InitTieLink__FP7TieLink(&params->covers[i]);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_10, 0);
}
