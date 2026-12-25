/* Update__15OperaAlienDeathf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the death animation to end, reports the death of an enemy that has a
 * place in its controller and destroys the moby.
 */

typedef struct OperaAlienContent {
    char pad_00[0x30];
    int controllerIndex;                /* 0x30 */
} OperaAlienContent;

typedef struct Moby {
    char pad_00[0x58];
    OperaAlienContent *state;           /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct OperaAlienDeath {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
} OperaAlienDeath;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void OperaController_NotifyEnemyDied__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Update__15OperaAlienDeathf(OperaAlienDeath *self, float dt)
{
    OperaAlienContent *content = self->machine->moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        if (content->controllerIndex != 0xFF)
            OperaController_NotifyEnemyDied__FP4Moby(self->machine->moby);
        MOBY_DestroyMoby__FP4MobybN21(self->machine->moby, 1, 1, 1);
    }
}
