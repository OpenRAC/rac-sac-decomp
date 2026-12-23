/* Level01UberDoorUnlockLogic_Init__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the door links of the unlock logic object and picks its starting
 * mode from the number of linked doors.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct TriggerLink {
    int trigger;
} TriggerLink;

typedef struct UberDoorParams {
    MobyLink doors[12];         /* 0x00 */
    MobyLink field_30;          /* 0x30 */
    MobyLink field_34;          /* 0x34 */
    TriggerLink trigger;        /* 0x38 */
    unsigned char field_3C;     /* 0x3C */
} UberDoorParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x54 - 0x47];
    UberDoorParams *params;     /* 0x54 */
    char pad_58[0x70 - 0x58];
    int target;                 /* 0x70 */
};

extern unsigned int GU_SetupMobyLinkArray__FP8MobyLinkUi(MobyLink *links, unsigned int count);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

int Level01UberDoorUnlockLogic_Init__FP4Moby(Moby *self)
{
    UberDoorParams *params = self->params;

    self->phase = GU_SetupMobyLinkArray__FP8MobyLinkUi(params->doors, 12);
    if (self->phase != 0)
        self->mode = 1;
    else
        self->mode = 0;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->field_30, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->field_34, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    params->field_3C = 0;
    if (params->field_30.moby != 0)
        self->target = 0;
    return 1;
}
