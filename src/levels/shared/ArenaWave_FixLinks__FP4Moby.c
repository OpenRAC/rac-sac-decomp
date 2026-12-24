/* ArenaWave_FixLinks__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the wave's links and counts its spawners up to the first empty one.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct ArenaWaveParams {
    int unk_00;
    MobyLink link_04;               /* 0x04 */
    char pad_08[0x8];
    MobyLink link_10;               /* 0x10 */
    MobyLink link_14;               /* 0x14 */
    MobyLink spawners[12];          /* 0x18 */
} ArenaWaveParams;

typedef struct ArenaWaveState {
    int numSpawners;                /* 0x00 */
} ArenaWaveState;

typedef struct Moby {
    char pad_00[0x54];
    ArenaWaveParams *params;        /* 0x54 */
    ArenaWaveState *state;          /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);

void ArenaWave_FixLinks__FP4Moby(Moby *self)
{
    ArenaWaveParams *params = self->params;
    ArenaWaveState *state = self->state;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_10, 0);
    state->numSpawners = 0;
    for (i = 0; i < 12; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->spawners[i], 0);
        if (params->spawners[i].moby != 0) {
            state->numSpawners++;
        } else {
            break;
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_14, 0);
}
