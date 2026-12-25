/* SwarmManager_AddBee__FP4MobyT0Ui -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a bee into a slot of the swarm and marks the slot as alive.  A bee of
 * type 1 is also remembered as the special one, and its slot value is cleared.
 */

typedef struct Moby Moby;

typedef struct {
    int value;                  /* 0x00 */
    char pad_04[0x10];
} SwarmSlot;                    /* 0x14 */

typedef struct {
    void *owner;                /* 0x00 */
    SwarmSlot slot[7];          /* 0x04 */
    Moby *bee[7];               /* 0x90 */
    unsigned int nextBee;       /* 0xAC */
    Moby *hive;                 /* 0xB0 */
    unsigned char dead[7];      /* 0xB4 */
    char pad_BB[0x5];
    unsigned int queen;         /* 0xC0 */
} SwarmState;

struct Moby {
    char pad_00[0x58];
    SwarmState *state;          /* 0x58 */
};

extern int ExplosiveBee_GetType__FP4Moby(Moby *bee);

void SwarmManager_AddBee__FP4MobyT0Ui(Moby *self, Moby *bee, unsigned int index)
{
    SwarmState *state = self->state;

    state->dead[index] = 0;
    state->bee[index] = bee;
    if (ExplosiveBee_GetType__FP4Moby(bee) == 1) {
        state->queen = index;
        state->slot[index].value = -1;
    }
}
