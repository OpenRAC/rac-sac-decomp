/* Arena5Controller_FixLinks__FP4Moby -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves every moby, path and trigger link in the arena controller's parameters
 * and tells each wave which spawner it is.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CurveLink {
    int curve;                      /* 0x00 */
} CurveLink;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct ControllerParams {
    MobyLink links_00[8];           /* 0x00 */
    MobyLink links_20[8];           /* 0x20 */
    char pad_40[0x20];
    MobyLink links_60[6];           /* 0x60 */
    MobyLink floors[4];             /* 0x78 */
    MobyLink cannons[2];            /* 0x88 */
    MobyLink turrets[2];            /* 0x90 */
    MobyLink spawner;               /* 0x98 */
    MobyLink waves[3];              /* 0x9C */
    CurveLink paths[12];            /* 0xA8 */
    MobyLink links_D8[6];           /* 0xD8 */
    TriggerLink trigger_F0;         /* 0xF0 */
    TriggerLink trigger_F4;         /* 0xF4 */
    TriggerLink trigger_F8;         /* 0xF8 */
    MobyLink bees_FC;               /* 0xFC */
    MobyLink bees_100;              /* 0x100 */
} ControllerParams;

struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void ArenaWave_SetSpawner__FP4Mobyi(Moby *moby, int index);

void Arena5Controller_FixLinks__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->turrets[0], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->turrets[1], 0);
    {
        MobyLink *firstLinks = params->links_00;
        MobyLink *secondLinks = params->links_20;
        unsigned int i;

        for (i = 0; i < 8; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&firstLinks[i], 0);
            MOBY_InitMobyLink__FP8MobyLinkb(&secondLinks[i], 0);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 6; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->links_60[i], 0);
    }
    {
        unsigned int i;

        for (i = 0; i < 4; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->floors[i], 0);
    }
    {
        unsigned int i;

        for (i = 0; i < 2; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->cannons[i], 0);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->spawner, 0);
    {
        int i;

        for (i = 0; i < 3; i++) {
            MOBY_InitMobyLink__FP8MobyLinkb(&params->waves[i], 0);
            ArenaWave_SetSpawner__FP4Mobyi(params->waves[i].moby, i);
        }
    }
    {
        int i;

        for (i = 0; i < 12; i++)
            MOBY_InitCurveLink__FP9CurveLink(&params->paths[i]);
    }
    {
        int i;

        for (i = 0; i < 6; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->links_D8[i], 0);
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_F0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_F4);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_F8);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->bees_FC, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->bees_100, 0);
}
