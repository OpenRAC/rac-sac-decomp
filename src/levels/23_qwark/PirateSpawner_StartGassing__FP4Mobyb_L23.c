/* PirateSpawner_StartGassing__FP4Mobyb -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the smoke of a pirate spawner, before it spawns a group of pirates or
 * lets out its gas.
 */

typedef struct PirateSpawnerParams {
    char pad_00[0x6E];
    unsigned char spawnsPerGroup;   /* 0x6E */
} PirateSpawnerParams;

typedef struct PirateSpawnerState {
    char pad_00[0x14];
    float emitCarry;                /* 0x14 */
    float radius;                   /* 0x18 */
    float radiusSpeed;              /* 0x1C */
    unsigned int sound;             /* 0x20 */
    unsigned char spawning;         /* 0x24 */
    unsigned char spawnsLeft;       /* 0x25 */
} PirateSpawnerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x54 - 0x47];
    PirateSpawnerParams *params;    /* 0x54 */
    PirateSpawnerState *state;      /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
} Moby;

void PirateSpawner_StartGassing__FP4Mobyb(Moby *self, unsigned char spawning)
{
    PirateSpawnerParams *params = self->params;
    PirateSpawnerState *state = self->state;

    self->mode = 1;
    self->phase = 0;
    self->timer = 0.0f;
    state->spawning = spawning;
    state->emitCarry = 0.0f;
    state->radius = 2.5f;
    state->radiusSpeed = 0.0f;
    state->spawnsLeft = params->spawnsPerGroup;
}
