/* SecurityLaserController_FixLinks__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a security laser controller: its lasers, the areas it
 * watches, and the enemy wave, generator and guard tied to it.
 */

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    void *trigger;                  /* 0x00 */
} TriggerLink;

typedef struct SecurityLaserControllerParams {
    TriggerLink areas[3];           /* 0x00 */
    MobyLink wave;                  /* 0x0C */
    MobyLink generator;             /* 0x10 */
    MobyLink lasers[11];            /* 0x14 */
    float damage;                   /* 0x40 */
    MobyLink guard;                 /* 0x44 */
} SecurityLaserControllerParams;

typedef struct SecurityLaserControllerState {
    int laserCount;                 /* 0x00 */
} SecurityLaserControllerState;

extern unsigned int GU_SetupMobyLinkArray__FP8MobyLinkUi(MobyLink *links, unsigned int count);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

void SecurityLaserController_FixLinks__FP4Moby(Moby *self)
{
    SecurityLaserControllerParams *params = self->params;
    SecurityLaserControllerState *state = self->state;

    state->laserCount = GU_SetupMobyLinkArray__FP8MobyLinkUi(params->lasers, 11);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->areas[0]);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->areas[1]);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->areas[2]);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->generator, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->guard, 0);
}
