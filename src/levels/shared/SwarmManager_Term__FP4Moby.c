/* SwarmManager_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the bees of the swarm, takes the swarm off the count of living ones
 * and destroys its hive.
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

typedef struct {
    unsigned int count;
} SwarmCount;

extern SwarmCount D_L03_002966B4;

extern void SwarmManager_KillAllBees__FP4Moby(Moby *self);
extern void BeeMine_Destory__FP4Moby(Moby *hive);

void SwarmManager_Term__FP4Moby(Moby *self)
{
    SwarmState *state = self->state;

    SwarmManager_KillAllBees__FP4Moby(self);
    D_L03_002966B4.count--;
    if (state->hive != 0) {
        BeeMine_Destory__FP4Moby(state->hive);
    }
}
