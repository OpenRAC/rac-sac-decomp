/* Arena2SwarmSpawner_TurnOnTubes__FP4MobyUifUi -- 160 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the first tubes of the spawner, closes the others and spawns the
 * swarms of the tubes that are now active.
 */

typedef struct TubeParams {
    char pad_00[0x8];
    unsigned int index;             /* 0x08 */
} TubeParams;

typedef struct SwarmSpawnerParams {
    char pad_00[0x10];
    struct Moby *tubes[4];          /* 0x10 */
} SwarmSpawnerParams;

typedef struct SwarmSpawnerState {
    char pad_00[0x4];
    float time;                     /* 0x04 */
    unsigned int unk_08;            /* 0x08 */
    char pad_0C[0xC];
    unsigned char tubeActive[4];    /* 0x18 */
} SwarmSpawnerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    SwarmSpawnerState *state;       /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern int D_L09_00292BF0;
extern void Arena2SwarmSpawner_SpawnSwarmsFromActiveTubes__FP4Moby(Moby *self);

void Arena2SwarmSpawner_TurnOnTubes__FP4MobyUifUi(Moby *self, unsigned int count, float time, unsigned int arg3)
{
    SwarmSpawnerState *state = self->state;
    SwarmSpawnerParams *params = (SwarmSpawnerParams *)self->params;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (count != 0) {
            state->tubeActive[i] = 1;
            if (params->tubes[i] != 0 && (params->tubes[i]->flags & 1)) {
                params->tubes[i]->mode = 5;
                ((TubeParams *)params->tubes[i]->params)->index = i;
            }
            count--;
        } else {
            params->tubes[i]->mode = 4;
        }
    }
    state->time = time;
    state->unk_08 = arg3;
    D_L09_00292BF0 = 500;
    Arena2SwarmSpawner_SpawnSwarmsFromActiveTubes__FP4Moby(self);
}
