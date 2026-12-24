/* EnemyWave_FixLinks__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the wave's state and resolves the trigger and moby links of its
 * parameters.
 */

struct TriggerLink {
    int trigger;
};

struct MobyLink {
    void *moby;
};

typedef struct EnemyWaveParams {
    struct MobyLink blocker;    /* 0x00 */
    struct TriggerLink trigger; /* 0x04 */
    struct MobyLink starter;    /* 0x08 */
    float delay;                /* 0x0C */
    float randomDelay;          /* 0x10 */
    struct MobyLink spawner;    /* 0x14 */
} EnemyWaveParams;

typedef struct Moby {
    char pad_00[0x54];
    EnemyWaveParams *params;    /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

void EnemyWave_FixLinks__FP4Moby(Moby *self)
{
    EnemyWaveParams *params;

    memset(self->state, 0, 0x6C);
    params = self->params;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->starter, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->blocker, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->spawner, 0);
}
