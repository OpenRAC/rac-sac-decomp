/* Arena1Controller_FixLinks__FP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the arena controller's links to other mobies and hands the three
 * spawners to their waves.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;             /* 0x00 */
} MobyLink;

typedef struct ArenaControllerParams {
    MobyLink link_00[8];    /* 0x00 */
    MobyLink link_20[8];    /* 0x20 */
    MobyLink link_40;       /* 0x40 */
    MobyLink link_44;       /* 0x44 */
    MobyLink link_48;       /* 0x48 */
    MobyLink link_4C;       /* 0x4C */
    MobyLink link_50;       /* 0x50 */
    MobyLink link_54;       /* 0x54 */
    MobyLink link_58;       /* 0x58 */
    MobyLink link_5C;       /* 0x5C */
    MobyLink link_60;       /* 0x60 */
    MobyLink spawners[3];   /* 0x64 */
} ArenaControllerParams;

struct Moby {
    char pad_00[0x54];
    ArenaControllerParams *params; /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void ArenaWave_SetSpawner__FP4Mobyi(Moby *spawner, int index);

void Arena1Controller_FixLinks__FP4Moby(Moby *self)
{
    ArenaControllerParams *params = self->params;
    unsigned int i;
    int j;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_58, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_40, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_44, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_48, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_4C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_50, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_54, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_5C, 0);
    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00[i], 0);
        MOBY_InitMobyLink__FP8MobyLinkb(&params->link_20[i], 0);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_60, 0);
    for (j = 0; j < 3; j++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->spawners[j], 0);
        ArenaWave_SetSpawner__FP4Mobyi(params->spawners[j].moby, j);
    }
}
