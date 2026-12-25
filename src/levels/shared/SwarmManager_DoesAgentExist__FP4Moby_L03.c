/* SwarmManager_DoesAgentExist__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of the living bees of the swarm is an agent (type 3).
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

int SwarmManager_DoesAgentExist__FP4Moby(Moby *self)
{
    SwarmState *state = self->state;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (!state->dead[i] && state->bee[i] != 0 && ExplosiveBee_GetType__FP4Moby(state->bee[i]) == 3) {
            return 1;
        }
    }
    return 0;
}
