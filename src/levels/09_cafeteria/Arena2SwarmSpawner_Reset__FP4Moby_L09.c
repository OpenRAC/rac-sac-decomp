/* Arena2SwarmSpawner_Reset__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the four swarm tubes: marks each tube's state byte and deactivates
 * the tube in its slot.
 */

typedef struct SwarmTube {
    char pad_00[0x45];
    unsigned char state;            /* 0x45 */
} SwarmTube;

typedef struct SwarmTubeSet {
    char pad_00[0x10];
    SwarmTube *tubes[4];            /* 0x10 */
} SwarmTubeSet;

typedef struct Moby {
    char pad_00[0x54];
    SwarmTubeSet *set;              /* 0x54 */
} Moby;

extern void Arena2SwarmSpawner_Deactivate__FP4MobyUi(Moby *self, unsigned int index);

void Arena2SwarmSpawner_Reset__FP4Moby(Moby *self)
{
    unsigned int i;
    SwarmTube **slot;

    i = 0;
    slot = self->set->tubes;
    do {
        (*slot)->state = 4;
        Arena2SwarmSpawner_Deactivate__FP4MobyUi(self, i);
        i++;
        slot++;
    } while (i < 4);
}
