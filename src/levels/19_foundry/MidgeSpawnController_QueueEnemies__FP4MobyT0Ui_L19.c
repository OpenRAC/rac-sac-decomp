/* MidgeSpawnController_QueueEnemies__FP4MobyT0Ui -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for more midges; at most eight can wait in the queue.
 */

typedef struct SpawnState {
    char pad_00[8];
    unsigned int queued;            /* 0x08 */
} SpawnState;

typedef struct Moby {
    char pad_00[0x58];
    SpawnState *state;              /* 0x58 */
} Moby;

void MidgeSpawnController_QueueEnemies__FP4MobyT0Ui(Moby *self, Moby *sender, unsigned int count)
{
    SpawnState *state = self->state;
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (state->queued == 8) {
            return;
        }
        state->queued++;
    }
}
