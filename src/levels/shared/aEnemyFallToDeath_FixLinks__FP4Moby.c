/* aEnemyFallToDeath_FixLinks__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby link and the eight trigger links of the parameters.
 */

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct EnemyFallToDeathParams {
    TriggerLink triggers[8];        /* 0x00 */
    MobyLink link;                  /* 0x20 */
} EnemyFallToDeathParams;

typedef struct Moby {
    char pad_00[0x54];
    EnemyFallToDeathParams *params; /* 0x54 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

void aEnemyFallToDeath_FixLinks__FP4Moby(Moby *self)
{
    EnemyFallToDeathParams *params = self->params;
    int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link, 0);
    for (i = 0; i < 8; i++)
        MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[i]);
}
