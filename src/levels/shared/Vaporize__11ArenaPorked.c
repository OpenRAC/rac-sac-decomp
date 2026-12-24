/* Vaporize__11ArenaPorked -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the porked state active, spills the bolts the enemy carries, destroys it and
 * counts the kill.
 */

typedef struct Moby Moby;

typedef struct ArenaPorked {
    int unk_00;
    struct ArenaStateMachine *machine; /* 0x04 */
} ArenaPorked;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} ArenaStateMachine;

extern void SetActiveState__12StateMachineP5State(ArenaStateMachine *machine, ArenaPorked *state);
extern unsigned int Arena_GetMobyBolts__FPC4Moby(const Moby *moby);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const Moby *moby, unsigned int count);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);

void Vaporize__11ArenaPorked(ArenaPorked *self)
{
    Moby *moby;

    SetActiveState__12StateMachineP5State(self->machine, self);
    moby = self->machine->moby;
    BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(moby, Arena_GetMobyBolts__FPC4Moby(moby));
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv();
}
