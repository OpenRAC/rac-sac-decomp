/* SwarmManager_AllDead__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether no ordinary bee of the swarm is alive any more; bees of the
 * types 1 and 3 do not count.  The type of a bee is asked for twice.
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

static __inline__ int IsNotType(Moby *bee, int type)
{
    return ExplosiveBee_GetType__FP4Moby(bee) != type;
}

typedef struct {
    unsigned char value;
} Bool;

static __inline__ Bool IsOrdinary(Moby *bee)
{
    Bool result;

    result.value = 0;
    if (bee != 0 && IsNotType(bee, 3)) {
        result.value = IsNotType(bee, 1);
    }
    return result;
}

int SwarmManager_AllDead__FP4Moby(Moby *self)
{
    SwarmState *state = self->state;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (!state->dead[i]) {
            Moby *bee = state->bee[i];

            if (IsOrdinary(bee).value) {
                return 0;
            }
        }
    }
    return 1;
}
