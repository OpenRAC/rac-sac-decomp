/* Arena2SwarmSpawner_FixLinks__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the spawner's four tube ties, its four tube mobys and
 * the moby it targets.
 */

typedef struct TieLink {
    struct Tie *tie;
} TieLink;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct SwarmSpawnerParams {
    TieLink ties[4];                /* 0x00 */
    MobyLink tubes[4];              /* 0x10 */
    MobyLink target;                /* 0x20 */
} SwarmSpawnerParams;

typedef struct Moby {
    char pad_00[0x54];
    SwarmSpawnerParams *params;     /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void Arena2SwarmSpawner_FixLinks__FP4Moby(Moby *self)
{
    SwarmSpawnerParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        MOBY_InitTieLink__FP7TieLink(&params->ties[i]);
    }
    for (i = 0; i < 4; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->tubes[i], 0);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0);
}
