/* Arena4Controller_FixLinks__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby links in the arena controller's parameters and gives
 * each of the three wave spawners its number.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                 /* 0x00 */
} MobyLink;

typedef struct ControllerParams {
    MobyLink unk_00[8];         /* 0x00 */
    MobyLink unk_20[8];         /* 0x20 */
    MobyLink unk_40[6];         /* 0x40 */
    MobyLink unk_58;            /* 0x58 */
    MobyLink unk_5C;            /* 0x5C */
    MobyLink unk_60;            /* 0x60 */
    MobyLink unk_64;            /* 0x64 */
    MobyLink unk_68;            /* 0x68 */
    MobyLink spawners[3];       /* 0x6C */
} ControllerParams;

struct Moby {
    char pad_00[0x54];
    ControllerParams *params;   /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void ArenaWave_SetSpawner__FP4Mobyi(Moby *moby, int index);

void Arena4Controller_FixLinks__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;

    {
        int i;

        for (i = 0; i < 6; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_40[i], 0);
    }
    {
        int i;

        for (i = 0; i < 8; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_00[i], 0);
            MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_20[i], 0);
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_58, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_5C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_68, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_60, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_64, 0);
    {
        int i;

        for (i = 0; i < 3; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->spawners[i], 0);
            ArenaWave_SetSpawner__FP4Mobyi(params->spawners[i].moby, i);
        }
    }
}
