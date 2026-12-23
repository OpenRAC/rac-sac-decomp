/* SwarmManager_ReportDeath__FP4MobyUi -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the slot of a bee that died; once every bee is dead a swarm marked for
 * it is destroyed.
 */

typedef struct BeeSlot {
    int target;                             /* 0x00 */
    char pad_04[0x10];
} BeeSlot;

typedef struct SwarmState {
    int field_00;
    BeeSlot slots[7];                       /* 0x04 */
    struct Moby *bees[7];                   /* 0x90 */
    int beeCount;                           /* 0xAC */
    struct Moby *mine;                      /* 0xB0 */
    unsigned char dead[7];                  /* 0xB4 */
    unsigned char destroyWhenDead;          /* 0xBB */
    int field_BC;
    int field_C0;                           /* 0xC0 */
} SwarmState;

typedef struct Moby {
    char pad_00[0x58];
    SwarmState *state;                      /* 0x58 */
} Moby;

extern int ExplosiveBee_GetType__FP4Moby(Moby *bee);
extern int SwarmManager_AllDead__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void SwarmManager_ReportDeath__FP4MobyUi(Moby *self, unsigned int slot)
{
    SwarmState *state = self->state;

    state->beeCount--;
    if (ExplosiveBee_GetType__FP4Moby(state->bees[slot]) == 1) state->field_C0 = -1;
    state->slots[slot].target = -1;
    state->dead[slot] = 1;
    state->bees[slot] = 0;
    if (state->destroyWhenDead && SwarmManager_AllDead__FP4Moby(self))
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
