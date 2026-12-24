/* MidgeSpawnController_FixLinks__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the spawner, alarm and midge links and counts the spawners and alarms in use.
 * A count is only written when an empty link ends its list, not when all eight are used.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct SpawnParams {
    MobyLink spawners[8];           /* 0x00 */
    MobyLink alarms[8];             /* 0x20 */
    float interval;                 /* 0x40 */
    MobyLink midge;                 /* 0x44 */
} SpawnParams;

typedef struct SpawnState {
    unsigned int spawnerCount;      /* 0x00 */
    unsigned int alarmCount;        /* 0x04 */
} SpawnState;

struct Moby {
    char pad_00[0x54];
    SpawnParams *params;            /* 0x54 */
    SpawnState *state;              /* 0x58 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void MidgeSpawnController_FixLinks__FP4Moby(Moby *self)
{
    SpawnParams *params = self->params;
    SpawnState *state = self->state;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->spawners[i], 0);
        if (params->spawners[i].moby == 0) {
            state->spawnerCount = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->alarms[i], 0);
        if (params->alarms[i].moby == 0) {
            state->alarmCount = i;
            break;
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->midge, 0);
}
