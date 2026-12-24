/* ArenaTeleportTrap_FixLinks__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the trap's two triggers and its teleport targets, and counts the targets up to
 * the first empty one.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct TeleportTrapParams {
    TriggerLink trigger;            /* 0x00 */
    TriggerLink deathTrigger;       /* 0x04 */
    char pad_08[0x5];
    unsigned char numTargets;       /* 0x0D */
    char pad_0E[0x2];
    MobyLink targets[4];            /* 0x10 */
} TeleportTrapParams;

typedef struct Moby {
    char pad_00[0x54];
    TeleportTrapParams *params;     /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);

void ArenaTeleportTrap_FixLinks__FP4Moby(Moby *self)
{
    TeleportTrapParams *params = self->params;
    unsigned int i;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->deathTrigger);
    for (i = 0; i < 4; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->targets[i], 0);
        if (params->targets[i].moby != 0) {
            params->numTargets++;
        } else {
            break;
        }
    }
}
