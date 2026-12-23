/* SwarmManager_Init__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the seven swarm slots of the manager and clears its counters.
 */

typedef struct SwarmSlot {
    int id;                             /* 0x00 */
    char pad_04[0x10];
} SwarmSlot;

typedef struct SwarmState {
    int unk_00;
    SwarmSlot slots[7];                 /* 0x04 */
    void *objects[7];                   /* 0x90 */
    int unk_AC;                         /* 0xAC */
    int unk_B0;                         /* 0xB0 */
    unsigned char flags[7];             /* 0xB4 */
    unsigned char unk_BB;               /* 0xBB */
    int unk_BC;                         /* 0xBC */
} SwarmState;

typedef struct Moby {
    char pad_00[0x58];
    SwarmState *state;                  /* 0x58 */
} Moby;

int SwarmManager_Init__FP4Moby(Moby *moby)
{
    SwarmState *state = moby->state;
    int i;

    for (i = 0; i != 7; i++) {
        state->slots[i].id = -1;
        state->objects[i] = 0;
        state->flags[i] = 0;
    }
    state->unk_BC = 0;
    state->unk_AC = 0;
    state->unk_B0 = 0;
    state->unk_BB = 0;
    return 1;
}
