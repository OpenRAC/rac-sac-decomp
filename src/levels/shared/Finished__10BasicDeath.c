/* Finished__10BasicDeath -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the moby once its death has played and reports that no state follows.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicDeath {
    int unk_00;
    StateMachine *machine;   /* 0x04 */
} BasicDeath;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

int Finished__10BasicDeath(BasicDeath *self)
{
    MOBY_DestroyMoby__FP4MobybN21(self->machine->moby, 1, 1, 1);
    return 0;
}
