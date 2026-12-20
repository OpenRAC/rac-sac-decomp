/* SwarmManager_KillAllBees__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the seven bee slots of the swarm state held at offset 0x58 of the
 * object; every slot with an object and a clear flag gets its object marked
 * with state 14, its slot value set to -1, and its flag set.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1B6348.c.
 */

typedef struct {
    int value;
    char pad[0x10];
} Slot;

typedef struct {
    char pad0[4];
    Slot slot[7];
    char *obj[7];
    char pad_ac[8];
    unsigned char flag[7];
} SwarmState;

void SwarmManager_KillAllBees__FP4Moby(void *self)
{
    SwarmState *state = *(SwarmState **)((char *)self + 0x58);
    unsigned int i = 0;

    do {
        char *object = state->obj[i];
        if (object != 0 && state->flag[i] == 0) {
            object[0x45] = 0x0E;
            state->slot[i].value = -1;
            state->flag[i] = 1;
            state->obj[i] = 0;
        }
        i++;
    } while (i < 7);
}
