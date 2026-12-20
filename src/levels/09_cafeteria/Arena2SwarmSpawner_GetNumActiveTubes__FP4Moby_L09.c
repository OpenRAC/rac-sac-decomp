/* Arena2SwarmSpawner_GetNumActiveTubes__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the nonzero flag bytes among the four tube slots of the swarm spawner.
 */

struct SpawnerData {
    char pad_00[0x18];
    unsigned char tubeActive[4];    /* 0x18 */
};

struct SpawnerMoby {
    char pad_00[0x58];
    struct SpawnerData *data;       /* 0x58 */
};

int Arena2SwarmSpawner_GetNumActiveTubes__FP4Moby(struct SpawnerMoby *self)
{
    struct SpawnerData *data = self->data;
    int count = 0;
    unsigned int i = 0;

    do {
        if (data->tubeActive[i] != 0)
            count++;
        i++;
    } while (i < 4);
    return count;
}
