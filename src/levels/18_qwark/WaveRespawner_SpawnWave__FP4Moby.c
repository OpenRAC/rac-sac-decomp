/* WaveRespawner_SpawnWave__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clones every enemy linked to the respawner.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;    /* 0x00 */
} TriggerLink;

typedef struct WaveRespawnerParams {
    MobyLink wave;              /* 0x00 */
    MobyLink stopper;           /* 0x04 */
    MobyLink counter;           /* 0x08 */
    unsigned int maxAlive;      /* 0x0C */
    float delay;                /* 0x10 */
    TriggerLink trigger;        /* 0x14 */
    char pad_18[0x20 - 0x18];
    MobyLink enemies[8];        /* 0x20 */
} WaveRespawnerParams;

typedef struct Moby {
    char pad_00[0x54];
    WaveRespawnerParams *params;    /* 0x54 */
} Moby;

extern Moby *LEVEL_CloneMoby__FP4Moby(Moby *moby);

void WaveRespawner_SpawnWave__FP4Moby(Moby *moby)
{
    WaveRespawnerParams *params = moby->params;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (params->enemies[i].moby == 0) {
            break;
        }
        LEVEL_CloneMoby__FP4Moby(params->enemies[i].moby);
    }
}
