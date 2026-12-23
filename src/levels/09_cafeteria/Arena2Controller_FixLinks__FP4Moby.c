/* Arena2Controller_FixLinks__FP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves every link of the arena controller and numbers its wave spawners.
 */

typedef struct {
    struct Moby *moby;
} MobyLink;

typedef struct {
    void *tie;
} TieLink;

typedef struct {
    int trigger;
} TriggerLink;

typedef struct {
    MobyLink links_00[8]; /* 0x00 */
    MobyLink links_20[8]; /* 0x20 */
    TieLink ties_40[9]; /* 0x40 */
    MobyLink links_64[6]; /* 0x64 */
    TieLink ties_7C[7]; /* 0x7C */
    MobyLink link_98; /* 0x98 */
    MobyLink link_9C; /* 0x9C */
    MobyLink spawners[3]; /* 0xA0 */
    TriggerLink trigger_AC; /* 0xAC */
    TriggerLink trigger_B0; /* 0xB0 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params; /* 0x54 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void ArenaWave_SetSpawner__FP4Mobyi(Moby *spawner, int index);

void Arena2Controller_FixLinks__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;

    {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->links_00[i], 0);
            MOBY_InitMobyLink__FP8MobyLinkb(&params->links_20[i], 0);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 9; i++) {
            MOBY_InitTieLink__FP7TieLink(&params->ties_40[i]);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->links_64[i], 0);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 7; i++) {
            MOBY_InitTieLink__FP7TieLink(&params->ties_7C[i]);
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_9C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_98, 0);
    {
        int j;

        for (j = 0; j < 3; j++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->spawners[j], 0);
            ArenaWave_SetSpawner__FP4Mobyi(params->spawners[j].moby, j);
        }
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_AC);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_B0);
}
